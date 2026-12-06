# Helix

![Platform](https://img.shields.io/badge/Platform-ESP32--S3-blue)
![Framework](https://img.shields.io/badge/Framework-Arduino-00979D?logo=arduino)
![IDE](https://img.shields.io/badge/IDE-PlatformIO-orange?logo=platformio)
![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus)
![License](https://img.shields.io/badge/License-MIT-green)
![Status](https://img.shields.io/badge/Status-In_Development-yellow)

> A modular handheld companion built on the ESP32-S3.

Helix is an open-source handheld device built from scratch around the ESP32-S3.

The project explores embedded systems, hardware integration, user interface design, connectivity, and firmware architecture by building a practical device with physical controls and a custom UI.

Rather than replacing a smartphone, Helix is designed as a dedicated companion for quick interactions with media, productivity tools, and connected devices.

## Current Capabilities

- ✅ ESP32-S3 firmware running with PlatformIO
- ✅ ST7789 display
- ✅ Physical button input with debouncing and hold/repeat events
- ✅ SD card music library
- ✅ MP3 playback through PCM5102A I2S DAC
- ✅ Playlist navigation and Play Random
- ✅ Album artwork
- ✅ Audio metadata
- ✅ Volume control
- ✅ Stopwatch
- ✅ Pomodoro timer
- ✅ Settings application
- ✅ Persistent settings
- ✅ Runtime theme customization
- ✅ About page
- ✅ Modular UI and reusable widgets
- 🚧 Bluetooth media controller (BLE)
- 🚧 Battery and power management

## Planned Features

- Bluetooth media controller — control playback and volume on any paired phone, tablet, or computer
- Calendar
- To-do list
- Password Key — type stored credentials into a paired device over BLE
- Power management
- Display brightness control (requires a display module with a backlight pin)
- More to come ...

### Bluetooth Notes

The ESP32-S3 supports **Bluetooth Low Energy (BLE) only** — it has no Bluetooth Classic radio.
This means Helix **cannot** stream audio to or from Bluetooth headphones/speakers (A2DP).

Helix uses BLE for:

- **HID (keyboard / media keys)** — acting as a wireless media remote or password typer
- **Custom GATT services** — future companion features (e.g. time sync, notifications)

## Hardware

Helix currently uses:

- ESP32-S3
- ST7789 TFT display
- PCM5102A I2S DAC
- microSD storage
- Physical navigation buttons
- Rechargeable battery system

Detailed wiring and GPIO assignments are documented in [pinouts.md](docs/pinouts.md).

## Project Goals

Helix is being built primarily to explore and learn:

- Embedded C/C++
- ESP32 development
- Bluetooth
- Embedded UI design
- Storage and file systems
- Audio hardware
- Power management
- Hardware prototyping
- Firmware architecture

## Development

Firmware is built using PlatformIO with the Arduino framework.

The project is being developed incrementally, with individual hardware and software components tested before integration.
