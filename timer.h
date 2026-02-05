//h file for the timer
#include <avr/io.h>
#define None 0
#define Finished 1
#define Timeout 2// three state for the speed trap, none means not starting, finished means finish measuring, timeout means
//exceeding 4 seconds
extern volatile uint8_t timing_start ;//boolean to confirm the measurement start,just for the timer file 
extern volatile uint16_t timer_count;
extern volatile uint8_t state;
void timers_init(void);
void timer1_start(void);
void timer1_stop(void);
uint32_t elapsed_time(uint16_t count);
void servo_init(void);
void servo_set(uint32_t speedcm);
//uint16_t speed(uin32_t time);
