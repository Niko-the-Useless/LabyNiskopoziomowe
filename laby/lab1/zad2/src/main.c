#define F_CPU 16000000UL
#define BAUD 9600

#include </home/Niko/.platformio/packages/toolchain-atmelavr/avr/include/avr/io.h>
#include </home/Niko/.platformio/packages/toolchain-atmelavr/avr/include/util/delay.h>
#include <stdio.h>

static int uart_putchar(char c, FILE *stream);
static FILE uart_output =
    FDEV_SETUP_STREAM(uart_putchar, NULL, _FDEV_SETUP_WRITE);

void uart_init(void) {
#define UBRR_VALUE ((F_CPU / (16UL * BAUD)) - 1)
  UBRR0H = (unsigned char)(UBRR_VALUE >> 8);
  UBRR0L = (unsigned char)UBRR_VALUE;
  UCSR0B = (1 << RXEN0) | (1 << TXEN0);
  UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

static int uart_putchar(char c, FILE *stream) {
  while (!(UCSR0A & (1 << UDRE0)))
    ;
  UDR0 = c;
  return 0;
}

int main() {
  uart_init();
  stdout = &uart_output;
  _delay_ms(100);

  char moja_tablica[10];

  printf("Rozmiary typow danych na Arduino (AVR 8-bit)\n\n");
  printf("Rozmiar 'char':        %u bajt(y)\n", sizeof(char));
  printf("Rozmiar 'short':       %u bajt(y)\n", sizeof(short));
  printf("Rozmiar 'int':         %u bajt(y)\n", sizeof(int));
  printf("Rozmiar 'long':        %u bajt(y)\n", sizeof(long));
  printf("Rozmiar 'long long':   %u bajt(y)\n", sizeof(long long));
  printf("Rozmiar 'float':       %u bajt(y)\n", sizeof(float));
  printf("Rozmiar 'double':      %u bajt(y)\n", sizeof(double));
  printf("Rozmiar wskaznika '*': %u bajt(y)\n\n", sizeof(int *));
  printf("Rozmiar 'moja_tablica[10]': %u bajt(y)\n", sizeof(moja_tablica));
  printf("Rozmiar 'int32_t': %u bajt(y)\n", sizeof(int32_t));
  printf("Rozmiar 'int64_t': %u bajt(y)\n", sizeof(int64_t));

  while (1) {
  }

  return 0;
}
