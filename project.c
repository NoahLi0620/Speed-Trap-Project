/********************************************
 *
 *  Name:Tianyi Li
 *  Email:tli09282@usc.edu
 *  Section:12:30 F
 *  Assignment: Project for testing speed
 *
 ********************************************/
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdio.h>
#include "lcd.h"
#include "timer.h"
#include "encoder.h"
#include <avr/eeprom.h>
#include "buzzer.h"
uint8_t lowVal =8;
uint8_t highVal=27;
uint8_t lastMode=lowMode;
uint8_t hasMeasured=0;
int8_t s1=0;
int8_t s2=0;
int8_t s3=0;
uint8_t sCount=0;
//basic setting for variable: lowVal highVal represent the value of low limit and high limit;
//last mode remember the last mode we are in so we can figure out a mode change in the future.
//s1,s2,s3 represent the speed status,meaning to check if they are lower than the speed low limit, in the
//range, or higher than the high limit.


void rgb_init(void)
{
    DDRC|=((1<<PC4)|(1<<PC5));
    PORTC|=((1<<PC4)|(1<<PC5));
}//rgb pin setting

void set_rgb(uint16_t speedcm,uint8_t hasMeasured)
{
  if(!hasMeasured)
  {
    PORTC|=(1<<PC4);
    PORTC|=(1<<PC5);//not measure set green
    return;
  }
  if(speedcm>highVal)
  {
    PORTC&=~(1<<PC4);
    PORTC|=(1<<PC5);//larger than high limit set red
  }
  
  else if(speedcm<lowVal)
  {
    PORTC|=(1<<PC4);
    PORTC&=~(1<<PC5);//lower than low limit set blue 
  }
  else
  {
    PORTC|=(1<<PC4);
    PORTC|=(1<<PC5);//in range also set green
  }
}

int main(void)
{
    lcd_init();
    rgb_init();
    timers_init();
    setButton_init();
    encoder_init();
    buzzer_init();
    servo_init();
    //set every components
    lastMode=limit_mode;
    sei();
    lcd_stringout("Noah");
   lcd_moveto(1,4);
   lcd_stringout("Project");
   _delay_ms(1000);
    lcd_writecommand(1);
    //doing splash screen
    uint8_t l=eeprom_read_byte((void*)0);//low use 0
    uint8_t h=eeprom_read_byte((void*)1);//high use 1
    if(l<1||l>99)
    {
        l=8;
    }
    if(h<1||h>99)
    {
        h=27;
    }
    if(l>h)
    {
        l=8;
        h=27;
    }
    //testing the data in the eeprom if they are the correct value to use, if not using
    //default value
    lowVal=l;
    highVal=h;
    char buffer[20];
     snprintf(buffer,20,">Low=%2u High=%2u",lowVal,highVal);
    
     
     lcd_moveto(1,0);
     lcd_stringout(buffer);
    //printing out the low limit and high limit for first time
    if(limit_mode==lowMode)
    {
        count=lowVal;
    }
    else
    {
        count=highVal;
    }
    
    while(1)
    {

        if(limit_mode!=lastMode)
        {
            lastMode=limit_mode;
            if(limit_mode==lowMode)
            {
                count=lowVal;
            }
            else
            {
                count=highVal;
            }
            changed=1;
            // not equal to last mode, then we also set flag to be 1
        }
        if(changed)//flag 1, change the lcd output
        {
            changed=0;
            if(limit_mode==lowMode)
            {
                if(count<1)//lower than 1 case
                {
                    count=1;
                }
                if(count>highVal)//higher than high limit case
                {
                    count=highVal;
                }
                if(lowVal!=(uint8_t)count)//if change in count we save to eeprom
                {
                    lowVal=(uint8_t)count;
                    eeprom_update_byte((void*)0,lowVal);
                    
                }
            }
            else //high mode case basically the same branching
            {
                if(count<lowVal)
                {
                    count=lowVal;
                }
                if(count>99)
                {
                    count=99;
                }
                if(highVal!=(uint8_t)count)
                {
                    highVal=(uint8_t)count;
                    eeprom_update_byte((void *) 1, highVal);
                }
                    
                }
            }//done with limit set
                char buffer1[20];
                
                lcd_moveto(1,0);
                
                if(limit_mode==lowMode)
                {
                    snprintf(buffer1,20,">Low=%2u High=%2u",lowVal,highVal);
                }
                else
                {
                    snprintf(buffer1,20,"Low=%2u >High=%2u",lowVal,highVal);
                }
                lcd_stringout(buffer1);
                //output the changed value of limit
            
       // if (state== None)
       // {
          //  lcd_moveto(0,0);
           // lcd_stringout("Timing..........");
        //} ignore
        if(state==Finished)
        {
            uint32_t speed=0;
            uint32_t decimal=0;
            uint16_t tcount=timer_count;
            state=None;
            uint16_t timeinms=elapsed_time(tcount);
           if(timeinms>0)
           { uint16_t distancetenthmm=381;
            uint32_t speed10=((uint32_t)distancetenthmm*100)/timeinms;
             speed=speed10/10;
             decimal=speed10%10;
             //doing FP operation for the speed, I do it by first get the distance between 15 columns 
             //in tenth of ms by 2.54*15*10=38.1*10=381, then computing the value of tenth of speed in cm/s by doing
             // ((381/100(to get cm))*1000*10)/(timeinms value), then using "/" and "%" operation to get 
             // tenth value and cm/s value
           }
           servo_set(speed);
           int8_t status=0;
           if(speed>highVal)
           {
            status=1;
           }
           else if(speed<lowVal)
           {
            status=-1;
           }
           else
           {
            status=0;
           }
           s1=s2;
           s2=s3;
           s3=status;
           //we remember three status for last three speed measurement, replace the last status with new value we just measured
           if(sCount<3)
           {
            sCount++;
           }
           if(sCount==3)
           {
            if(s1==1&&s2==1&&s3==1)
            {
                start_buzzer();
            }
            else if(s1==-1&&s2==-1&&s3==-1)
            {
                start_buzzer();
            }// if all of three not in limit in same direction, do buzzer
           }
           hasMeasured=1;
           set_rgb(speed,hasMeasured);
            char buffer2[20];
            snprintf(buffer2,20,"%ums = %u.%u",timeinms,speed,decimal);
            lcd_moveto(0,0);
            lcd_stringout("                    ");//clear the screen just for first line ,actually not sure if best approach it is
            lcd_moveto(0,0);
            lcd_stringout(buffer2);
        // state 1 when we finish the timing process and print the time and speed on LCD
        // by using buffer and snprintf method.
        }
        if(state==Timeout)
        {
            state=None;
            lcd_moveto(0,0);
            lcd_stringout("Max time expired");
        // state 2 when we are in the timeout because measurement time exceeding 4 seconds.
        }
    }
    return 0;//finish!

}