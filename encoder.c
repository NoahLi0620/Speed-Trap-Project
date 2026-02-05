#include <avr/io.h>
#include <avr/interrupt.h>
#include "encoder.h"

volatile uint8_t limit_mode = lowMode;// a variable to decide which mode we currently controll
volatile uint8_t new_state, old_state;// new old state transform to help us computing count
volatile uint8_t changed=0;// flag boolean to indicate change happen
volatile int16_t count=0;//variable count help us to increase limit value
volatile uint8_t a,b;//two pin values
void  setButton_init()
{
    DDRB&=~((1<<PB4)|(1<<PB5));
    PORTB|=((1<<PB4)|(1<<PB5));
    PCICR|=(1<<PCIE0);
    PCMSK0|=(1<<PCINT4)|(1<<PCINT5);
    //set the button and also the pin interrupt
}
ISR(PCINT0_vect)
{
    uint8_t pinb=PINB;
    if((pinb&(1<<PB4))==0)
    {
        limit_mode=highMode;
    }//PB4 change, switch to high limit mode
    else if((pinb&(1<<PB5))==0)
    {
        limit_mode=lowMode;
    }// PB5 change, switch to low limit mode
}
void encoder_init(void)
{
    DDRC&=~((1<<PC1)|(1<<PC2));
    PORTC|=(1<<PC1)|(1<<PC2);
    uint8_t x=PINC;
    a=(x>>PC1)&0x01;
    b=(x>>PC2)&0x01;
    if(!b&&!a)
    {
        old_state=0;
    }
    else if(!b&&a)
    {
        old_state=1;
    }
    else if(b&&!a)
    {
        old_state=2;
    }
    else
    {
        old_state=3;
    }// determine the state we are in based on the pin a pin b's values.
    new_state=old_state;
    PCICR|=(1<<PCIE1);
    PCMSK1|=(1<<PCINT9)|(1<<PCINT10);//enable pin interrupt of pinc
}
ISR(PCINT1_vect)
{
    
    uint8_t x=PINC;
    a=(x>>PC1)&0x01;
    b=(x>>PC2)&0x01;
    if(old_state==0)
    {
        if(a==1)
        {
            new_state=1;
            count++;
        }
        else if(b==1)
        {
            new_state=2;
            count--;
        }
    }
    else if(old_state==1)
    {
        if(a==0)
        {
            new_state=0;
            count--;
        }
        else if(b==1)
        {
            new_state=3;
            count++;
        }
    }
    else if(old_state==2)
    {
        if(a==1)
        {
            new_state=3;
            count--;
        }
        else if(b==0)
        {
            new_state=0;
            count++;
        }
        
        
     }
     else {   // old_state = 3

	    // Handle A and B inputs for state 3
		if(a==0)
		{
			new_state=2;
			count++;
		}
		else if(b==0)
		{
			new_state=1;
			count--;
		}

	}

	// If state changed, update the value of old_state,
	// and set a flag that the state has changed.
	if (new_state != old_state) {
	    changed = 1;
	    old_state = new_state;
	}
}