#include <stdint.h>

// Register definitions
#define FPGAIO_BASE 0x40028000U
#define LED_OFFSET  0x00U
#define LED_REG (*(volatile uint32_t *)(FPGAIO_BASE + LED_OFFSET))

#define NVIC_ISER0 (*(volatile uint32_t *)0xE000E100U)
#define NVIC_ISPR0 (*(volatile uint32_t *)0xE000E200U)
#define NVIC_IPR0  (*(volatile uint8_t *)0xE000E400U)
#define NVIC_IPR1  (*(volatile uint8_t *)0xE000E401U)

// Global variables
volatile uint32_t irq_count = 0;
volatile uint32_t irq1_count = 0;

// Interrupt handlers
void IRQ0_Handler(void)
{
    irq_count++;
    NVIC_ISPR0 = (1U << 1);
}

void IRQ1_Handler(void)
{
    irq1_count++;
}

int main(void)
{
    NVIC_IPR0 = 128U;
    NVIC_IPR1 = 64U;

    NVIC_ISER0 = (1U << 0) | (1U << 1);
    NVIC_ISPR0 = (1U << 0);

    LED_REG = 0x01;
    LED_REG |= (1U << 1);
    LED_REG &= ~(1U << 0);
    LED_REG ^= (1U << 0);

    while (1)
    {
    }
}