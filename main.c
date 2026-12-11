#include <stdint.h>

#define FPGAIO_BASE  0x40028000U
#define LED_OFFSET   0x00U

#define LED_REG \
    (*(volatile uint32_t *)(FPGAIO_BASE + LED_OFFSET))

int main(void)
{
    LED_REG = 0x01;

    LED_REG |= (1U << 1);

    LED_REG &= ~(1U << 0);

    LED_REG ^= (1U << 0);

    while (1)
    {
    }
}