# Using these boards with PlatformIO

This is the PlatformIO alternative to the Arduino IDE. It works for the Halberd boards (and any other board with a folder in `src/variants/`).

## What you need

1. [PlatformIO](https://platformio.org/install) (the VS Code extension or `pip install platformio`).
2. This git repo, cloned on your computer:
   ```
   git clone https://github.com/RemkoPr/airo-nrf52840-boards.git
   ```
   Only the `src/variants/` folder is used. You don't need the zip files or the Arduino package.

PlatformIO downloads the Arduino core and the compiler by itself on the first build.

## Set up a project

1. Copy the files from this folder into your project: `platformio.ini` and `src/main.cpp`.
2. Open `platformio.ini` and set `board_build.variants_dir` to the `src/variants` folder of the clone:
   ```
   board_build.variants_dir = /home/me/airo-nrf52840-boards/src/variants
   ```
   If your project lives inside the clone, the default `../src/variants` already works. Relative paths are relative to the project folder.
3. Pick the board with `board_build.variant`, for example `HALBERD_V3`. The names are the folder names in `src/variants/`.
4. Build and upload:
   ```
   pio run -t upload
   ```
   Open the serial monitor with `pio device monitor`.

## Notes

- Keep `board = nano33ble`. It only provides the core. The variant folder replaces the pins and settings.
- To update the boards, run `git pull` in the clone.
- Some boards may need a bootloader first. After that, `pio run -t upload` works over USB.
