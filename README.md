# STM32F411 – External Interrupt (EXTI) LED Control

![Platform](https://img.shields.io/badge/Platform-STM32F411-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C-orange)
![Architecture](https://img.shields.io/badge/Architecture-ARM%20Cortex--M4-green)
![Programming](https://img.shields.io/badge/Programming-Bare--Metal-red)
![Interrupt](https://img.shields.io/badge/Interrupt-EXTI0-purple)

## Overview

This project demonstrates **interrupt-driven GPIO programming** on the STM32F411 microcontroller using direct register-level access in Embedded C.

Unlike traditional polling-based GPIO control, this implementation uses an External Interrupt (EXTI) to detect a push-button press.

When the push button connected to PA0 is pressed, an interrupt is generated through EXTI Line 0. The Cortex-M4 NVIC handles the interrupt, and the Interrupt Service Routine (ISR) toggles the onboard LED connected to PD12.

The main program uses the ARM `WFI` (Wait For Interrupt) instruction to allow the CPU to sleep until an interrupt occurs.

## Hardware Requirements

- STM32F411 Discovery / compatible STM32F411 board
- Push button connected to PA0
- LED connected to PD12
- USB programming/debugging connection

## Pin Configuration

| Peripheral | GPIO Pin | Configuration |
|---|---|---|
| Push Button | PA0 | Digital Input |
| LED | PD12 | Digital Output |
| EXTI | EXTI0 | Rising Edge Trigger |

## Working Principle

1. Enable GPIOA and GPIOD peripheral clocks using RCC.
2. Enable the SYSCFG peripheral clock.
3. Configure PA0 as a digital input with an internal pull-down resistor.
4. Configure PD12 as a general-purpose output.
5. Map PA0 to EXTI Line 0 using SYSCFG_EXTICR1.
6. Configure EXTI0 to trigger on a rising edge.
7. Unmask EXTI0 and enable its interrupt in the NVIC.
8. Enter the main loop using the WFI instruction.
9. When the button is pressed, EXTI0 generates an interrupt.
10. The EXTI0_IRQHandler executes, applies a software debounce delay, and toggles the LED.
11. Clear the EXTI pending flag to allow subsequent interrupts.

## Registers Used

| Register | Purpose |
|---|---|
| RCC_AHB1ENR | Enables GPIO peripheral clocks |
| RCC_APB2ENR | Enables SYSCFG clock |
| GPIOA_MODER | Configures PA0 as input |
| GPIOA_PUPDR | Configures PA0 pull-down |
| GPIOD_MODER | Configures PD12 as output |
| GPIOD_ODR | Toggles LED output |
| SYSCFG_EXTICR1 | Routes PA0 to EXTI0 |
| EXTI_IMR | Unmasks EXTI0 interrupt |
| EXTI_RTSR | Enables rising-edge detection |
| EXTI_PR | Clears pending interrupt flag |
| NVIC_ISER0 | Enables EXTI0 interrupt in NVIC |

## Interrupt Architecture

The interrupt flow is:

```text
Push Button Press
       |
       v
   GPIO PA0
       |
       v
    EXTI Line 0
       |
       v
      NVIC
       |
       v
 EXTI0_IRQHandler()
       |
       v
 Software Debounce
       |
       v
 Toggle LED (PD12)
       |
       v
 Clear Pending Flag
       |
       v
 Return to Main Loop
```

## Important Concepts Learned

### 1. External Interrupts (EXTI)

External interrupts allow the microcontroller to respond to external hardware events without continuously checking GPIO input states.

### 2. NVIC (Nested Vectored Interrupt Controller)

The NVIC manages interrupt requests and controls interrupt enabling and prioritization in ARM Cortex-M microcontrollers.

### 3. Interrupt Service Routine (ISR)

```c
void EXTI0_IRQHandler(void)
{
    if (EXTI_PR & (1U << 0))
    {
        delay_debounce(80000);

        GPIOD_ODR ^= (1U << 12);

        EXTI_PR = (1U << 0);
    }
}
```

The ISR executes automatically when EXTI Line 0 generates an interrupt.

### 4. WFI – Wait For Interrupt

```c
for (;;)
{
    __asm__("wfi");
}
```

The CPU waits for an interrupt instead of continuously executing polling instructions.

### 5. Software Debouncing

Mechanical push buttons can produce multiple electrical transitions during a single press.

A delay is used here as a basic software debounce technique.

## Project Structure

```text
STM32F411-EXTI-Interrupt-LED-Control/
│
├── README.md
├── main.c
├── startup_stm32f411vetx.s
├── linker_script.ld
└── LICENSE
```

## Learning Outcomes

Through this project, I explored:

- Bare-metal STM32 programming
- GPIO register configuration
- External interrupt configuration
- EXTI and NVIC architecture
- Interrupt Service Routine implementation
- Rising-edge interrupt detection
- Software switch debouncing
- Atomic interrupt pending flag clearing
- ARM Cortex-M4 WFI instruction
- Interrupt-driven embedded system design

## Future Improvements

- Implement timer-based button debouncing.
- Explore falling-edge and both-edge interrupts.
- Configure interrupt priorities.
- Implement UART communication inside an interrupt-driven application.
- Explore low-power modes and wake-up sources.

## Author

**Hariharan B**

- GitHub: [hariharan07-uv](https://github.com/hariharan07-uv)
- LinkedIn: [Hariharan Balakrishnan](https://www.linkedin.com/in/hariharan-balakrishnan-401a66329/)

---

*Learning Embedded Systems one interrupt at a time.*
