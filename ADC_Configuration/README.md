# STM32 Internal Temperature Sensor Using ADC

## Overview

This project uses the internal temperature sensor of the STM32F401RE microcontroller to estimate its internal temperature.

ADC1 reads the sensor voltage through internal channel 16. The ADC result is converted into voltage, which is then used to calculate the temperature.

The calculated temperature is converted into an ASCII string and displayed using an 8-LED GPIO output.

## Hardware Used

- STM32 NUCLEO-F401RE
- 8 LEDs
- Breadboard
- Jumper wires

## Software and Tools

- STM32CubeIDE
- Embedded C
- STM32F401RE Reference Manual (RM0368)

## ADC Configuration

ADC1 is configured using direct register access.

| Parameter | Configuration |
|---|---|
| ADC Peripheral | ADC1 |
| Input Channel | Channel 16 |
| Input Source | Internal Temperature Sensor |
| Resolution | 8-bit |
| ADC Clock | 8 MHz |
| ADC Prescaler | PCLK2 / 2 |
| Sampling Time | 84 ADC cycles |
| Conversion Time | 11 ADC cycles |
| Total Conversion Time | 95 ADC cycles |

The internal temperature sensor is enabled using the `TSVREFE` bit in the ADC common control register (`ADC_CCR`).

## Temperature Calculation

### 1. ADC-to-Voltage Conversion

The ADC result is converted into the corresponding sensor voltage.

**Formula:**

\[
V_{SENSE} = \frac{ADC_{Result} \times V_{REF+}}{2^8 - 1}
\]

Where:

- `ADC_Result` = Digital value obtained from ADC data register.
- \(V_{REF+}\) = ADC reference voltage (3.3 V).
- \(V_{SENSE}\) = Internal temperature sensor output voltage.

### 2. Voltage-to-Temperature Conversion

The temperature is estimated using the following formula:

\[
T = 25 + \frac{V_{25} - V_{SENSE}}{AverageSlope}
\]

Where:

- \(V_{25} = 0.76\,V\)
- \(AverageSlope = 0.0025\,V/°C\)
- \(T\) = Estimated temperature in °C.

These are typical temperature sensor parameters.

## LED Display

The calculated temperature is converted into a string using `sprintf()`.

Each ASCII character is transmitted as an 8-bit pattern to GPIOC pins 0–7.

For example, if the temperature result is `59`, the string `"59"` produces two sequential LED patterns:

- Character `5`: LEDs 1, 4 and 5 ON.
- Character `9`: LEDs 0, 1, 4 and 5 ON.

## Project Demonstration

The demonstration video is included in this repository:

[Watch ADC Project Demonstration](ADC_Video.mp4)

## Key Concepts Practiced

- STM32 memory-mapped register access
- ADC peripheral configuration
- Internal temperature sensor interfacing
- ADC resolution and sampling time
- Bit manipulation
- Voltage and temperature calculations
- GPIO configuration
- ASCII-to-binary conversion
- Modular Embedded C programming

## Author

Embedded Systems Project – STM32F401RE
