#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr8-stub.h>

uint16_t cnt = 0;
uint16_t result;

uint16_t function(uint16_t a);

int main(void) {
  debug_init(); // inicjalizacja GDB stub
  DDRB |= _BV(5);
  sei(); // włączenie przerwań

  while (1) {
    PORTB |= _BV(5); // LED ON
    cnt++;
    result = function(cnt);
    PORTB &= ~_BV(5); // LED OFF
    result++;
  }

  return 0;
}

uint16_t function(uint16_t a) { return 2 * a; }
