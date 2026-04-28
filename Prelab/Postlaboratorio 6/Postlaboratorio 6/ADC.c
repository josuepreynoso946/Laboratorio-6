/*
 * ADC.c
 *
 * Created: 21/04/2026 13:36:29
 *  Author: josue
 */ 
#include "ADC.h"
#include <avr/io.h>
#include <stdint.h>

void ADC_init (void){
	ADMUX = (1<<REFS0);
	ADCSRA = (1<<ADEN) | (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0);
}
uint16_t leerADC(uint8_t canal)
{
	canal &= 0x07;
	ADMUX =(ADMUX & 0xF0) | canal;
	ADCSRA |= (1 << ADSC); // Iniciar conversión
	while (ADCSRA & (1 << ADSC)); // Esperar a que termine la medición
	(void)ADC; 
	ADCSRA |= (1<<ADSC);
	while(ADCSRA & (1<<ADSC));
	return ADC;
}