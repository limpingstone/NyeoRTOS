#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

int main(void);

void Reset_Handler(void);
void Default_Handler(void);
void IRQ0_Handler(void);
void IRQ1_Handler(void);
void SysTick_Handler(void);

__attribute__((section(".isr_vector"), used))
const uintptr_t vector_table[] =
{
    (uintptr_t)&_estack,         // Initial MSP
    (uintptr_t)Reset_Handler,    // Reset
    (uintptr_t)Default_Handler,  // NMI
    (uintptr_t)Default_Handler,  // HardFault
    (uintptr_t)Default_Handler,  // MemManage
    (uintptr_t)Default_Handler,  // BusFault
    (uintptr_t)Default_Handler,  // UsageFault
    0, 0, 0, 0,                 // Reserved
    (uintptr_t)Default_Handler,  // SVCall
    (uintptr_t)Default_Handler,  // DebugMonitor
    0,                          // Reserved
    (uintptr_t)Default_Handler,  // PendSV
    (uintptr_t)SysTick_Handler,  // SysTick
    (uintptr_t)IRQ0_Handler,     // IRQ 0
    (uintptr_t)IRQ1_Handler      // IRQ 1
};

void Default_Handler(void)
{
    while (1)
    {
    }
}

void Reset_Handler(void)
{
    // Copy initialized data from CODE to RAM
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata)
    {
        *dst++ = *src++;
    }

    // Zero-initialize .bss
    dst = &_sbss;

    while (dst < &_ebss)
    {
        *dst++ = 0;
    }

    // Start application
    main();

    while (1)
    {
    }
}
