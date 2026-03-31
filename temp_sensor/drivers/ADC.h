/*
 * ADC.h
 *
 * Created: 2026/03/30 17:20:30
 *  Author: tebog
 */ 


#ifndef ADC_H_
#define ADC_H_

// ADMUX voltage reference voltage selection
typedef enum{
	adc_ref_aref = 0,
	adc_ref_avcc = 1,
	adc_ref_1v1 = 3
}adc_ref_t;

// ADMUX justification
typedef enum{
	adc_right_adjust = 0,
	adc_left_adjust = 1,
}adc_justify_t;

// ADMUX ADC channels
typedef enum {
	adc_ch_0 = 0,
	adc_ch_1,
	adc_ch_2,
	adc_ch_3,
	adc_ch_4,
	adc_ch_5,
	adc_ch_6,
	adc_ch_7
} adc_channel_t;

void adc_init(adc_ref_t ref ,
			 adc_justify_t justify , 
			 unsigned int prescaler);

unsigned int adc_read(adc_channel_t adc_channel);

#endif /* ADC_H_ */