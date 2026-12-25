# 8-Bit Parallel Communication Using STM32F401RE

## Overview

This project demonstrates 8-bit parallel data transmission using the STM32 NUCLEO-F401RE development board.

Eight LEDs are connected to GPIO pins PC0–PC7. Each LED represents one bit of the transmitted character. The STM32 converts an ASCII character into its binary representation and sets the corresponding GPIO pins HIGH or LOW.

This is an LED-based prototype for understanding parallel communication.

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
3. Extract each bit from the character using bitwise operations.
4. Set the corresponding GPIO pin HIGH or LOW.
5. The LEDs display the binary representation of the character.

### Example

For the character **'A'**:

- ASCII value: `65`
- Binary representation: `01000001`

Expected LED output:

| GPIO Pin | PC7 | PC6 | PC5 | PC4 | PC3 | PC2 | PC1 | PC0 |
|---|---|---|---|---|---|---|---|---|
| Bit | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 1 |
| LED | OFF | ON | OFF | OFF | OFF | OFF | OFF | ON |

Therefore, only LED 0 and LED 6 turn ON.

## Software

- STM32CubeIDE
- Embedded C
- Direct GPIO register access
- Bitwise operations

## Project Demonstration

The following images demonstrate the LED output for different ASCII characters:

- `A_Char.jpeg`
- `B_Char.jpeg`
- `C_Char.jpeg`
- `D_Char.jpeg`

## Learning Outcomes

- Understanding 8-bit parallel communication.
- Configuring STM32 GPIO registers directly.
- Working with memory-mapped peripheral registers.
- Extracting individual bits using bitwise operations.
- Converting ASCII characters into binary output.
- Organising GPIO operations into reusable functions.

---

**Controller:** STM32F401RE  
**Communication:** 8-bit Parallel GPIO
