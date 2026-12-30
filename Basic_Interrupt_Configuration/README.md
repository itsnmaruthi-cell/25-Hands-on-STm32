# STM32 Timer Interrupts

## Overview
Implemented interrupt-driven LED control using TIM1 and TIM2 on the STM32F401RE.

## Features
- Register-level timer configuration.
- TIM1 and TIM2 update interrupts.
- NVIC interrupt enable and priority configuration.
- Interrupt pending flag handling.
- LED control through interrupt service routines.
- Demonstration of interrupt priority handling.

## Timer Configuration

| Parameter | TIM1 | TIM2 |
|---|---:|---:|
| Prescaler | 1599 | 1599 |
| Auto-reload | 4999 | 14999 |
| Timer period | 500 ms | 1500 ms |
| Interrupt priority | 0 | 1 |
| LED pin | PA0 | PA1 |

## Working
- TIM1 generates an update interrupt every 500 ms and toggles PA0.
- TIM2 generates an update interrupt every 1500 ms and toggles PA1.
- Both timers operate independently.
- TIM1 has higher interrupt priority than TIM2.
- When both interrupts become pending simultaneously, TIM1 is serviced first.

## Hardware
- STM32 Nucleo-F401RE
- Two external LEDs
- Current-limiting resistors

## Video Demonstration
`Interrupt_Execution.mp4`

## Tools
- STM32CubeIDE
- STM32F401RE
- Embedded C
