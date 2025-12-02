#include <avr/io.h>

int main() {
  DDRB = 0b00000110;
  DDRD = 0b1111001;
  PORTD |= _BV(PD2); // pullup
  PORTD |= _BV(PD3); // pullup

  while (true) {
    if (!(PIND & _BV(PD2))) {
      PORTB |= _BV(PB1);
    }
    if (!(PIND & _BV(PD3))) {
      PORTB |= _BV(PB2);
    } else {
      PORTB = 0b0000000;
    }
  }
  return 0;
}
