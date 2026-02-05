#include <avr/io.h>

#include "adc.h"


void adc_init(void)
{
    // Initialize the ADC
    ADMUX|=(1<<REFS0);
    ADMUX&=~(1<<REFS1);
    ADMUX|=(1<<ADLAR);
    ADCSRA|=(1<<ADPS0);
    ADCSRA|=(1<<ADPS1);
    ADCSRA|=(1<<ADPS2);
    ADCSRA|=(1<<ADEN);


}

uint8_t adc_sample(uint8_t channel)
{
    // Set ADC input mux bits to 'channel' value

    // Convert an analog input and return the 8-bit result
    ADMUX=(channel&0x0F)|(ADMUX&0xF0);
    ADCSRA|=(1<<ADSC);
    while((ADCSRA&(1<<ADSC))!=0)
    {

    }
    unsigned char result=ADCH;
    return result;

}
