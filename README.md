# Arduino ADC to R-2R DAC Voltage Tracker

An Arduino Uno project that reads an analog voltage on pin **A0** and drives
an **R-2R ladder DAC** (built from resistors) on pins **D2–D9**, followed by
an **op-amp voltage follower**, so that the DAC output voltage closely tracks
the input voltage.

## Features

- Reads analog input on **A0** (10-bit ADC, 0–1023, 0–5 V)
- Drives an **R-2R ladder DAC** on **D2–D9** using `digitalWrite`
- Op-amp configured as **voltage follower (buffer)** after the ladder
- DAC output ≈ input voltage (tracks the input)
- Simple `displayBinary()` helper to write a value bit-by-bit

## Hardware Requirements

- **Arduino Uno** (or compatible, 5 V, 10-bit ADC)
- **R-2R ladder network**: 8 resistors on D2–D9
  - R = 10 kΩ, 2R = 20 kΩ (typical values)
- **Op-amp**: LM358 / MCP6002 / TL072 (rail-to-rail recommended, see notes)
- Breadboard, jumper wires
- Optional: LED + 1 kΩ resistor on the op-amp output for visual feedback

## Pinout

| Arduino Pin | Function         | R-2R Bit |
|-------------|------------------|----------|
| A0          | Analog Input     | —        |
| D2          | R-2R bit 0 (LSB) | Bit 0    |
| D3          | R-2R bit 1       | Bit 1    |
| D4          | R-2R bit 2       | Bit 2    |
| D5          | R-2R bit 3       | Bit 3    |
| D6          | R-2R bit 4       | Bit 4    |
| D7          | R-2R bit 5       | Bit 5    |
| D8          | R-2R bit 6       | Bit 6    |
| D9          | R-2R bit 7 (MSB) | Bit 7    |

## Circuit Overview

1. **R-2R ladder** connected to D2–D9:
   - Each digital pin drives a resistor `2R` into the ladder.
   - Series resistors between stages are `R`.
   - The LSB side has a `2R` to ground.
   - The ladder output node is the analog voltage.
2. **Op-amp buffer** (voltage follower):
   - Non-inverting input (+) ← ladder output node.
   - Inverting input (−) ← op-amp output (direct feedback).
   - Output → load / next stage.
   - Purpose: high input impedance (does not load the ladder) and low output
     impedance (can drive a load).

![Circuit Schematic](schematic.PNG)
*Figure 1: R-2R ladder + op-amp voltage follower*

## Code

```cpp
void setup() {
  for (int i = 2; i <= 9; i++) {
    pinMode(i, OUTPUT);
  }
}

void loop() {
  int sensorValue = analogRead(A0);

  char number = map(sensorValue, 0, 1023, 0, 127);

  displayBinary(number);
}

void displayBinary(int number) {
  for (int i = 2; i <= 9; i++) {
    int bitValue = bitRead(number, i - 2);
    digitalWrite(i, bitValue);
  }
}
```

## Behavior / Logic

```
loop():
    sensorValue = analogRead(A0)           // 0 .. 1023
    number      = map(sensorValue, 0, 1023, 0, 127)
    displayBinary(number)                  // write bits to D2..D9

displayBinary(number):
    for i = 2..9:
        bitValue = bitRead(number, i - 2)
        digitalWrite(i, bitValue)
```

- Input voltage ↑ → DAC output ↑
- Input voltage ↓ → DAC output ↓
- Output ≈ input (within the DAC/op-amp limits, see Notes)

## Build & Upload

1. Open `DAC.ino` in **Arduino IDE** (or PlatformIO).
2. Select **Board: Arduino Uno** and the correct **Port**.
3. Click **Upload**.

## Project Structure

```
DAC/DAC.ino   Main sketch
schematic.PNG
```

## Notes & Limitations

- **7-bit vs 8-bit mapping**: the sketch maps the ADC to `0..127` (7 bits),
  but the ladder has **8 bits** on D2–D9. `bitRead(number, 7)` is always 0,
  so **D9 (MSB) is never set** and the output only spans half the range.
  To use the full 8-bit ladder, change the mapping to:
  `map(sensorValue, 0, 1023, 0, 255)`.
- **`char` vs `int`**: `char` is signed on AVR (−128..127) and is too narrow
  for 8-bit values. Use `int` (or `uint8_t`) for `number`.
- **Glitches**: `digitalWrite` inside a loop updates bits one at a time, so the
  output can briefly glitch between bit updates. For cleaner output, write all
  bits in one port operation (`PORTD` / `PORTB`).
- **Resolution**: the Uno ADC is 10-bit (1024 steps); the ladder is limited by
  the number of bits actually driven.
- **Op-amp rail-to-rail**: LM358 cannot swing fully to 0 V or 5 V
  (typically ~0.1 V to Vcc − 1.5 V). For best tracking near the rails, use a
  rail-to-rail op-amp such as **MCP6002** or **TLC2272**.
- **Resistor tolerance**: use 1 % resistors (or better) for the R-2R ladder,
  otherwise the output steps will be uneven (INL/DNL errors).

## License

This project is licensed under the MIT License — see [LICENSE](LICENSE).

## Author

- Alireza Modaberi — [GitHub Profile](https://github.com/alirezamodaberi)
