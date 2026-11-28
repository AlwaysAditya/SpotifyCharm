# Spotify Charm - ESP32-C3 Super Mini edition

Now-Playing display (title, artist, album art, progress, buttons) on a 1.8" ST7735 TFT.
Ported from the ESP32 project to the ESP32-C3 Super Mini.

## Wiring
| TFT | C3 Super Mini |
|-----|---------------|
| VCC, LED | 3V3 |
| GND | GND |
| SCK | GPIO 4 |
| SDA (MOSI) | GPIO 6 |
| A0 (DC) | GPIO 3 |
| RESET | GPIO 10 |
| CS | GPIO 7 |

Buttons (each between the pin and GND, no resistor needed):
GPIO 0 = Play/Pause, GPIO 1 = Next, GPIO 5 = Previous.

Power: battery -> TP4056 B+/B-; TP4056 OUT+ -> slide switch -> C3 **5V** pin; OUT- -> GND.

## 1. Spotify credentials
1. https://developer.spotify.com/dashboard -> Create app, Redirect URI `http://127.0.0.1:8888/callback`, API: Web API.
2. `pip install -r requirements.txt` then `python3 get_token.py` (enter Client ID/Secret).
3. Paste the printed `#define` lines into `src/config.h`, and fill in your Wi-Fi/hotspot name + password
   (if you have no second network, leave WIFI_SSID_2 as is; it is simply ignored).

Next/Prev/Play control needs Spotify Premium.

## 2a. Flash with PlatformIO (recommended)
Open this folder in VS Code + PlatformIO, click Upload. Done.
If it won't connect: hold BOOT, tap RST, release BOOT, upload again, then press RST.

## 2b. Flash with Arduino IDE
1. Install the ESP32 core (Espressif, 2.0.17 recommended) and libraries: TFT_eSPI, ArduinoJson (v7), TJpg_Decoder.
2. Replace `Arduino/libraries/TFT_eSPI/User_Setup.h` with `arduino_ide/User_Setup.h`.
3. Open `arduino_ide/spotify_charm_c3/spotify_charm_c3.ino` (edit `config.h` next to it).
4. Tools: Board **ESP32C3 Dev Module**, **USB CDC On Boot: Enabled**, Upload.

## Troubleshooting
| Problem | Fix |
|---|---|
| White/blank screen | PlatformIO uses Adafruit's ST7735 driver with hardware SPI mapped to the configured C3 pins at 8 MHz. It shows red, green, blue, white, and black before connecting to Wi-Fi, then reinitializes the display after connecting. If these colors never appear, verify TFT power, common GND, CS/DC/RST/SDA/SCK, and the panel controller. |
| Picture shifted / wrong colours | In `src/main.cpp`, change `initR(INITR_GREENTAB)` to the panel's matching `INITR_REDTAB` or `INITR_BLACKTAB`. |
| No Serial output | USB CDC On Boot must be enabled (already set in platformio.ini) |
| Wi-Fi won't connect | Use a 2.4 GHz hotspot (iPhone: Maximize Compatibility), verify the hotspot name/password in `src/config.h`, and keep the phone hotspot enabled while booting. Keep the phone nearby. The firmware uses a lower transmit power to reduce current spikes; check Serial Monitor at 115200 baud for the Wi-Fi status. |
| "Poll response: 401/403" | Re-run get_token.py; 403 usually means no Premium or app not authorised |
| Stays on "Not Playing" | Start playback on any Spotify device first |
