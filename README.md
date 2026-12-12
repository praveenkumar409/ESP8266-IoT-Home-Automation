# ESP8266-Based IoT Home Automation

A completed four-channel home automation prototype built using a NodeMCU ESP8266, Blynk IoT and an active-LOW relay module. Four appliances can be controlled independently from the Blynk mobile dashboard over Wi-Fi.

## Project overview

| Item | Details |
|---|---|
| Controller | NodeMCU ESP8266 |
| IoT platform | Blynk IoT |
| Communication | Wi-Fi |
| Switching | 4-channel active-LOW relay module |
| Number of outputs | 4 |
| Blynk datastreams | V1, V2, V3, V4 |

## System architecture

```text
Blynk mobile app -> Internet -> Wi-Fi router
                                  |
                            NodeMCU ESP8266
                                  |
                         4-channel relay module
                          |    |    |    |
                         CH1  CH2  CH3  CH4
                          |    |    |    |
                        Loads / appliances
```
## Architecture Diagram

![ESP8266 IoT Home Automation Architecture](Architecture.png)

This diagram illustrates the system architecture and the four-channel relay control flow.

## Pin connections

| Relay channel | NodeMCU pin | ESP8266 GPIO | Blynk virtual pin |
|---|---|---:|---|
| Relay 1 | D1 | GPIO5 | V1 |
| Relay 2 | D2 | GPIO4 | V2 |
| Relay 3 | D3 | GPIO0 | V3 |
| Relay 4 | D4 | GPIO2 | V4 |

The supplied Blynk dashboard image labels the controls **Light 1**, **Light 2**, **Fan**, and **Light 4**. Each widget operates its corresponding relay channel.

## Working principle

1. The ESP8266 connects to the configured Wi-Fi network and Blynk Cloud.
2. Each mobile-app button sends a state through its assigned virtual pin.
3. A `BLYNK_WRITE()` handler reads the received value.
4. The ESP8266 switches the corresponding relay output.
5. The relay board is active LOW: GPIO LOW turns the relay ON; GPIO HIGH turns it OFF.

## Hardware required

- NodeMCU ESP8266 development board
- 4-channel relay module compatible with ESP8266 logic levels
- Four suitable loads (for example, lamps/fan demonstration loads)
- Suitable regulated power supply
- Insulated wiring, enclosure and overcurrent protection

## Software required

- Arduino IDE
- ESP8266 board support package
- Blynk library for ESP8266
- Blynk IoT mobile application and configured template/datastreams

## Repository files

```text
ESP8266-IoT-Home-Automation/
├── Home_Automation.ino
├── Secrets.example.h
├── Circuit_Diagram.png
├── Blynk_Dashboard (1).jpg
├── README.md
├── LICENSE
└── .gitignore
```

## Setup instructions

1. Install ESP8266 board support in Arduino IDE.
2. Install the **Blynk** library.
3. Copy `Secrets.example.h` to a new file named `Secrets.h` in the same folder as `Home_Automation.ino`.
4. Enter your own Blynk template ID, template name, newly generated auth token, Wi-Fi name and Wi-Fi password in `Secrets.h`.
5. Open `Home_Automation.ino` in Arduino IDE.
6. Select the correct NodeMCU ESP8266 board and COM port, then upload.
7. Configure Blynk datastreams V1–V4 and assign one switch/button widget to each.
8. Test using low-voltage indicators or a safe isolated setup before connecting any mains-powered appliance.

**Never upload `Secrets.h` or publish Blynk authentication tokens and Wi-Fi passwords.** The `.gitignore` file excludes `Secrets.h`.

## Circuit diagram

![Four-channel relay circuit diagram](Circuit_Diagram.png)


## Blynk mobile dashboard

![Blynk home automation dashboard](Blynk_Dashboard%20%281%29.jpg)

The provided screenshot shows all four controls in the OFF state and the Blynk app marked Offline. It documents the dashboard layout, not a live connection.

## Important hardware and safety notes

- This firmware assumes an active-LOW relay board: GPIO LOW = relay ON; GPIO HIGH = relay OFF.
- D3 (GPIO0) and D4 (GPIO2) are ESP8266 boot-configuration pins. Check that the relay module does not pull these pins to invalid levels during reset/boot. If boot is unreliable, use suitable alternative GPIO pins and update the firmware after testing.
- Verify the relay module's input-voltage and logic requirements are compatible with the ESP8266.
- **Mains electricity can cause fatal electric shock or fire.** Use a properly rated, enclosed relay assembly, insulation, strain relief, overcurrent protection and safe clearances. Mains wiring should be installed and checked by a qualified person. Never touch exposed terminals while energized.

## Possible future improvements

- Add feedback sensing to report actual load state in the mobile app.
- Add physical manual override switches.
- Improve Wi-Fi reconnection and startup-state handling.
- Design a properly enclosed PCB/terminal arrangement for permanent installation.

## License

Released under the MIT License. See [LICENSE](LICENSE).
