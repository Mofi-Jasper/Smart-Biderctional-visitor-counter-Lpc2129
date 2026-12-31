# Bidirectional Visitor Counter with Automatic Room Light and Fan Control

An LPC2129 (ARM7) project that counts people entering and leaving a room, controls the light and fan, and reports status over Bluetooth.

## Features

- Two-way counting with two IR sensors
- Automatic room light and fan control
- Buzzer and `FULL CAPACITY` message at 5 persons
- Live count on a 16×2 LCD
- Status updates and fan control over Bluetooth (HC-05)
- Count reset using an external interrupt

## Project Files

| File | Purpose |
|---|---|
| `main.c` | Counting, outputs, Bluetooth and interrupt |
| `delay.h` | Millisecond delay using Timer0 |
| `template.h` | LCD driver functions |

## Hardware

- LPC2129 development board
- 2 × IR sensors
- HC-05 Bluetooth module
- DC motor (fan) with L293D driver
- 16×2 LCD, LED, buzzer and reset switch

## Pin Connections

| LPC2129 pin | Connection |
|---|---|
| P0.0–P0.7 | LCD data D0–D7 |
| P0.10 | LCD E |
| P0.11 | LCD RS |
| P0.8 (TXD1) | HC-05 RXD |
| P0.9 (RXD1) | HC-05 TXD |
| P0.12 | IR sensor 1 (outside) |
| P0.13 | IR sensor 2 (inside) |
| P0.14 | Room light LED |
| P0.15 | L293D input (fan) |
| P0.16 (EINT0) | Reset switch |
| P0.17 | Buzzer |

Sensors and outputs are active low.

## How It Works

| Event | Result |
|---|---|
| Sensor 1, then sensor 2 | Count increases |
| Sensor 2, then sensor 1 | Count decreases (not below 0) |
| Count above 0 | Light ON, fan ON (auto mode) |
| Count 5 or more | Buzzer ON |

## Bluetooth Commands

UART1, 9600 baud, 8N1.

| Send | Action |
|---|---|
| `1` | Fan ON (manual mode) |
| `0` | Fan OFF (manual mode) |
| `A` | Automatic mode |

Example status message:

```
COUNT=2
FAN=ON
MODE=AUTO
```

## Build and Run

1. Create a Keil µVision project for the LPC2129.
2. Add `main.c`, `delay.h` and `template.h` to the project folder.
3. Use a 15 MHz peripheral clock (PCLK) for the correct baud rate.
4. Build the HEX file and flash it to the board.
5. Pair your phone with the HC-05 and open a Bluetooth terminal app.

## Known Limitation

The program waits indefinitely for the second sensor, so an incomplete crossing stalls it. A timeout is a planned improvement.

## Author

**Mofi Jasper Immanuel**
mofiimmanuel@gmail.com
