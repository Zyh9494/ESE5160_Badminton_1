/*
 * ButtonTask.h
 *
 * Created: 2025/4/27 3:31:33
 *  Author: zyh
 */ 


/**
 * @file ButtonTask.h
 * @brief Header file for Button Task to handle button inputs
 * @author zyh
 * @date 2025-04-27
 */

#ifndef BUTTON_TASK_H_
#define BUTTON_TASK_H_

#include "FreeRTOS.h"
#include "task.h"

/**
 * @brief FreeRTOS task to handle button input
 */
void vButtonTask(void *pvParameters);

#endif /* BUTTON_TASK_H_ */
