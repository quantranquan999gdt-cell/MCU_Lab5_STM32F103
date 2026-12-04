#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include "main.h"

#define MAX_TIMERS  2
#define TIMER_CYCLE 10 // 10 ms per TIM2 tick

void setTimer(uint8_t index, uint32_t duration_ms);
uint8_t isTimerExpired(uint8_t index);
void timerRun(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
