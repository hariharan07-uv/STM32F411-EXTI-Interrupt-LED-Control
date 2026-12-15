#include <stdint.h>

// Base addresses for STM32F411
#define RCC_BASE        0x40023800UL
#define GPIOA_BASE      0x40020000UL
#define GPIOD_BASE      0x40020C00UL
#define SYSCFG_BASE     0x40013800UL
#define EXTI_BASE       0x40013C00UL
#define NVIC_ISER0      (*(volatile uint32_t *)0xE000E100UL) // Cortex-M4 NVIC Set-Enable Reg 0

// RCC registers
#define RCC_AHB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB2ENR     (*(volatile uint32_t *)(RCC_BASE + 0x44))

// GPIOA registers (Button on PA0)
#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_PUPDR     (*(volatile uint32_t *)(GPIOA_BASE + 0x0C))

// GPIOD registers (LED on PD12)
#define GPIOD_MODER     (*(volatile uint32_t *)(GPIOD_BASE + 0x00))
#define GPIOD_ODR       (*(volatile uint32_t *)(GPIOD_BASE + 0x14))

// SYSCFG External Interrupt Configuration Register 1 (maps EXTI0..EXTI3)
#define SYSCFG_EXTICR1  (*(volatile uint32_t *)(SYSCFG_BASE + 0x08))

// EXTI registers
#define EXTI_IMR        (*(volatile uint32_t *)(EXTI_BASE + 0x00)) // Interrupt Mask Register
#define EXTI_RTSR       (*(volatile uint32_t *)(EXTI_BASE + 0x08)) // Rising Trigger Selection Reg
#define EXTI_PR         (*(volatile uint32_t *)(EXTI_BASE + 0x14)) // Pending Register

static void delay_debounce(volatile uint32_t count) {
    while (count--) {
        __asm__("nop");
    }
}

int main(void) {
    // 1. Enable clocks for GPIOA (AHB1 bit 0), GPIOD (AHB1 bit 3), and SYSCFG (APB2 bit 14)
    RCC_AHB1ENR |= (1U << 0) | (1U << 3);
    RCC_APB2ENR |= (1U << 14);

    // 2. Configure PA0 as Input with Pull-Down
    GPIOA_MODER &= ~(3U << (0 * 2));
    GPIOA_PUPDR &= ~(3U << (0 * 2));
    GPIOA_PUPDR |=  (2U << (0 * 2));

    // 3. Configure PD12 as Output
    GPIOD_MODER &= ~(3U << (12 * 2));
    GPIOD_MODER |=  (1U << (12 * 2));

    // 4. Route PA0 to EXTI Line 0 via SYSCFG_EXTICR1 (Bits 3:0 = 0000 selects Port A)
    SYSCFG_EXTICR1 &= ~(0xFU << 0);

    // 5. Configure EXTI Line 0: Unmask interrupt & select Rising Edge trigger
    EXTI_IMR  |= (1U << 0);
    EXTI_RTSR |= (1U << 0);

    // 6. Enable EXTI0 interrupt in Cortex-M4 NVIC (IRQ #6 -> Bit 6 in NVIC_ISER0)
    NVIC_ISER0 |= (1U << 6);

    // 7. Main loop does nothing; CPU sleeps until an interrupt arrives
    for (;;) {
        __asm__("wfi"); // Wait For Interrupt (low-power sleep)
    }
}

// Interrupt Service Routine (name must match startup_stm32f411vetx.s vector table)
void EXTI0_IRQHandler(void) {
    // Check if EXTI Line 0 triggered the interrupt
    if (EXTI_PR & (1U << 0)) {
        // Simple debounce delay to filter mechanical contact bounce
        delay_debounce(80000);

        // Toggle PD12 LED
        GPIOD_ODR ^= (1U << 12);

        // Clear the pending interrupt flag by writing '1' to bit 0 of EXTI_PR
        EXTI_PR = (1U << 0);
    }
}
