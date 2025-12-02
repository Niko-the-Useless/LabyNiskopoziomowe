#define F_CPU 16000000UL
#define BAUD 9600

#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>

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

  printf("Endianness dla Arduino (AVR)");

  unsigned int test_value = 0x1234;
  char *byte_pointer = (char *)&test_value;

  printf("Wartosc testowa (int): 0x%X\n", test_value);
  printf("Adres zmiennej: %p\n", &test_value);
  printf("Wskaznik na pierwszy bajt: %p\n", byte_pointer);
  printf("Wartosc pierwszego bajtu: 0x%X\n\n", *byte_pointer);

  if (*byte_pointer == 0x34) {
    printf("System jest LITTLE-ENDIAN.\n");
  } else {
    printf("System jest BIG-ENDIAN.\n");
  }

  while (1) {
  }

  return 0;
}
