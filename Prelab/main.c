/*
  * Prelaboratorio6.c
  *
  * Created: 21/04/2026
  * Author : josue
 */ 

#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h> // ¡Agregamos esta librería para usar _delay_ms!

// Function prototypes
void initUART();
void writeChar(char c);

// Main Function
int main(void)
{
    cli();
    
    //SALIDAS
    DDRD |= (1<<DDD2) | (1<<DDD3) | (1<<DDD4) | (1<<DDD5) | (1<<DDD6) | (1<<DDD7);
    DDRB |= (1<<DDB0) | (1<<DDB1);
    
    PORTD &= ~((1<<DDD2) | (1<<DDD3) | (1<<DDD4) | (1<<DDD5) | (1<<DDD6) | (1<<DDD7));
    PORTD &= ~((1<<DDB0) | (1<<DDB1));
    
    initUART();
    sei();

    while (1)
    {
        writeChar('Z'); 
        
        writeChar('\n');
        writeChar('\r');

        _delay_ms(1000);
    }
}

// NON-Interrupt subroutines
void initUART(){
    DDRD &= ~(1<<DDD0); // RX entrada
    DDRD |= (1<<DDD1);  // TX salida
    UCSR0A = 0;
    UCSR0B =(1<<RXCIE0) | (1<<RXEN0) | (1<<TXEN0);
    UCSR0C = (1<<UCSZ01) | (1<<UCSZ00);
    UBRR0 = 103;
}

void writeChar(char c)
{
    while(!(UCSR0A & (1<<UDRE0)));
    UDR0 = c;
}

// Interrupt routines
ISR(USART_RX_vect){
	uint8_t letra = UDR0;
	PORTD = (PORTD & 0x03) | (letra << 2);
	PORTB = (PORTB & 0xFC) | (letra >>6);
}