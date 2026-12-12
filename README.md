# ESP8266-Based IoT Home Automation

A four-channel home automation prototype built with a NodeMCU ESP8266, Blynk IoT and an active-LOW relay module. The Blynk mobile dashboard provides independent ON/OFF control of four relay outputs over Wi-Fi.

## Project overview

- **Controller:** NodeMCU ESP8266
- **IoT platform:** Blynk IoT
- **Connectivity:** Wi-Fi
- **Switching:** 4-channel active-LOW relay module
- **Control channels:** Four independent Blynk datastreams (V1–V4)

## System architecture

```text
Blynk mobile dashboard
          |
       Internet
          |
      Wi-Fi router
          |
     NodeMCU ESP8266
          |
   4-channel relay board
      |   |   |   |
     CH1 CH2 CH3 CH4
      |   |   |   |
   Electrical loads
```

## Pin mapping

| Relay channel | NodeMCU pin | ESP8266 GPIO | Blynk virtual pin |
|---|---:|---:|---:|
| Relay 1 | D1 | GPIO5 | V1 |
| Relay 2 | D2 | GPIO4 | V2 |
| Relay 3 | D3 | GPIO0 | V3 |
| Relay 4 | D4 | GPIO2 | V4 |

The mobile dashboard screenshot labels the controls **Light 1**, **Light 2**, **Fan**, and **Light 4**. The firmware controls relay channels; connect each channel to the intended load.

## How it works

1. The ESP8266 connects to the configured Wi-Fi network and Blynk Cloud.
2. Each Blynk button writes a state to its corresponding virtual pin (V1–V4).
3. The ESP8266 receives the value through a `BLYNK_WRITE()` handler.
4. Because the relay board is active LOW, a LOW output energizes the relay and a HIGH output releases it.
5. The four channels are controlled independently.

## Hardware and software

### Hardware
- NodeMCU ESP8266 development board
- 4-channel relay module compatible with the controller's logic levels
- Four suitable electrical loads
- Regulated power supply appropriate for the boards
- Insulated wiring, terminal enclosure and suitable overcurrent protection

### Software
- Arduino IDE
- ESP8266 board support package
- Blynk library for ESP8266
- Blynk IoT mobile application and configured template/datastreams

## Repository structure

```text
ESP8266-IoT-Home-Automation/
├── Code/
│   ├── Home_Automation.ino
│   └── Secrets.example.h
├── Circuit/
│   └── Circuit_Diagram.png
├── Images/
│   ├── Hardware_Prototype.jpg
│   └── Blynk_Dashboard.jpg
├── .gitignore
├── LICENSE
└── README.md
```

## Setup

1. Install the ESP8266 board package in Arduino IDE.
2. Install the **Blynk** library.
3. In the `Code` folder, copy `Secrets.example.h` and rename the copy to `Secrets.h`.
4. Add your own Blynk template ID, template name, newly generated auth token, Wi-Fi SSID and password to `Secrets.h`.
5. Open `Code/Home_Automation.ino` in Arduino IDE.
6. Select the correct NodeMCU ESP8266 board and port, then upload.
7. Configure four Blynk datastreams using virtual pins V1, V2, V3 and V4, and assign a switch/button widget to each.
8. Test the system first with low-voltage indicators or a safe isolated test setup before connecting any mains-powered load.

**Never commit `Secrets.h` or publish Blynk authentication tokens or Wi-Fi passwords.** The `.gitignore` file excludes the private credentials file.

## Important hardware notes

- This project uses an active-LOW relay convention: GPIO LOW = relay ON; GPIO HIGH = relay OFF.
- D3 (GPIO0) and D4 (GPIO2) are ESP8266 boot-configuration pins. Some relay boards may affect their boot levels. Check the actual board and wiring; if boot is unreliable, use suitable alternative GPIOs and update the firmware.
- Ensure the relay module's input voltage/logic requirements are compatible with the ESP8266.
- **Mains electricity can cause fatal electric shock or fire.** Use a properly rated, enclosed relay assembly, insulation, strain relief, fusing/overcurrent protection and safe clearances. Have mains wiring installed and checked by a qualified person. Never touch exposed terminals while energized.

## Project images

### Circuit reference
![Four-channel relay circuit reference](Circuit/Circuit_Diagram.png)

### Hardware prototype
![Home automation hardware prototype](Images/Hardware_Prototype.jpg)

### Blynk mobile dashboard
![Blynk home automation dashboard](Images/Blynk_Dashboard.jpg)

The supplied dashboard screenshot shows the four controls in the OFF state and the app status as Offline; it documents the interface layout, not a live connection.

## Future improvements

- Add feedback sensing to show the actual load/relay state in the app.
- Add a physical manual override.
- Add reconnection handling and safer startup-state management.
- Consider a secure, enclosed PCB/terminal design for a permanent installation.

## License

This project is released under the MIT License. See [LICENSE](LICENSE).
