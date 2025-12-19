/**
 * @file      BootMain.c
 * @brief     Main file for the ESE5160 bootloader. Handles updating the main application
 * @details   Main file for the ESE5160 bootloader. Handles updating the main application
 * @author    Eduardo Garcia
 * @author    Nick M-G
 * @date      2024-03-03
 * @version   2.0
 * @copyright Copyright University of Pennsylvania
 ******************************************************************************/

/******************************************************************************
 * Includes
 ******************************************************************************/
#include "conf_example.h"
#include "sd_mmc_spi.h"
#include <asf.h>
#include <string.h>

#include "ASF/sam0/drivers/dsu/crc32/crc32.h"
#include "SD Card/SdCard.h"
#include "SerialConsole/SerialConsole.h"
#include "Systick/Systick.h"

/******************************************************************************
 * Defines
 ******************************************************************************/
#define APP_START_ADDRESS           ((uint32_t) 0x12000)
#define APP_START_RESET_VEC_ADDRESS (APP_START_ADDRESS + (uint32_t) 0x04)
#define APP_MAX_SIZE                0x20000
#define ROLLBACK_FLAG_PATH          "0:rollback.flag"

/******************************************************************************
 * Structures and Enumerations
 ******************************************************************************/

struct usart_module cdc_uart_module;

/******************************************************************************
 * Local Function Declaration
 ******************************************************************************/
static void jumpToApplication(void);
static bool StartFilesystemAndTest(void);
static void configure_nvm(void);
static void rollback_to_golden_image(void);

// Function to erase firmware flash area before writing
static void erase_app_area(uint32_t firmware_size)
{
    SerialConsoleWriteString("Erasing existing firmware region...\r\n");
    uint32_t rows_to_erase = (firmware_size + NVMCTRL_ROW_SIZE - 1) / NVMCTRL_ROW_SIZE;
    for (uint32_t i = 0; i < rows_to_erase; i++) {
        nvm_erase_row(APP_START_ADDRESS + i * NVMCTRL_ROW_SIZE);
    }
}

/******************************************************************************
 * Global Variables
 ******************************************************************************/
char test_file_name[] = "0:sd_mmc_test.txt";
char test_bin_file[] = "0:sd_binary.bin";
Ctrl_status status;
FRESULT res;
FATFS fs;
FIL file_object;

/******************************************************************************
 * Global Functions
 ******************************************************************************/

int main(void) {
    system_init();
    delay_init();
    InitializeSerialConsole();
    system_interrupt_enable_global();
    sd_mmc_init();
    configure_nvm();
    irq_initialize_vectors();
    cpu_irq_enable();
    dsu_crc32_init();

    SerialConsoleWriteString("ESE5160 - ENTER BOOTLOADER\r\n");
    SerialConsoleWriteString("\x0C\n\r-- SD/MMC Card Example on FatFs --\n\r");

    if (!StartFilesystemAndTest()) {
        SerialConsoleWriteString("SD CARD failed! Check your connections. System will restart in 5 seconds...\r\n");
        delay_cycles_ms(5000);
        system_reset();
    } else {
        SerialConsoleWriteString("SD CARD mount success! Filesystem also mounted.\r\n");
    }

    SerialConsoleWriteString("Opening Application.bin...\r\n");

    FIL binFile;
    UINT bytesRead;
    uint8_t buffer[NVMCTRL_PAGE_SIZE];
    char msg[100];
    uint32_t appFlashAddress = APP_START_ADDRESS;

    FRESULT res = f_open(&binFile, "0:Application.bin", FA_READ);
    if (res != FR_OK) {
        SerialConsoleWriteString("Failed to open Application.bin!\r\n");
        system_reset();
    }

    uint32_t file_size = f_size(&binFile);
    if (file_size <= 4) {
        SerialConsoleWriteString("? File too small to contain CRC\r\n");
        f_close(&binFile);
        rollback_to_golden_image();
        return 0;
    }

    // Erase before writing
    erase_app_area(file_size - 4);

    SerialConsoleWriteString("Start reading and flashing...\r\n");

    while ((res = f_read(&binFile, buffer, sizeof(buffer), &bytesRead)) == FR_OK && bytesRead > 0) {
        memset(buffer + bytesRead, 0xFF, sizeof(buffer) - bytesRead); // Pad with 0xFF
        nvm_write_buffer(appFlashAddress, buffer, NVMCTRL_PAGE_SIZE);
        appFlashAddress += NVMCTRL_PAGE_SIZE;
    }

    f_close(&binFile);
    SerialConsoleWriteString("Flashing complete. Calculating CRC...\r\n");

    FIL file;
    UINT br;
    uint32_t expectedCRC = 0;
    uint32_t actualCRC = ~0;

    res = f_open(&file, "0:Application.bin", FA_READ);
    if (res != FR_OK) {
        SerialConsoleWriteString("? Failed to open Application.bin for CRC check!\r\n");
        rollback_to_golden_image();
        return 0;
    }

    uint32_t calc_length = file_size - 4;
    dsu_crc32_init();
    enum status_code crc_status = dsu_crc32_cal(APP_START_ADDRESS, calc_length, &actualCRC);
    if (crc_status != STATUS_OK) {
        SerialConsoleWriteString("? CRC hardware calculation failed.\r\n");
        f_close(&file);
        return 0;
    }

    f_lseek(&file, calc_length);
    f_read(&file, &expectedCRC, 4, &br);
    f_close(&file);
	actualCRC ^= 0xFFFFFFFF;
    snprintf(msg, sizeof(msg), "Calculated CRC32: 0x%08lX | Expected CRC32: 0x%08lX\r\n", actualCRC, expectedCRC);
    SerialConsoleWriteString(msg);

    if (actualCRC != expectedCRC) {
        SerialConsoleWriteString("? CRC mismatch! Rolling back...\r\n");
        rollback_to_golden_image();
    } else {
        SerialConsoleWriteString("? CRC match!\r\n");
    }

    SerialConsoleWriteString("Firmware update complete.\r\n");
    SerialConsoleWriteString("ESE5160 - EXIT BOOTLOADER\r\n");
    delay_cycles_ms(100);

    DeinitializeSerialConsole();
    sd_mmc_deinit();
    jumpToApplication();
    return 0;
}

