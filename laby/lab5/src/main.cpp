#include <avr/io.h>
#include <avr/interrupt.h>

volatile uint32_t w = 1000;



int main() {
    DDRB |= (1 << PB1); //PB1 LED
    PORTD |= (1 << PD2); //przycisk
    DDRB |= (1 << PB2); //PB2 LED

    EICRA |= (1 << ISC01);
    EIMSK |= (1 << INT0);

    //timer na PWM
    TCCR1A |= (1 << WGM10) | (1 << COM1A1);
    TCCR1B |= (1 << WGM12) | (1 << CS11);   // Preskaler 8
    OCR1A = w;
    OCR1B = 0;
    
    TCCR2B |= (1 << WGM21);
    OCR2A = 249;
    TCCR2B |= (1 << CS22);
    TIMSK2 |= (1 << OCIE2A);
    
    sei();

    while (true) {}
}

ISR(TIMER1_COMPA_vect) {
    PORTB ^= (1 << PB2);
}
 ISR(INT0_vect) {
    w=w-10;
    if (w<=0){w=1000;}
}
