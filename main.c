#include <stdint.h>

const uint32_t max_speed = 100; // .rodata

uint32_t counter = 42;          // .data
uint32_t buffer[256];           // .bss

int main(void)                  // .text
{
    counter++;
    buffer[0] = counter;

    while (1)
    {
    }
}