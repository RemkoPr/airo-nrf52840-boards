# RS-485 test (Halberd v3)

A passthrough between the serial monitor and the RS-485 bus, with a switch for the 120 Ω termination.

## What it does

Open the serial monitor at 115200 (set line ending to "Newline").

- Type a line and press enter: the line is sent over RS-485.
- Anything that arrives on the RS-485 bus is printed as `received: ...`.
- `/term on` and `/term off` switch the 120 Ω termination between A and B. It also switches itself off after 60 seconds.

## Setup

1. Install the **ArduinoRS485** library: Arduino IDE > Tools > Manage Libraries, search "ArduinoRS485" and install.
2. Select the board "AIRO Halberd v3".
3. Connect A and B to a second RS-485 device: another Halberd running this sketch, or a USB-RS485 adapter. Connect ground as well.
4. Upload and open the serial monitor.

With PlatformIO, add `lib_deps = arduino-libraries/ArduinoRS485` to `platformio.ini`.

## Notes

- The board package already sets up the library for the Halberd (transceiver on `Serial2`, driver enable on `RS485_DE`), so `RS485.beginTransmission()` and `RS485.endTransmission()` switch the driver for you.
- Driver enable also disables the receiver, so the board does not hear its own bytes.
- Termination is only needed at the two ends of a long bus. With two boards next to each other, leave it off, or switch it on at one board only.
