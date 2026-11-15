#include <stdint.h>

#define RAM_START 0x20000000
#define RAM_SIZE (96 * 1024)
#define STACK_TOP (RAM_START + RAM_SIZE)

extern int main(void);

void Reset_Handler(void) {

  main();
  while (1) {}
}

const uint32_t vector_table[2] __attribute__((section(".isr_vector"))) = {
  STACK_TOP,
  (uint32_t)&Reset_Handler
};
