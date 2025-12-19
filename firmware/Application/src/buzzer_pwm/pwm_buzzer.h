#ifndef PWM_BUZZER_H_
#define PWM_BUZZER_H_

#include <asf.h>
#include "FreeRTOS.h"
#include "task.h"

#define PWM_BUZZER_PERIOD 4000  // ????????333Hz?

void PWM_Buzzer_Init(void);
void PWM_Buzzer_Start(void);
void PWM_Buzzer_Stop(void);
void PWM_Buzzer_ShortBeep(void);

#endif /* PWM_BUZZER_H_ */
