/*
 * Laboratorio 6.c
 *
 * Created: 16/04/2026 16:01:22
 * Author : josue
 */ 
/****************************************/
// Encabezado (Libraries)
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
/****************************************/
// Function prototypes
void initUART();
void writeChar(char c);
void writeString(char* string);
/****************************************/
// Main Function
int main(void)
{
	cli();
	DDRB |= (1<<DDB5);
	PORTB &= ~(1<<PORTB5);
	initUART();
	writeString("Hello world!!!!");
	while (1)
	{
	}
}
/****************************************/
// NON-Interrupt subroutines
void initUART(){
	//PINES
	DDRD &= ~(1<<DDD0); // D0 = RX entrada
	DDRD |= (1<<DDD1); // D1 = TX salida
	//Normal speed
	UCSR0A = 0;
	//Habilitar int RX y TX
	UCSR0B =(1<<RXCIE0) | (1<<RXEN0) | (1<<TXEN0);
	//Modo async, sin paradas, 1 stop bit, 8 data bits 
	UCSR0C = (1<<UCSZ01) | (1<<UCSZ00);
	//Cargar UBRR0
	UBRR0 = 103;
}
void writeChar(char c)
{
	while(!(UCSR0A & (1<<UDRE0)));
	UDR0 = c;
}
void writeString(char* string)
{
	for(uint8_t i=0; *(string + i) != '\0'; i++)
	{
		writeChar(*(string + i));
		_delay_ms(250); 
	}
}
/****************************************/
// Interrupt routines