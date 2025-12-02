#include <avr8-stub.h>

void recursive_function(int depth) {
  char buffer[100];
  if (depth > 0) {
    recursive_function(depth - 1);
  }
}

int main(void) {
  debug_init();
  recursive_function(100); // może spowodować przepełnienie stosu
  while (1)
    ;
}
