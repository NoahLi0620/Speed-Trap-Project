#include <avr/io.h>
#define lowMode   0
#define highMode  1 //two mode state 
extern volatile uint8_t limit_mode;
extern volatile int16_t count;
extern volatile uint8_t changed;
void  setButton_init(void);
void encoder_init(void);
