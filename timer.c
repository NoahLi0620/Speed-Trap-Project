#include <avr/io.h>
#include<avr/interrupt.h>
#include "timer.h"
volatile uint8_t timing_start =0;
volatile uint16_t timer_count=0;
volatile uint8_t state=None;
void timers_init(void)
{
    DDRD&=~((1<<PD2)|(1<<PD3));
    PORTD|=((1<<PD2)|(1<<PD3));
    //initial the phototransistor's input pin PD3 PD2
    DDRD|=(1<<PD1);
    PORTD&=~(1<<PD1);
    //initial the yellow LED's pin PD1
    TCNT1=0;
    TCCR1A=0;//clear everything in timer
    TCCR1B|=(1<<WGM12);
     //set to CTC mode
    OCR1A=62500;//set OCR to make it exact 4 seconds time duration before getting into the time interrupt
    TIMSK1|=(1<<OCIE1A);//enable time interrupt
    PCICR|=(1<<PCIE2);
    PCMSK2|=(1<<PCINT18)|(1<<PCINT19);//set the PIND interrupt
    
    
}
void timer1_start(void)
{
    TCNT1=0;
    TCCR1B|=(1<<CS12)|(1<<CS10);
    TCCR1B&=~(1<<CS11);
    //start the timer by setting the prescalar
}
void timer1_stop(void)
{
    TCCR1B&=~((1<<CS12)|(1<<CS11)|(1<<CS10));
    // clear the prescalar
}
ISR(PCINT2_vect)//interrupt of pin change
{
 uint8_t pin=PIND;
 if((pin&(1<<PD2))==0&&timing_start==0)
 {
    timing_start=1;
    state=None;
    timer1_start();
    PORTD|=(1<<PD1);
    // if phototransistor 1 is blocked we start the timer 
 }
 if((pin&(1<<PD3))==0&&timing_start==1)
 {
    timing_start=0;
    timer1_stop();
    state=Finished;
    timer_count=TCNT1;
    PORTD&=~(1<<PD1);
    // if phototransistor 2 is blocked we finish the timing
 }
}
ISR(TIMER1_COMPA_vect)
{
    if(timing_start)
    {
        state=Timeout;
        timing_start=0;
        timer1_stop();
        PORTD&=~(1<<PD1);
        // if the time exceeds 4s, we get into the timer interrupt
    }
}
uint32_t elapsed_time(uint16_t count)
{
    uint32_t temp=(uint32_t)count*8;
    uint32_t ms=temp/125;
    return ms;
    // computing time in ms by doing FP, 64*count/1000=count*8/125
}

void servo_init(void)
{
    DDRB|=(1<<PB3);
    TCCR2A|=(1<<WGM21)|(1<<WGM20);
    TCCR2A|=(1<<COM2A1);
    TCCR2B|=(1<<CS22)|(1<<CS21)|(1<<CS20);
    //set the timer2 in PWM mode and a prescalar 1024
    OCR2A=(35+12)/2;//temporarily point at the mid point when initialize
   
}
void servo_set(uint32_t speedcm)
{
    uint16_t s;
    uint8_t ocr;
    if(speedcm>=100)
    {
        s=100;
    }//as speed should be in range 0 to 100, if exceeding ,getting back to 100cm/s
    else
    {
        s=(uint16_t)speedcm;
    }// otherwise using the original value
    ocr=35-(uint16_t)(23*s)/100;
    OCR2A=ocr;// computing the OCR2A, OCR change from 12 to 35 ,while speed can change from 100 to 0, a negative relationship
}