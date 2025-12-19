#ifndef CONTROL_TASK_H_
#define CONTROL_TASK_H_

#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"
#include <stdbool.h>

// 系统模式定义
typedef enum {
	TRAINING_MODE = 0,
	COMPETITION_MODE
} SystemMode_t;

// 控制命令
typedef enum {
	CONTROL_CHANGE_MODE,
	CONTROL_START_STOP
} ControlCommand_t;

// 队列句柄声明（实际定义在 ControlTask.c 中）
extern QueueHandle_t xQueueControlCommand;
extern QueueHandle_t xQueueLedCommand;
extern QueueHandle_t xQueueBuzzerCommand;

// 控制任务原型
void vControlTask(void *pvParameters);

#endif /* CONTROL_TASK_H_ */
