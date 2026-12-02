# Servo bus test (Halberd v3)

Talks to a Feetech serial servo (SCS/STS protocol) over the servo bus on J7.3 (D4).

## What it does

Open the serial monitor at 115200 and type one letter:

| Key | Action |
|---|---|
| `p` | Ping the servo. Prints whether it answered. |
| `r` | Read the current position (0 to 4095). |
| `+` / `-` | Move the servo a little (100 steps) from where it is. |

## Setup

1. Select the board "AIRO Halberd v3".
2. Connect the servo bus wire to J7.3 (D4), plus the servo's supply and ground.
3. Edit `SERVO_ID` and `SERVO_BAUD` at the top of `servo_bus_test.ino` to match the servo. A new Feetech servo is usually ID 1 at 1 Mbaud.
4. Upload and open the serial monitor.

## Files

- `servo_bus_test.ino`: the test itself. It passes the bus pins to `bus.begin(SERVO_BUS_TX, SERVO_BUS_RX, baud)` and calls `ping`, `readPosition` and `setPosition`.
- `ServoBus.h` / `ServoBus.cpp`: the bus driver. It runs the nRF52840 UARTE1 with DMA, builds the servo frames and checks the replies. You don't need to read it to use the test.

## How the bus works

The bus is a single wire. `SERVO_BUS_TX` pulls it low through Q8/Q9 and `SERVO_BUS_RX` (the same pin as D4) reads it, so every byte sent is heard again as an echo. The driver skips that echo before reading the reply.
