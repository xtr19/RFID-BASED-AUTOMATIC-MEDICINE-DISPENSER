# RFID-Based Automatic Medicine Dispenser

An ESP32-based smart medicine dispenser prototype that combines RFID patient authentication, scheduled alarm timing, and planned automated dispensing. The current firmware supports RFID verification, RTC-based scheduling, status LEDs, and a buzzer.

> **Project status:** In development. Servo-based dispensing and the complete mechanical control sequence are not yet implemented in the main firmware.

## Overview

The project aims to help patients—especially older adults—receive the correct medicine at the correct scheduled time. At the configured time, the device activates an alarm and waits for an authorized RFID card.

The medicine dispenser uses a mechanical multi-disk concept for medicine storage and dosage control. The planned design includes rotating medicine compartments, controlled collection positions, and a servo-operated output mechanism.

## How It Works

1. The DS3231 RTC provides the current date and time.
2. At the configured alarm hour and minute, the red LED and buzzer activate.
3. The patient presents an RFID card to the MFRC522 reader.
4. The firmware compares the card UID with the authorized UID.
5. A valid card stops the alarm and turns on the green LED.
6. Servo dispensing logic is marked for future implementation in the current firmware.

## Hardware

- ESP32 development board
- MFRC522 RFID reader module
- DS3231 real-time clock module
- Three servo motors for the planned dispensing mechanism
- Red and green status LEDs
- Active buzzer
- Mechanical rotating and fixed disk assembly
- External power supply appropriate for the ESP32 and servo motors

## Pin Configuration

| Component | ESP32 GPIO |
| --- | ---: |
| RFID SDA / SS | 5 |
| RFID RST | 13 |
| Red LED | 2 |
| Green LED | 4 |
| Buzzer | 32 |
| Servo 1 | 25 |
| Servo 2 | 26 |
| Servo 3 | 27 |

## Software and Libraries

The project is configured with PlatformIO and the Arduino framework for an ESP32 board.

- `RTClib` — DS3231 RTC communication
- `MFRC522` — RFID reader communication
- `ESP32Servo` — servo control support
- Serial monitor speed: `115200`

## Getting Started

### 1. Install PlatformIO

Install Visual Studio Code and the PlatformIO IDE extension.

### 2. Open the Project

Clone or download the repository, then open its root directory in PlatformIO.

```bash
git clone https://github.com/xtr19/RFID-BASED-AUTOMATIC-MEDICINE-DISPENSER.git
cd RFID-BASED-AUTOMATIC-MEDICINE-DISPENSER
```

### 3. Connect the Hardware

Connect the RFID reader, RTC, LEDs, buzzer, and ESP32 according to the pin configuration above. Confirm that all servo and ESP32 power requirements are met before enabling mechanical hardware.

### 4. Configure the Firmware

In `src/main.cpp`:

- Replace `allowedUID` with the UID of the authorized RFID card.
- Change `alarmHour` and `alarmMinute` to set the medicine time.
- RTC time adjustment behavior is currently enabled in `setup()`. Upload once with the RTC adjustment line enabled, verify the time, and disable the line for normal operation if required.

### 5. Configure PlatformIO Ports

The current `platformio.ini` defaults to `COM3` for upload and serial monitoring:

```ini
monitor_port = COM3
upload_port = COM3
```

Change these values to your board's actual Windows COM port or remove them for automatic port detection.

### 6. Build and Upload

```bash
pio run
pio run --target upload
pio device monitor
```

## Current Implementation

The current firmware provides:

- ESP32 startup and serial diagnostics
- MFRC522 initialization and error detection
- DS3231 RTC initialization
- RTC time adjustment
- One configurable daily alarm time
- Authorized and unauthorized RFID UID handling
- Red alarm LED and buzzer control
- Green success LED indication
- Servo pin definitions for planned motor control

Servo dispensing has not yet been implemented in `src/main.cpp`.

## Planned Mechanical Design

The intended dispenser mechanism consists of:

- Three medicine compartments
- A rotating top disk
- A fixed middle disk
- A rotating bottom collection disk
- A slanted output disk
- One servo for compartment selection
- One servo for collection-position control
- One servo for pushing the collected tablets outward
- Medicine detection using an ultrasonic sensor or a more reliable tablet-counting sensor

## Mobile Application

A future mobile application may allow authorized users to:

- Add or update patient information
- Set medicine schedules
- Select medicine compartments
- Configure required tablet quantities
- View dispensing status and history

## Known Limitations

- Servo dispensing logic is not yet implemented.
- Only one fixed alarm time is defined in the current firmware.
- The authorized UID is hard-coded in source code.
- The RTC is adjusted on upload because of the enabled `rtc.adjust(...)` call.
- Tablet dispensing is not mechanically or electrically validated in the current code.
- The project does not yet include a tablet count or weight sensor.
- Medicine schedules and patient data are not yet managed through a database or mobile application.

## Safety Notice

This project is a prototype and must not be relied upon for critical medication administration. Medicine dosage, timing, dispensing, and device behavior should be independently verified. A pharmacist or healthcare professional should review all medication schedules and safety requirements before use.

## Future Improvements

- Implement servo-based dispensing sequences
- Add multiple patient and medicine schedules
- Add dosage count verification
- Add an LCD or OLED display
- Add mobile notifications and alerts
- Add Wi-Fi and cloud synchronization
- Add medicine-level and battery-level detection
- Add battery backup
- Improve tablet detection with an IR break-beam sensor or weight sensor
- Add secure card enrollment and UID management

## Repository Structure

```text
.
├── include/      # Header-related project content
├── lib/          # Local library directory
├── src/
│   ├── main.cpp       # Current ESP32 firmware
│   └── main2.cpp.bak  # Earlier firmware or reference code
├── test/         # PlatformIO test directory
├── platformio.ini
└── README.md
```

## License

No license has been specified in this repository.
