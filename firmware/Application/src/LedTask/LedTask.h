#ifndef LED_TASK_H_
#define LED_TASK_H_

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <stdbool.h>

// 通道定义
typedef enum {
	LED_CHANNEL_RED,
	LED_CHANNEL_GREEN,
	LED_CHANNEL_BLUE
} LedChannel_t;

// 控制命令结构
typedef struct {
	LedChannel_t channel;  // 红绿蓝通道
	bool on;               // true = 开灯, false = 关灯
} LedCommand_t;

// 队列声明（由 ControlTask.c 创建）
extern QueueHandle_t xQueueLedCommand;

// 任务函数声明
void vLedTask(void *pvParameters);

#endif /* LED_TASK_H_ */
