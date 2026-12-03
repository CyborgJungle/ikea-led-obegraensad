<!-- markdownlint-disable MD024 MD033 -->

# OBEGRÄNSAD Live

A fork of [ph1p/ikea-led-obegraensad](https://github.com/ph1p/ikea-led-obegraensad), the ESP32 mod that turns the IKEA OBEGRÄNSAD LED wall lamp into a 16×16 canvas you control over WiFi. This fork keeps the original's firmware and hardware setup, and adds **its own app design** and **new modes**.

> **This is a fork.** The hardware hack, the firmware base and most modes come from [Philip Stapelfeldt (ph1p)](https://github.com/ph1p) and the contributors of the original project, under its [MIT license](LICENSE). What is new here is listed under [What this fork adds](#what-this-fork-adds). Bug fixes that also belong in the original are welcome there.

> **⚠ Disclaimer**: Use this code and instructions at your own risk! Improper use may damage the device.

<p>
  <img src="docs/app-home.png" width="32%" alt="Home: the live lamp, the mode that is showing, brightness" />
  <img src="docs/app-modes.png" width="32%" alt="The mode picker: every mode as a colour bar, in groups" />
  <img src="docs/app-mode.png" width="32%" alt="Mode: Lavalamp with its speed slider" />
</p>
<p>
  <img src="docs/app-moon.png" width="32%" alt="Mode: Moon with tonight's phase, seen from Rotterdam" />
  <img src="docs/app-camera.png" width="32%" alt="The camera page: the phone's camera live on the lamp, with brightness, contrast, back/front and invert" />
  <img src="docs/app-splash.png" width="32%" alt="The start-up screen while the app connects to the lamp" />
</p>

## Table of Contents

- [OBEGRÄNSAD Live](#obegränsad-live)
  - [Table of Contents](#table-of-contents)
  - [What this fork adds](#what-this-fork-adds)
    - [A new app design](#a-new-app-design)
    - [New modes](#new-modes)
    - [Speed for every ambient mode](#speed-for-every-ambient-mode)
    - [Other changes](#other-changes)
  - [All modes](#all-modes)
  - [Quick Start](#quick-start)
  - [Hardware Setup](#hardware-setup)
    - [Opening the Lamp](#opening-the-lamp)
    - [Understanding the Panels](#understanding-the-panels)
    - [Pin Configuration](#pin-configuration)
    - [Alternate Button Wiring](#alternate-button-wiring)
  - [Software Setup](#software-setup)
    - [ESP32 Setup with VS Code and PlatformIO](#esp32-setup-with-vs-code-and-platformio)
    - [WiFi Configuration](#wifi-configuration)
      - [Resetting WiFi](#resetting-wifi)
      - [DNS Servers](#dns-servers)
  - [OTA Updates](#ota-updates)
    - [Configuration](#configuration)
    - [Uploading](#uploading)
    - [Visual Feedback](#visual-feedback)
  - [HTTP API Reference](#http-api-reference)
    - [Device Information](#device-information)
    - [Plugin Control](#plugin-control)
    - [Display Control](#display-control)
      - [Set Brightness](#set-brightness)
      - [Scheduled Brightness](#scheduled-brightness)
      - [Get Display Data](#get-display-data)
    - [Settings](#settings)
    - [Message Display](#message-display)
      - [Display a Message](#display-a-message)
      - [Remove a Message](#remove-a-message)
    - [Plugin Scheduler](#plugin-scheduler)
      - [Set Schedule](#set-schedule)
      - [Start Schedule](#start-schedule)
      - [Stop Schedule](#stop-schedule)
      - [Clear Schedule](#clear-schedule)
    - [Storage Management](#storage-management)
      - [Clear Storage](#clear-storage)
  - [DDP (Display Data Protocol)](#ddp-display-data-protocol)
    - [Python project setup with Poetry](#python-project-setup-with-poetry)
    - [Quick Start](#quick-start-1)
    - [Using ddp.py](#using-ddppy)
    - [Protocol Specification](#protocol-specification)
  - [Home Assistant Integration](#home-assistant-integration)
    - [HACS Integration (Recommended)](#hacs-integration-recommended)
    - [HTTP API Integration](#http-api-integration)
  - [Development](#development)
    - [Arduino/C++ Development](#arduinoc-development)
    - [Frontend Development](#frontend-development)
    - [Code Quality](#code-quality)
    - [Plugin Development](#plugin-development)
      - [**1. Create Plugin Files**](#1-create-plugin-files)
      - [**2. Register Plugin in main.cpp**](#2-register-plugin-in-maincpp)
  - [Troubleshooting](#troubleshooting)
    - [Flickering Panel](#flickering-panel)
    - [Microcontroller is stuck in boot loop / flickering panel / black panel](#microcontroller-is-stuck-in-boot-loop--flickering-panel--black-panel)

## What this fork adds

### A new app design

The web app the lamp serves is redesigned from scratch, made to be added to an iPhone home screen and used like an app.

- **Four tabs.** **Home** shows the lamp live, the mode that is showing and the brightness. **Mode** is the mode on the lamp with its own settings. **Routine** plays modes in turn, with night dimming and set hours. **Settings** holds appearance, rotation, the device's state, time zone and weather location.
- **A mode picker** with every mode as a big colour bar, grouped into *Make your own*, *Time & weather*, *Ambient*, *Games* and *Connect*. Picking one switches the lamp and opens it in the Mode tab.
- **Built for the phone.** Every page fits an iPhone 13 screen without scrolling where it can (the lamp preview gives way to the controls). The tab bar stays put, steps aside while you type, and sits right even when iOS gives a home screen app a shorter screen than the phone has. There is no swipe-back between pages, the app's own buttons do that.
- **Its own look** in light and dark, following the phone or set by hand: warm greys with an orange accent, large bold type and soft LED previews.
- **Always in step with the lamp.** A mode or brightness change from anywhere (the app, the button, a routine, or a home automation calling the [HTTP API](#http-api-reference)) shows in every open app.
- **A start-up screen** of glowing rings while the app connects, and an app icon for the home screen.

### New modes

| Mode | What it does |
| :--- | :--- |
| **Lavalamp** (mode 45) | A lava lamp: wax resting on the bottom heats up, swells and rises slowly, cools near the top and sinks back. Soft, glowing edges like Blobs, but driven by temperature instead of bouncing; one trip up and down takes about a minute. |
| **Clouds** (mode 46) | An endless, abstract cloud texture **steered by the real sky**. Every 10 minutes the lamp fetches the newest infrared satellite image of the area around Amsterdam (Meteosat, EUMETSAT, no account needed): where it is cloudy the texture thickens, and it drifts in the direction the real clouds move. It never repeats. Works day and night. *Meteosat data © EUMETSAT.* |
| **Moon** (mode 47) | The moon as it is now, from new through crescent, half and gibbous to full, with its dark seas. Seen from your weather location: the lit side points at the sun and the moon is tilted as it stands in your sky, turning through the night; a thin crescent shows the faint earthlight on its dark part. The phase is worked out on the lamp from the time (formulas from Meeus' *Astronomical Algorithms*, checked against NASA JPL Horizons); the city is looked up once for its coordinates (Open-Meteo). |
| **Doorbell** (mode 48) | For when someone is at the door: a small light in the middle pulses twice, ding and dong, and each pulse sends a soft ring out to the edges. Minimal, and readable from across the room. Made to be started by a home automation (`PATCH /api/plugin?id=48`, see [Plugin Control](#plugin-control)); after 10 s, 30 s or a minute, set in the app, the lamp goes back to the mode it was showing by itself. Ringing again while it rings starts it over. |
| **Text** (mode 41) | Scrolling text in three sizes, with letters, €, accents and umlauts in readable pixel fonts. |
| **Board** (mode 42) | A menu board: text that stands still in the largest size that fits, or scrolls up line by line like a reader when it is longer. |
| **Timer** (mode 43) | A countdown with presets from 10 s to 5 min, started from the app, digits centred on the lamp, rings rippling out when it is done. |
| **Camera** (mode 44) | Your phone's camera live on the lamp in 16×16 greyscale, with brightness, contrast, front/back and invert. Runs on the lamp's own HTTPS page, since phones only allow the camera on secure pages; the app walks you through trusting the lamp once. The camera page has the same design as the app: back button, a live preview of the 16×16 picture and the controls on one screen. |

<p>
  <img src="docs/mode-lavalamp.png" width="100%" alt="Lavalamp on the lamp, a frame every 8 seconds: wax rising from the bottom and sinking back" />
</p>
<p>
  <img src="docs/mode-clouds.png" width="100%" alt="Clouds: the Meteosat infrared image of the area, and the lamp's soft clouds drifting through it" />
</p>
<p>
  <img src="docs/mode-moon.png" width="100%" alt="Moon: a month of evenings at 21:00 seen from Rotterdam, from full through new moon and back" />
</p>
<p>
  <img src="docs/mode-doorbell.png" width="100%" alt="Doorbell: two rings pulsing out from the middle, ding and dong" />
</p>

The new modes are added at the end of the list, so every mode of the original keeps its number (saved start-up modes, routines and home automations keep working).

### Speed for every ambient mode

Every ambient mode has a **Speed** slider on its page, from 0.25× to 4× with 1× in the middle, kept per mode on the lamp. The lamp runs each mode on its own clock at that speed, so a mode moves the same way, only slower or faster.

### Other changes

- **Readable pixel fonts** (Spleen, X11, m5x7) for text on the lamp.
- **An HTTPS server** for the camera page, with its own certificate authority that a phone installs once.
- **Stability:** fixes for a task watchdog reset, the camera server's memory use, and brownouts when many LEDs are bright at once.
- **Firmware updates over WiFi** reworked: the original's update web page (ElegantOTA) is replaced by a password-protected upload from PlatformIO, checked before the lamp switches to it (see [OTA Updates](#ota-updates)).
- Set up for an **ESP32-S3 DevKitC-1** by default.

## All modes

48 modes on an ESP32, in the groups of the app's mode picker. Modes marked *new* are added by this fork; the rest come from the original.

- **Make your own:** Draw, Animation (with an animation creator in the app), Text *new*, Board *new*, Camera *new*
- **Time & weather:** Big Clock, Clock, Pong Clock, Ticking Clock, Weather, Moon *new*, Timer *new*
- **Ambient** (each with a speed slider; Game of Life has its own generation time): Game of Life, Stars, Lines, Circle, Rain, Matrix Rain, Firework, Blobs, Lavalamp *new*, Clouds *new*, Spiral, Wave, Checkerboard, Radar, Bubbles, Comet, Fireflies, Meteor Shower, Scanlines, Sparkle Field, Wave Bars, Spotlight, Face, Falling Sand, Bouncing Ball, Auto Walker
- **Games** (playing themselves): Breakout, Snake, Tetris, Flappy Bird, Space Invaders, BigPong, Tron
- **Connect:** Doorbell *new* (for a home automation), DDP (port 4048), Art-Net (port 6454)

From the original, the firmware also keeps: drawings that persist, image rotation, switching modes with the lamp's button, playing modes in turn, dimming at set times and firmware updates over WiFi.

## Quick Start

Flash the firmware (see [Software Setup](#software-setup)), let the lamp join your WiFi, then open its address in a browser, for example `http://ikea-led.local`. On an iPhone, use Safari's Share › Add to Home Screen to use it like an app.

Find the device IP address via:

- Serial monitor output
- Router admin panel

---

## Hardware Setup

This software is designed for ESP32 Dev Boards but can work with other Arduino boards (WiFi, OTA, and web server features will need to be removed for non-ESP boards).

**Supported Boards:**

- ESP32 Dev Board (recommended)
- TTGO LoRa32 V2.1 (T3_V1.6.1)
- ESP8266, e.g. NodeMCUv2 or Wemos D1 mini (with limitations: per-pixel brightness only works when storage and global brightness are disabled)

<img src="https://user-images.githubusercontent.com/15351728/200148521-86d0f9e6-2c41-4707-b2d9-8aa24a0e440e.jpg" width="60%" />

### Opening the Lamp

IKEA uses rivets instead of regular screws. To open:

1. Insert a screwdriver between the rivets and back panel
2. Carefully pry open with a second object
3. Alternative: Drill out the rivets (cleaner but permanent)

### Understanding the Panels

<img src="https://user-images.githubusercontent.com/15351728/200183585-39c1668d-665b-4c12-bcbb-387aec1d3874.JPG" width="60%" />

Inside you'll find 4 identical plates with 64 LEDs each (in 4 fields). Focus on the lowest plate:

- 6 connectors at the bottom edge (connection points for your board)
- Original microcontroller at the top (must be removed)

<img src="https://user-images.githubusercontent.com/86414213/205998862-e9962695-1328-49ea-b546-be592cbad3c2.jpg" width="90%" />

### Pin Configuration

Connect the pins as shown below. Remember to configure them in `include/constants.h` according to your board.

|       LCD        | ESP32  | ESP32-C3 | TTGO LoRa32 | NodeMCUv2 | Wemos D1 mini | Lolin D32 (Pro) | Xiao ESP32S3 |
| :--------------: | :----: | :------: | :---------: | :-------: | :-----------: | :-------------: | :----------: |
|       GND        |  GND   |   GND    |     GND     |    GND    |      GND      |       GND       |     GND      |
|       VCC        |   5V   |    5V    |     5V      |    VIN    |       5V      |       USB       |     VUSB     |
| EN (PIN_ENABLE)  | GPIO26 |  GPIO3   |    IO22     | GPIO16 D0 |   GPIO16 D0   |     GPIO26      |  D4 (GPIO5)  |
|  IN (PIN_DATA)   | GPIO27 |  GPIO4   |    IO23     | GPIO13 D7 |   GPIO13 D7   |     GPIO27      |  D10 (MOSI)  |
| CLK (PIN_CLOCK)  | GPIO14 |  GPIO5   |    IO02     | GPIO14 D5 |   GPIO14 D5   |     GPIO14      |   D8 (SCK)   |
| CLA (PIN_LATCH)  | GPIO12 |  GPIO6   |    IO15     | GPIO0 D3  |    GPIO0 D3   |     GPIO12      |  D5 (GPIO6)  |
|  BUTTON one end  | GPIO16 |  GPIO7   |    IO21     | GPIO2 D4  |    GPIO2 D4   |     GPIO25      |  D3 (GPIO4)  |
| BUTTON other end |  GND   |   GND    |     GND     |    GND    |      GND      |       GND       |     GND      |

<img src="https://user-images.githubusercontent.com/86414213/205999001-6213fc4f-be2f-4305-a17a-44fdc9349069.jpg" width="60%" />

### Alternate Button Wiring

You can use the original button wiring without adding external connections. See [this issue](https://github.com/ph1p/ikea-led-obegraensad/issues/79) by [RBEGamer](https://github.com/RBEGamer) for details.

---

## Software Setup

### ESP32 Setup with VS Code and PlatformIO

1. **Prerequisites**

   - Install [Visual Studio Code](https://code.visualstudio.com/)
   - Install the PlatformIO IDE extension from VS Code Extensions Marketplace

2. **Clone the Project**

   ```bash
   git clone git@github.com:CyborgJungle/ikea-led-obegraensad.git
   cd ikea-led-obegraensad
   code .
   ```

   PlatformIO will automatically load dependencies.

3. **Connect ESP32**

   - Connect your ESP32 via USB
   - Verify the COM port in the PlatformIO Devices tab

4. **Configure the Project**

   - Run `PlatformIO: Clean` (Recycle bin icon in bottom toolbar)
   - Edit `include/secrets.h` with your WiFi credentials (ESP8266 only; ESP32 can use WiFi Manager)
   - Configure variables in `include/constants.h`

5. **Build the Project**

   - Click the `PlatformIO Build` icon (bottom toolbar)
   - If libraries are missing, install them via the PlatformIO Libraries tab
   - Repeat `Clean` and `Build` until successful

6. **Upload to ESP32**
   - Click `PlatformIO Upload` (bottom toolbar)

### WiFi Configuration

**ESP32 (WiFi Manager - Recommended):**

This project uses [tzapu's WiFiManager](https://github.com/tzapu/WiFiManager). After booting:

1. Device attempts to connect to known access points
2. If none available, creates network named `IKEA`
3. Connect to this network on any device
4. Captive portal guides you through WiFi configuration
5. Device reboots and connects to your network

\*_Network name can be changed via `WIFI_MANAGER_SSID` in `include/constants.h`._

#### Resetting WiFi

To switch to another network, clear the stored WiFi credentials:

1. Unplug the device
2. Press and hold the button while plugging it back in
3. Keep holding for 5 seconds, then release
4. The device starts the `IKEA` setup network, continue with step 3 above

Releasing the button earlier cancels the reset. Only the WiFi credentials are cleared, all other settings (plugins, schedule, weather location, ...) are kept. The hold time can be changed via `WIFI_RESET_HOLD_MS` in `include/constants.h`.

#### DNS Servers

By default the device replaces the DNS servers handed out by your router with `8.8.8.8` and `8.8.4.4` (ESP32 only), the IP address itself still comes from DHCP. Change or comment out `DNS_OVERRIDE_1` / `DNS_OVERRIDE_2` in `include/constants.h` to use other servers or the ones from your router.

**ESP8266 (Manual Configuration):**

For ESP8266, WiFi Manager is not available. Set `WIFI_SSID` and `WIFI_PASSWORD` in `include/secrets.h`.

---

## OTA Updates

Over-The-Air (OTA) updates upload new firmware over WiFi, without a USB connection. The lamp accepts firmware at `POST /api/firmware` (password protected, no web page); `upload.py` sends it from PlatformIO. The very first firmware still has to be flashed over USB.

### Configuration

1. **Set OTA credentials** in `include/secrets.h`:

   ```cpp
   #define OTA_USERNAME "admin"
   #define OTA_PASSWORD "your-password"
   ```

2. **Use an OTA environment** in `platformio.ini`, for example the included `esp32s3-ota`:
   ```ini
   [env:esp32s3-ota]
   extends = env:esp32s3
   extra_scripts = upload.py
   upload_protocol = custom
   custom_upload_url = http://ikea-led.local  # or the device IP
   custom_username = admin
   custom_password = your-password
   ```

### Uploading

```bash
pio run -e esp32s3-ota -t upload
```

Or use the PlatformIO Upload button in VS Code with that environment. `upload.py` installs `requests_toolbelt` and `tqdm` if they are missing.

The upload is checked before the lamp switches to it: a wrong checksum, a file that is not firmware or a wrong password is refused and the lamp keeps running its current firmware.

### Visual Feedback

- **"U"** on the matrix: update in progress
- **"R"**: update finished, the lamp restarts into the new firmware

**Troubleshooting:**

- Ensure the device is on the same network
- Check `custom_upload_url` points at the device (`ikea-led.local` or its IP)
- Check the credentials match in `secrets.h` and `platformio.ini`

---

## HTTP API Reference

Base URL: `http://your-server/api`

### Device Information

**Get device info, current state, and available plugins**

```http
GET /api/info
```

**Example:**

```bash
curl http://your-server/api/info
```

**Response:**

```json
{
  "rows": 16,
  "cols": 16,
  "status": "active",
  "plugin": 3,
  "rotation": 90,
  "baseBrightness": 255,
  "brightness": 64,
  "brightnessSchedule": {
    "enabled": true,
    "startTime": "22:00",
    "endTime": "07:00",
    "brightness": 64,
    "active": true
  },
  "scheduleActive": true,
  "schedule": [
    { "pluginId": 2, "duration": 60 },
    { "pluginId": 4, "duration": 120 }
  ],
  "plugins": [
    { "id": 1, "name": "Plugin One" },
    { "id": 2, "name": "Plugin Two" }
  ]
}
```

---

### Plugin Control

**Set active plugin by ID**

```http
PATCH /api/plugin?id={plugin_id}
```

**Example:**

```bash
curl -X PATCH "http://your-server/api/plugin?id=7"
```

**Response:**

```json
{
  "status": "success",
  "message": "Plugin set successfully"
}
```

**Error Response:**

```json
{
  "error": true,
  "errormessage": "Could not set plugin to id 7"
}
```

---

### Display Control

#### Set Brightness

Sets the persistent base brightness. When Scheduled Brightness is currently active, the display remains at its
scheduled level until the interval ends or the schedule is disabled.

```http
PATCH /api/brightness?value={0-255}
```

**Example:**

```bash
curl -X PATCH "http://your-server/api/brightness?value=100"
```

**Response:**

```json
{
  "status": "success",
  "message": "Brightness set successfully"
}
```

#### Scheduled Brightness

Scheduled Brightness applies a lower (or higher) global brightness during one repeating local-time interval each
day. It is configured in the Web GUI and runs on the device, so it continues while the browser is closed. The
device timezone and NTP configuration determine local time. If time is not synchronized yet, the base brightness is
used until it is.

Intervals are start-inclusive and end-exclusive and may cross midnight, for example `22:00` through `07:00`.

```http
PUT /api/brightness-schedule
Content-Type: application/json
```

```json
{
  "enabled": true,
  "startTime": "22:00",
  "endTime": "07:00",
  "brightness": 64
}
```

`startTime` and `endTime` must be zero-padded local `HH:MM` values and must differ. `brightness` is an integer
between `0` and `255`. A successful response includes the base brightness, current display brightness, and the
complete `brightnessSchedule` object shown by `GET /api/info`.

#### Get Display Data

Retrieve current display data as a byte-array. Each byte represents pixel brightness (0-255). Global brightness is applied after these values.

```http
GET /api/data
```

**Example:**

```bash
curl http://your-server/api/data
```

**Response:**

```json
[255, 255, 255, 0, 128, 255, 255, 0, ...]
```

### Settings

*Added in this fork.* The settings of the modes and the device, kept on the lamp. The app uses these for Text, Board, Timer, the speed sliders, the routine's hours and the time and weather settings.

```http
GET /api/config
POST /api/config
Content-Type: application/json
POST /api/config/reset
```

`POST` changes only the keys it is sent:

| Key | Value |
| :-- | :-- |
| `weatherLocation`, `ntpServer`, `tzInfo` | City for Weather, time server, POSIX time zone |
| `scrollText`, `scrollSpeed`, `scrollSize` | Text: up to 200 characters, ms per pixel (20-250), size `0`-`2` |
| `boardText`, `boardSpeed` | Board: up to 500 characters, reader speed |
| `countdownSeconds`, `countdownStart`, `countdownReset` | Timer: 1-5999 seconds, `true` starts or resets it |
| `modeSpeed` | Speed per mode id in percent (25-400), e.g. `{"45": 150}` runs Lavalamp at 1.5×; `GET` lists only the modes not at 100 |
| `autoStartSchedule`, `scheduleHoursEnabled`, `scheduleFrom`, `scheduleTo` | Routine: start with the lamp, and only between `HH:MM` and `HH:MM` |

**Example:** run Clouds (mode 46) at half speed

```bash
curl -X POST http://your-server/api/config -H "Content-Type: application/json" -d '{"modeSpeed": {"46": 50}}'
```

---

### Message Display

#### Display a Message

Display scrolling text and/or graphs on the LED matrix.

```http
GET /api/message
```

**Parameters:**

- `text` (optional): Text message to display
- `graph` (optional): Comma-separated integers (0-15) representing a graph
- `miny` (optional): Graph lower bound (default: 0)
- `maxy` (optional): Graph upper bound (default: 15)
- `repeat` (optional): Repetition count (default: 1, use `-1` for infinite)
- `id` (optional): Unique identifier for the message
- `delay` (optional): Scroll delay in ms (default: 50)

**Example:**

```bash
curl "http://your-server/api/message?text=Hello&graph=8,5,2,1,0,0,1,4,7,10,13,14,15,15,14,11&repeat=3&id=1&delay=60"
```

**Response:**

```json
{
  "status": "success",
  "message": "Message received"
}
```

#### Remove a Message

```http
GET /api/removemessage?id={message_id}
```

**Example:**

```bash
curl "http://your-server/api/removemessage?id=1"
```

---

### Plugin Scheduler

Automatically switch between plugins on a schedule.

#### Set Schedule

```http
POST /api/schedule
```

**Example:**

```bash
curl -X POST http://your-server/api/schedule -d 'schedule=[{"pluginId":10,"duration":2},{"pluginId":8,"duration":5}]'
```

#### Start Schedule

```http
GET /api/schedule/start
```

#### Stop Schedule

```http
GET /api/schedule/stop
```

#### Clear Schedule

```http
GET /api/schedule/clear
```

---

### Storage Management

#### Clear Storage

```http
GET /api/clearstorage
```

**Example:**

```bash
curl http://your-server/api/clearstorage
```

---

## DDP (Display Data Protocol)

DDP enables real-time LED matrix control via UDP packets. External applications can send pixel data directly over the network.

### Python project setup with Poetry

Please [install Poetry](https://python-poetry.org/docs/#installation) for an easy way to setup the Python environment.

To install all required dependencies and create a virtual environment run:

```bash
poetry install
```

VS Code should detect the venv automatically and prompt you to activate it. Once that's done you can use the `python` command as usual. Alternatively use the `poetry run` command to make sure the python from the virtual environment is executed, e.g.:

```bash
poetry run python ddp.py clear
```

### Quick Start

1. **Enable DDP Plugin**

   ```bash
   curl -X PATCH "http://your-server/api/plugin?id=39"   # DDP is #39 on an ESP32 in this fork
   ```

2. **Send Pixels**

   ```bash
   python3 ddp.py --ip 192.168.178.50 --fill 128
   ```

### Using ddp.py

The included Python script (`ddp.py`) simplifies DDP packet creation. It offers a rudimentary command line interface to control display content.

**Clear all pixels:**

```bash
python3 ddp.py clear --ip 192.168.178.50
```

**Fill display with brightness value:**

```bash
python3 ddp.py fill 128 --ip 192.168.178.50
```

**Set individual pixels (X, Y, brightness):**

```bash
python3 ddp.py pixels --ip 192.168.178.50 -p 0 0 255 -p 15 15 128
```

**Subcommands:**

- `clear`: Clear all pixels
- `fill BRIGHTNESS`: Fill with brightness (0-255)
- `pixels -p X Y BRIGHTNESS`: Set pixel (-p can be used multiple times)

**Options (for all subcommands):**

- `--ip`: Display IP address (default: 192.168.178.50)
- `--port`: UDP port (default: 4048)
- `-v, --verbose`: Write more information to output
- `-d, --debug`: Write even more information to output

**Legacy options (still available for compatibility):**

- `--clear`: Clear all pixels
- `--fill BRIGHTNESS`: Fill with brightness (0-255)
- `--pixel X Y BRIGHTNESS`: Set pixel (can be used multiple times)

**Coordinates:**

- Matrix: 16×16 pixels
- X: 0-15 (left to right)
- Y: 0-15 (top to bottom)
- Brightness: 0-255

### Protocol Specification

**Packet Structure:**

```text
[Header: 10 bytes][RGB Data: 768 bytes for 16×16]
```

**Header (10 bytes):**

- Byte 0: `0x41` (Version 1)
- Byte 1: `0x00` (Flags)
- Bytes 2-9: `0x00` (Reserved)

**RGB Data:**

- 3 bytes per pixel (R, G, B)
- Total: 16 × 16 × 3 = 768 bytes
- Order: Row-major (left to right, top to bottom)
- Brightness calculated as: `(R + G + B) / 3`

**Single Pixel Mode:**
Send only 3 RGB bytes (total: 13 bytes) to apply the same color to all pixels.

**Example (Python):**

```python
import socket

# Create DDP packet
header = bytearray([0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00])
pixels = bytearray([128, 128, 128] * 256)  # Fill with mid-brightness
packet = header + pixels

# Send packet
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.sendto(packet, ("192.168.178.50", 4048))
sock.close()
```

---

## Home Assistant Integration

### HACS Integration (Recommended)

Use [this Home Assistant Integration](https://github.com/HennieLP/ikea-led-obegraensad-Home-Assistant-Integration) for easy setup with seamless integration and instant updates via websockets.

### HTTP API Integration

Example automation to adjust brightness based on sun position:

**configuration.yaml:**

```yaml
rest_command:
  obegraensad_brightness_high:
    url: 'http://your-server/api/brightness/'
    method: PATCH
    content_type: 'application/x-www-form-urlencoded'
    payload: 'value=100'
  obegraensad_brightness_low:
    url: 'http://your-server/api/brightness/'
    method: PATCH
    content_type: 'application/x-www-form-urlencoded'
    payload: 'value=1'
```

**Automation (Settings → Automations → Edit in YAML):**

```yaml
alias: Obegraensad low brightness
description: ''
triggers:
  - trigger: sun
    event: sunset
    offset: 0
conditions: []
actions:
  - action: rest_command.obegraensad_brightness_low
    data: {}
mode: single
```

Create a second automation or condition to call `rest_command.obegraensad_brightness_high` at sunrise.

---

## Development

### Arduino/C++ Development

**Structure:**

- `src/` - Arduino code
- `platformio.ini` - Build configuration
  - See [OTA Updates](#ota-updates) section for wireless firmware upload configuration

### Frontend Development

**Structure:**

- `frontend/` - Web UI code built with solidjs
- `frontend/src/` - Source files
- `frontend/dist/` - Built files (generated)

**Prerequisites:**

This project uses [pnpm](https://pnpm.io/) as the package manager. pnpm is an alternative to npm.

**Install pnpm:**

```bash
# Using npm
npm install -g pnpm

# Using Homebrew (macOS)
brew install pnpm

# Using Corepack (Node.js 16.13+)
corepack enable
corepack prepare pnpm@latest --activate
```

**Setup:**

```bash
cd frontend
pnpm install
```

**Configuration:**

Create a `.env` file in the `frontend/` directory and set your device IP:

```bash
VITE_DEVICE_IP=192.168.178.50
```

This allows the development server to proxy API requests to your device during development.

**Commands:**

- `pnpm dev` - Start development server with hot reload (usually at `http://localhost:5173`)
- `pnpm build` - Build optimized production bundle and generate `webgui.cpp` for ESP32
- `pnpm preview` - Preview production build locally
- `pnpm lint` - Run linter to check code quality
- `pnpm format` - Format code with Prettier

**Development Workflow:**

1. Start the development server: `pnpm dev`
2. Make changes to files in `frontend/src/`
3. Changes will hot-reload in your browser
4. Test your changes against a running device
5. When ready, run `pnpm build` to generate the embedded web UI
6. The build process creates `src/webgui.cpp` which is compiled into the firmware

**Docker Build:**

If you prefer using Docker instead of installing Node.js and pnpm locally:

```bash
docker compose run node
```

### Code Quality

**Pre-commit Hooks:**

```bash
# Install pre-commit
pip install pre-commit

# Activate hooks
pre-commit install
```

---

### Plugin Development

#### **1. Create Plugin Files**

**plugins/MyPlugin.h:**

```cpp
#pragma once

#include "PluginManager.h"

class MyPlugin : public Plugin {
public:
    MyPlugin();
    ~MyPlugin() override;

    void setup() override;
    void loop() override;
    const char* getName() const override;

    void teardown() override; // optional
    void websocketHook(JsonDocument &request) override; // optional
};
```

**plugins/MyPlugin.cpp:**

```cpp
#include "plugins/MyPlugin.h"

MyPlugin::MyPlugin() {
    // Constructor logic, if needed
}

void MyPlugin::setup() {
    // Setup logic for your plugin
}

void MyPlugin::loop() {
    // Loop logic for your plugin
}

const char* MyPlugin::getName() const {
    return "MyPlugin"; // name in GUI
}

void MyPlugin::teardown() {
    // code if plugin gets deactivated
}

void MyPlugin::websocketHook(JsonDocument &request) {
    // handle websocket requests
}
```

#### **2. Register Plugin in main.cpp**

```cpp
#include "plugins/MyPlugin.h"

pluginManager.addPlugin(new MyPlugin());
```

---

## Troubleshooting

### Flickering Panel

- Verify all soldering points, especially VCC
- Ensure adequate power supply to the board
- Check for loose connections
- Try to connect the power supply directly to the microcontroller board

### Microcontroller is stuck in boot loop / flickering panel / black panel

- Break the 5V connection between the matrix display and the microcontroller board (cut cable between controller and VCC and insulate ends with tape)
- Use separate USB power cables for the microcontroller and the matrix display (e.g. by using a power supply with 2x5V output of 10W each)
- Reason: When voltage drops too low on the microcontroller board output pins might not reach 3.3V, since the matrix display is actually expecting a 0V-5V signal the resulting output voltage of the microcontroller might be lower than the threshold of the matrix display resulting in flickering / completely black matrix displays. Additionally must power supplies only deliver 10W per port which is not always sufficient to power microcontroller and matrix displays (especially at brightness 100% and more than half the pixels being lit)
- Has the additional advantage that you can upload firmware without dissassembly of the backpanel if you cannot use OTA updates
