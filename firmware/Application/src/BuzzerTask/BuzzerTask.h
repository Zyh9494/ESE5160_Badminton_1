#ifndef BUZZER_TASK_H_
#define BUZZER_TASK_H_

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

extern QueueHandle_t xQueueBuzzerCommand;

void vBuzzerTask(void *pvParameters);

#endif /* BUZZER_TASK_H_ */
