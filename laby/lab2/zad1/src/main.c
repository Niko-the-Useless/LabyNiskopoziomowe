#include <avr/io.h>
#include <util/delay.h>

/*
 * To jest główny punkt wejścia programu. Kod startowy C (crt0.s)
 * wywołuje tę funkcję po wstępnej inicjalizacji pamięci.
 */
int main() {
  DDRB |= (1 << PB5);

  while (1) {
    PORTB |= (1 << PB5);
    _delay_ms(500);
    PORTB &= ~(1 << PB5);
    _delay_ms(500);
  }

  return 0;
}
