# Interrupt-Driven Button + PWM LED Fader

## Project Overview
This project demonstrates interrupt-driven button handling and PWM-based LED brightness control using Arduino Uno.

Each valid button press increases the LED brightness through five levels: 0%, 25%, 50%, 75%, and 100%. The project is completely simulated using Tinkercad Circuits.

## Components Used
- Arduino Uno R3
- Push Button
- LED
- 220 Ω Resistor
- Connecting Wires

## Circuit Connections

| Component | Arduino Pin |
|---|---|
| Push Button | D2 |
| LED (through 220 Ω resistor) | D9 |
| LED Cathode | GND |
| Button's opposite terminal | GND |

## Working Principle
1. The button is connected to external interrupt pin D2.
2. On pressing the button, an Interrupt Service Routine (ISR) is triggered.
3. A `volatile` flag communicates the interrupt event to the main program.
4. A 30 ms debounce interval prevents multiple triggers.
5. PWM output on D9 changes the LED brightness.
6. Each press advances the brightness level, returning to 0% after 100%.

## PWM and Timer Calculation

Arduino Uno operates at 16 MHz. Pin D9 uses Timer 1 in 8-bit Phase Correct PWM mode.

**PWM Frequency:**

$$
f_{PWM}=\frac{f_{CPU}}{N\times510}
$$

Where:
- CPU frequency = 16 MHz
- Prescaler = 64

$$
f_{PWM}=\frac{16,000,000}{64\times510}
$$

$$
\boxed{f_{PWM}\approx490.2\ Hz}
$$

**Duty Cycle:**

$$
D=\frac{\text{PWM Value}}{255}\times100
$$

| Brightness | PWM Value |
|---|---:|
| 0% | 0 |
| 25% | 64 |
| 50% | 128 |
| 75% | 191 |
| 100% | 255 |

## Technologies Used
- Embedded C/C++
- Arduino Uno
- External Interrupts
- ISR and Volatile Variables
- PWM and Hardware Timers
- Debouncing
- Tinkercad Circuits

## Simulation Result
The LED brightness changes sequentially with every valid button press. The Serial Monitor displays the corresponding brightness percentage.

**Simulation Platform:** Tinkercad Circuits

**Simulation Link:** https://www.tinkercad.com/things/1DmWLegGxPb-led-brightness

## Applications
- LED dimming systems
- Motor speed control
- Push-button interfaces
- Embedded control systems

## Conclusion
This project demonstrates the practical implementation of external interrupts, debouncing and timer-based PWM, providing hands-on experience with fundamental real-time embedded systems concepts.

**Note:** Arduino Uno uses AVR external interrupts, not ARM Cortex-M NVIC.
