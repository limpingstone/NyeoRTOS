#include <stdint.h>

// Register definitions
#define CPU_CLOCK_HZ 25000000U
#define TICK_RATE_HZ 1000U

#define FPGAIO_BASE 0x40028000U
#define LED_OFFSET  0x00U
#define LED_REG (*(volatile uint32_t *)(FPGAIO_BASE + LED_OFFSET))

#define SYST_CSR (*(volatile uint32_t *)0xE000E010U)
#define SYST_RVR (*(volatile uint32_t *)0xE000E014U)
#define SYST_CVR (*(volatile uint32_t *)0xE000E018U)

#define SYST_ENABLE    (1U << 0)
#define SYST_TICKINT   (1U << 1)
#define SYST_CLKSOURCE (1U << 2)

#define NVIC_ISER0 (*(volatile uint32_t *)0xE000E100U)
#define NVIC_ISPR0 (*(volatile uint32_t *)0xE000E200U)
#define NVIC_IPR0  (*(volatile uint8_t *)0xE000E400U)
#define NVIC_IPR1  (*(volatile uint8_t *)0xE000E401U)

#define STACK_WORDS 256U

typedef struct
{
    uint32_t *stack_pointer;
    void (*entry)(void);
    uint32_t id;
} TCB_t;

_Alignas(8) static uint32_t stack_a[STACK_WORDS];
_Alignas(8) static uint32_t stack_b[STACK_WORDS];

static void TaskA(void)
{
    while (1) {}
}

static void TaskB(void)
{
    while (1) {}
}

// Empty stack boundaries only. Lesson 09 will build the initial frames.
TCB_t tasks[2] = {
    { .stack_pointer = &stack_a[STACK_WORDS], .entry = TaskA, .id = 1U },
    { .stack_pointer = &stack_b[STACK_WORDS], .entry = TaskB, .id = 2U }
};

// Global variables
volatile uint32_t system_ticks = 0;
volatile uint32_t irq_count = 0;
volatile uint32_t irq1_count = 0;

// Interrupt handlers
void SysTick_Handler(void)
{
    system_ticks++;
}

void IRQ0_Handler(void)
{
    irq_count++;
    NVIC_ISPR0 = (1U << 1);
}

void IRQ1_Handler(void)
{
    irq1_count++;
}

void SysTick_Init(void)
{
    SYST_CSR = 0;
    SYST_RVR = (CPU_CLOCK_HZ / TICK_RATE_HZ) - 1U;
    SYST_CVR = 0;
    SYST_CSR = SYST_ENABLE | SYST_TICKINT | SYST_CLKSOURCE;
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

    SysTick_Init();

    while (1)
    {
    }
}