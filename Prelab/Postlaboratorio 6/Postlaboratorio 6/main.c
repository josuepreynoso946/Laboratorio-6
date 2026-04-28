/*
 * Postlaboratorio 6.c
 *
 * Created: 22/04/2026
 * Author: Josue
 * Description: Interfaz
 */
/****************************************/
// Encabezado (Libraries)
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include "ADC.h" 

/****************************************/
// Function prototypes
void initUART(void);
void writeChar(char c);
void writeString(char* string);
char readChar(void);
void desplegar8Bits(uint8_t dato);

/****************************************/
// Main Function
int main(void)
{
    ADC_init();
    initUART();
    
    DDRD |= 0xFC; // PD2 a PD7 (Bits bajos)
    DDRB |= 0x03; // PB0 y PB1 (Bits altos)
    
    PORTD &= ~0xFC;
    PORTB &= ~0x03;
    
    while (1)
    {
        writeString("Postlaboratorio 6: \r\n");
        writeString("1. Leer Potenciometro \r\n");
        writeString("2. Enviar caracter a los 8 LEDs\r\n");
 
        char seleccion = readChar();
        writeChar(seleccion); 
        writeString("\r\n");

        switch (seleccion)
        {
            case '1':
                writeString("Valor en en potenciometro: ");
                uint16_t valorADC = leerADC(0);
                char bufferADC[10];
                itoa(valorADC, bufferADC, 10);
                writeString(bufferADC);
                writeString("\r\n");
                break;

            case '2':
                writeString("Ingrese un caracter: ");
              
                char datoLED = readChar(); 
                
                writeChar(datoLED);
                desplegar8Bits(datoLED); 
                
                break;

            default:
                writeString("VALOR NO VALIDO\r\n");
                break;
        }
        
        _delay_ms(1500); 
    }
}

/****************************************/
// NON-Interrupt subroutines

void initUART(void){
    // Configuracion de pines RX y TX
    DDRD &= ~(1<<DDD0); 
    DDRD |= (1<<DDD1); 
    
    UCSR0A = 0;
    UCSR0B = (1<<RXEN0) | (1<<TXEN0); 
    UCSR0C = (1<<UCSZ01) | (1<<UCSZ00);
    
    UBRR0 = 103; 
}

void writeChar(char c) {
    while(!(UCSR0A & (1<<UDRE0)));
    UDR0 = c;
}

void writeString(char* string) {
    for(uint8_t i=0; *(string + i) != '\0'; i++) {
        writeChar(*(string + i));
    }
}

char readChar(void) {
    while(!(UCSR0A & (1<<RXC0))); 
    return UDR0;
}

void desplegar8Bits(uint8_t dato) {
  
    PORTD = (PORTD & 0x03) | (dato << 2);
    
    PORTB = (PORTB & 0xFC) | (dato >> 6);
}

/****************************************/
// Interrupt routines