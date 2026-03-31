/*
 * ADC.c
 *
 * Created: 2026/03/30 17:21:41
 *  Author: tebog
 */ 

# include "ADC.h"
# include <avr/io.h>

void adc_init(adc_ref_t ref , 
				adc_justify_t justify , 
				unsigned int prescaler){
	ADMUX = (ref << REFS0) | (justify = ADLAR);
	ADCSRA = (1 << ADEN) | (prescaler & 0x07);
};

unsigned int adc_read(adc_channel_t adc_channel){
	ADMUX = (ADMUX & 0xF0) | (adc_channel & 0x0F);			// clear and select channel
	
	ADCSRA |= (1 << ADSC);	// start conversion
	
	while (ADCSRA & (1 << ADSC));
	
	if (ADMUX & (1 << ADLAR)) {
		// Left adjusted 8-bit result
		return ADCH;
		} else {
		// Right adjusted 10-bit result
		return ADC;
	}
};
