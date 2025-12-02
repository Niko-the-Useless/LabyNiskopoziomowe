#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

uint16_t treshold = 500;
uint8_t maxCount = 10;

void UART_Init(unsigned int baud) {
    unsigned int ubrr = F_CPU/16/baud-1;
    UBRR0H = (unsigned char)(ubrr>>8);
    UBRR0L = (unsigned char)ubrr;
    UCSR0B = (1<<TXEN0);
    UCSR0C = (1<<UCSZ01)|(1<<UCSZ00);
}

void UART_SendChar(char c) {
    while (!(UCSR0A & (1<<UDRE0)));
    UDR0 = c;
}

void UART_SendString(const char *str) {
    while (*str) {
        UART_SendChar(*str++);
    }
}

void ADC_Init() {
    ADMUX = (1<<REFS0); // AVcc jako referencja, kanał ADC0
    ADCSRA = (1<<ADEN)|(1<<ADPS2)|(1<<ADPS1)|(1<<ADPS0); // Włącz ADC, preskaler 128
}

uint16_t ADC_Read() {
    ADCSRA |= (1<<ADSC);
    while (ADCSRA & (1<<ADSC));
    return ADC;
}

int main(void) {
    UART_Init(9600);
    ADC_Init();
    DDRB |= (1 << PB5);
    uint8_t count =0;
    float sum=0;

    char voltage_buff[16];

    while (1) {
        uint16_t value = ADC_Read();
        if (value>treshold) {
            PORTB |= (1 << PB5);
        } else {
            PORTB &= ~(1 << PB5);
        }
        if (count<maxCount){
            sum+=value;
            count++;
        } else{
            sum=sum/maxCount;
            sum=sum*(5/1023);
            snprintf(voltage_buff, sizeof(voltage_buff), "%F\rV\n", sum);
            UART_SendString(voltage_buff);
            sum=0;
            count=0;
        }
        _delay_ms(200);
    }   
}