#include <avr/io.h>
#include <avr/interrupt.h>
#include "buzzer.h"


volatile uint8_t alertPlaying = 0;//boolean variable confirming buzzer working
volatile uint8_t  ToneIndex = 0;// switch from one freq to another
volatile uint16_t alertToggles = 0;//number of toggles
uint16_t Freqs[4] = {500, 600, 700, 800};// array of freq

static void timer0_set(uint16_t freq)
{
    uint32_t ocr=16000000/(2*256*(uint32_t)freq);
    if(ocr>255)
    {
        ocr=255;
    }
    OCR0A=(uint8_t)ocr;//formula here derived by this: 16000000/256 equal to number of tickle in 1 second
    //then ocr equal to number of tickle to trigger a toggle, so 160000000/256
    //divided by ocr gives us the number of toggles which are twice the freq, done
}
static void start_tone(uint16_t freq)
{
    timer0_set(freq);//calulate the ocr0a
    alertToggles=(freq)/2;//computing the number of toggles
    TCNT0=0;//clear initial count in the timer if have
    TCCR0A=(1<<WGM01);//set ctc
    TCCR0B=(1<<CS02);//set prescalar to 256
    TIMSK0|=(1<<OCIE0A);//enable interrupt
}
void buzzer_init(void)
{
    DDRC|=(1<<PC3);
    PORTC&=~(1<<PC3);
    TCCR0A=0;
    TCCR0B=0;
    TIMSK0&=~(1<<OCIE0A);//set the output pin and clear timer;
}
void start_buzzer(void)
{
    if(alertPlaying)
    {
        return;
    }//if already start doing nothing
    alertPlaying=1;
    ToneIndex=0;
    start_tone(Freqs[0]);// start from first one
}
ISR(TIMER0_COMPA_vect)
{
    PORTC^=(1<<PC3);//toggle
    if(alertToggles>0)
    {
        alertToggles--;
        if(alertToggles==0)//toggle 0, switch to next freq
        {
            ToneIndex++;
            if(ToneIndex<4)
            {
                start_tone(Freqs[ToneIndex]);
            }
            else//finish all freq ,shut down timer and clear pin
            {
                TCCR0B=0;
                TIMSK0&=~(1<<OCIE0A);
                PORTC&=~(1<<PC3);
                alertPlaying=0;
            }
        }
    }
}
