# SOS Beacon with Mode Button (ESP32)

An LED blinks SOS in Morse code. A button cycles through modes:
SOS → Slow blink → Fast blink → Off

## Components
ESP32, LED, resistor, push button (simulated in Wokwi)

## Connections
| Part   | ESP32 pin                 |
|--------|---------------------------|
| LED    | GPIO 18 (via resistor), GND |
| Button | GPIO 4, GND               |

## How it works
- Uses `millis()` instead of `delay()`, so the button stays responsive
- 30 ms debounce avoids false presses
- Dot = 200 ms, dash = 600 ms
- Slow blink toggles every 500 ms, fast every 100 ms

## Run it
Open the project in Wokwi, press Play, then press the button to change modes.

Wokwi link: <https://wokwi.com/projects/484738243989044225>
Demo video: <https://youtu.be/MNJR4Hju9Jk>