static bool StartFilesystemAndTest(void) {
    bool sdCardPass = true;
    uint8_t binbuff[256];
    for (int i = 0; i < 256; i++) binbuff[i] = i;

    Ctrl_status sdStatus = SdCard_Initiate();
    if (sdStatus == CTRL_GOOD) {
        SerialConsoleWriteString("SD Card initiated correctly!\n\r");
        SerialConsoleWriteString("Mount disk (f_mount)...\r\n");
        memset(&fs, 0, sizeof(FATFS));
        res = f_mount(LUN_ID_SD_MMC_0_MEM, &fs);
        if (FR_INVALID_DRIVE == res) {
            LogMessage(LOG_INFO_LVL, "[FAIL] res %d\r\n", res);
            return false;
        }
        SerialConsoleWriteString("[OK]\r\n");
    } else {
        SerialConsoleWriteString("SD Card failed initiation!\n\r");
        return false;
    }
    return true;
}

static void rollback_to_golden_image(void) {
    FIL src, dest, flag;
    FRESULT fr;
    UINT br, bw;
    uint8_t buf[512];

    fr = f_open(&src, "0:g_application.bin", FA_READ);
    if (fr != FR_OK) {
        SerialConsoleWriteString("? Cannot open g_application.bin\r\n");
        return;
    }

    fr = f_open(&dest, "0:Application.bin", FA_WRITE | FA_CREATE_ALWAYS);
    if (fr != FR_OK) {
        SerialConsoleWriteString("? Cannot write Application.bin\r\n");
        f_close(&src);
        return;
    }

    while (1) {
        fr = f_read(&src, buf, sizeof(buf), &br);
        if (fr != FR_OK || br == 0) break;
        f_write(&dest, buf, br, &bw);
    }

    f_close(&src);
    f_close(&dest);

    fr = f_open(&flag, ROLLBACK_FLAG_PATH, FA_CREATE_ALWAYS | FA_WRITE);
    if (fr == FR_OK) f_close(&flag);

    SerialConsoleWriteString("? Rolled back to golden image.\r\n");
}

static void jumpToApplication(void) {
    void (*applicationCodeEntry)(void);
    __set_MSP(*(uint32_t *) APP_START_ADDRESS);
    SCB->VTOR = ((uint32_t) APP_START_ADDRESS & SCB_VTOR_TBLOFF_Msk);
    applicationCodeEntry = (void (*)(void))(unsigned *) (*(unsigned *) (APP_START_RESET_VEC_ADDRESS));
    applicationCodeEntry();
}

static void configure_nvm(void) {
    struct nvm_config config_nvm;
    nvm_get_config_defaults(&config_nvm);
    config_nvm.manual_page_write = false;
    nvm_set_config(&config_nvm);
}
