#include "pwm_buzzer.h"

static struct tcc_module tcc_instance;

void PWM_Buzzer_Init(void)
{
    struct tcc_config config_tcc;
    tcc_get_config_defaults(&config_tcc, TCC1);

    config_tcc.counter.clock_prescaler = TCC_CLOCK_PRESCALER_DIV1;
    config_tcc.counter.period = PWM_BUZZER_PERIOD;
    config_tcc.compare.match[0] = PWM_BUZZER_PERIOD /5 *4;

    config_tcc.pins.enable_wave_out_pin[0] = true;
    config_tcc.pins.wave_out_pin[0] = PIN_PA10E_TCC1_WO0;
    config_tcc.pins.wave_out_pin_mux[0] = PINMUX_PA10E_TCC1_WO0;

    tcc_init(&tcc_instance, TCC1, &config_tcc);
    tcc_enable(&tcc_instance);
}

void PWM_Buzzer_Start(void)
{
    tcc_enable(&tcc_instance);
}

void PWM_Buzzer_Stop(void)
{
    tcc_disable(&tcc_instance);
}

void PWM_Buzzer_ShortBeep(void)
{
    PWM_Buzzer_Start();
    vTaskDelay(pdMS_TO_TICKS(200));
    PWM_Buzzer_Stop();
}
