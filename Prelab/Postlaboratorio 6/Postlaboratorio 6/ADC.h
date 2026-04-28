/*
 * ADC.h
 *
 * Created: 21/04/2026 13:36:48
 *  Author: josue
 */ 


#ifndef ADC_H_
#define ADC_H_
#include <avr/io.h>
#include <stdint.h>

void ADC_init (void);
uint16_t leerADC(uint8_t canal);

#endif /* ADC_H_ */