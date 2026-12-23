# Button Controlled LED – STM32F401RE

## Overview
Implemented a button-controlled LED using register-level GPIO programming on the STM32 Nucleo-F401RE.

## Hardware
- STM32 Nucleo-F401RE
- External LED
- 220Ω resistor
- Jumper wires

## Connections
- PA6 → 220Ω resistor → LED anode
- LED cathode → GND
- Onboard user button → PC13

## Working
- PC13 is configured as GPIO input.
- PA6 is configured as GPIO output.
- The LED turns ON when the user button is pressed and OFF when released.

## Concepts Practised
- GPIO input and output configuration
- RCC peripheral clock enable
- Register-level programming
- Bit manipulation and masking
- Polling-based input detection

## Demo
[Watch Button Controlled LED Demo](Button_Controlled_LED_Demo.mp4)

## Tools
- STM32CubeIDE
- STM32F401RE
- Embedded C
