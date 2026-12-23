# STM32 LED Toggle – GPIO Register Programming

## Overview
Implemented an external LED blinking application using the STM32F401RE (NUCLEO-F401RE).

Configured GPIOA registers through direct memory-mapped register access using a custom C structure.

The external LED connected to PA6 toggles every second.

## Hardware
- STM32 NUCLEO-F401RE
- Red LED
- 220 Ω resistor
- Breadboard and jumper wires

## Connections

| Connection | Pin |
| STM32 PA6 | 220 Ω resistor → LED Anode (+) |
| LED Cathode (−) | GND |

## Registers Used

- **RCC_AHB1ENR:** Enable GPIOA clock.
- **MODER:** Configure PA6 as output.
- **OTYPER:** Select push-pull output.
- **OSPEEDR:** Configure low output speed.
- **PUPDR:** Disable pull-up and pull-down.
- **ODR:** Toggle PA6.

## Concepts Practised
- Memory-mapped I/O
- C structures for peripheral registers
- Bitwise operations
- GPIO configuration
- Hardware debugging using STM32CubeIDE

## Result

Successfully implemented and tested external LED blinking using direct GPIO register access.

See `LED_Blinking_Demo.mp4` for the working demonstration.
[Watch LED Blinking Demo](LED_Blinking_Demo.mp4)
## Tools
STM32CubeIDE | Embedded C | STM32F401RE
