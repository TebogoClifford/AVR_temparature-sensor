/*
 * GccApplication3.c
 *
 * Created: 2026/03/24 16:37:06
 * Author : tebog
 */ 

# include <avr/io.h>
# define F_CPU 16000000UL
# include <util/delay.h> 
# include "drivers/ADC.h"

int BCD[] = {
	0x3F,	0x30,	0x5B,	0xCF,	0x66,
	0x6D,	0xFD,	0x07,	0xFF,	0X67
};
void port_setup(){
	DDRB = 0xFF;		// 7-seg
	DDRC = 0xF0;		// lcd
	DDRD = 0xFF;		// data lcd
};

int main(void)
{	
	port_setup();
	adc_init(adc_ref_aref , adc_left_adjust , 0x07);
	
	unsigned int adc_value;
	unsigned long temperature;
	
    while (1) 
    {
		adc_value = adc_read(adc_ch_4);
		temperature = ((unsigned long)adc_value * 500)/1024;

		if (temperature> 9){PORTB = BCD[9];} 
			else{PORTB = BCD[temperature];};
		
    }	
	return 0;
}



























/*/########## _LCD_ ###########

void lcd_command(unsigned char command){
	PORTD = command; 
	PORTC &= ~(1 << RW) ;	// RW = 0 
	PORTC &= ~(1 << RS) ;	// RS = 0  		
	PORTC |= (1 << EN);	// EN PULSE 
	_delay_us(1);
	PORTC &= ~(1 << EN); 
	_delay_us(2);
};

void lcd_data(unsigned char data){
	PORTD = data;
	PORTC = (0 << RW) | (1 << RS);   // RS = 1 (data), RW = 0 (write)
	PORTC |= (1 << EN);
	_delay_us(1);
	PORTC &= ~(1 << EN);
	_delay_us(100);
}

void lcd_init(){
	_delay_ms(20);
	
	lcd_command(0x38);
	lcd_command(0x0C);
	lcd_command(0x06);
	lcd_command(0x01);
}

//git test8*/