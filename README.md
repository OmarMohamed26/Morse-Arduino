# Arduino UNO Morse Code Generator

An Arduino UNO R3 Morse code generator built for **CSE321 — Computer Organization (Lab 1)** at Alexandria University.

In addition to transmitting the baseline `SOS` distress signal, this implementation provides a generalized alphanumeric encoder (`A–Z`, `0–9`) using a **bit-packed lookup table stored in Flash memory (`PROGMEM`)** to minimize SRAM usage on the ATmega328P.

## Demo

A recorded demonstration using the onboard `L` LED (`LED_BUILTIN`, pin 13) with an overlaid real-time Morse decoder is included in [`omar morse.mp4`](./omar%20morse.mp4), blinking `"OMAR MOHAMED"` (see [`omar.txt`](./omar.txt) for the reference sequence).

## Features

- **Full alphanumeric support:** Encodes `A–Z` (case-insensitive) and `0–9`, plus spaces between words.
- **Memory-efficient lookup table:** Every character is packed into a single `uint8_t` and stored in Flash memory via `PROGMEM` (36 bytes total in Flash, 0 bytes of SRAM).
- **Standard ITU timing:** Configurable base unit duration (`DOT_PULSE_DURATION`, default `500 ms`):
  - Dot (`.`): `1u`
  - Dash (`-`): `3u`
  - Inter-element gap: `1u`
  - Inter-letter gap: `3u` (`1u` trailing element gap + `2u`)
  - Inter-word gap: `7u` (`3u` trailing letter gap + `4u`)
- **Serial debug mode:** Uncomment `#define DEBUG` in `morse.ino` to print and verify all 36 decoded lookup table entries over `Serial` at `9600` baud.

## Bit-Packing Format

Each entry in `lookup[]` is a single `uint8_t`:

| Bits | Purpose |
| --- | --- |
| `[7:3]` | Morse sequence from MSB (`0` = dot `.`, `1` = dash `-`) |
| `[2:0]` | Sequence length (`1` to `5`) |

Example: `'A'` (`.-`, length 2) is stored as `0b01000010`.

## Hardware

- Arduino UNO R3 (ATmega328P, 16 MHz)
- Onboard LED on pin `13` (`LED_BUILTIN`) — no external circuit required
- USB cable

## Usage

1. Open [`morse.ino`](./morse.ino) in the Arduino IDE (or `arduino-cli`).
2. Customize the message and speed if desired:
   ```cpp
   const unsigned long DOT_PULSE_DURATION = 500; // ms per time unit
   const char *str = "SOS";
   ```
3. Select **Arduino UNO** and the correct serial port, then upload.

*(Optional)* Uncomment `#define DEBUG` at the top of `morse.ino` and open the Serial Monitor at `9600` baud to verify every character in the lookup table.

## Repository Structure

| File | Description |
| --- | --- |
| `Lab_01.pdf` | Lab 1 assignment specification (CSE321) |
| `morse.ino` | Arduino sketch with the `PROGMEM` bit-packed lookup table and Morse encoder |
| `omar morse.mp4` | Demo video showing `"OMAR MOHAMED"` with a synchronized Morse overlay |
| `omar.txt` | Reference Morse code breakdown for `"OMAR MOHAMED"` |
| `report.md` | Lab 1 report source (Markdown / Pandoc) |
| `report.pdf` | Compiled Lab 1 report PDF |

## Authors

- **Omar Mohamed Abd-El-Mohsen Moustafa** (`24010467`)

