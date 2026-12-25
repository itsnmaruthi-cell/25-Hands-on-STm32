# 8-Bit Parallel Communication Using STM32F401RE

## Overview

This project demonstrates 8-bit parallel data transmission using the STM32 NUCLEO-F401RE development board.

Eight LEDs are connected to GPIO pins PC0–PC7. Each LED represents one bit of the transmitted character. The STM32 converts an ASCII character into its binary representation and sets the corresponding GPIO pins HIGH or LOW.

This LED-based prototype helps demonstrate how parallel communication works.

## Hardware Used

- STM32 NUCLEO-F401RE
- 8 LEDs
- Breadboard
- Jumper wires
- Current-limiting resistors

## GPIO Connections

| STM32 Pin | LED |
|---|---|
| PC0 | LED 0 (LSB) |
| PC1 | LED 1 |
| PC2 | LED 2 |
| PC3 | LED 3 |
| PC4 | LED 4 |
| PC5 | LED 5 |
| PC6 | LED 6 |
| PC7 | LED 7 (MSB) |

## Working Principle

1. Configure GPIO pins PC0–PC7 as output pins.
2. Pass an ASCII character to the `sendChar()` function.
3. Extract individual bits using bitwise operations.
4. Set the corresponding GPIO pins HIGH or LOW.
5. LEDs display the binary representation of the character.

## Demonstration

### Character A
![Character A](images/A_Char.jpeg)

### Character B
![Character B](images/B_Char.jpeg)

### Character C
![Character C](images/C_Char.jpeg)

### Character D
![Character D](images/D_Char.jpeg)

## Example: ASCII Character 'A'

- ASCII value: `65`
- Binary representation: `01000001`

Only PC0 and PC6 are HIGH, so LED 0 and LED 6 turn ON.

## Software and Concepts

- STM32CubeIDE
- Embedded C
- Direct GPIO register access
- Memory-mapped peripheral registers
- Bitwise operations
- ASCII and binary representation

## Learning Outcomes

- Understanding 8-bit parallel communication.
- Configuring STM32 GPIO registers directly.
- Extracting individual bits using bitwise operations.
- Converting ASCII characters into binary output.
- Writing reusable GPIO functions.

---

**Microcontroller:** STM32F401RE  
**Communication:** 8-bit Parallel GPIO
