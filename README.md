# 🌀 Smart Fan — Schedule-Aware Temperature-Controlled Fan

> A fan that holds the temperature *you* want, *when* you want it — set a target temperature for each hour of the day and it continuously adjusts an AC fan's speed to match, using closed-loop heat-index control. **Gold Medal at the SLAAS Invention Competition 2019, Sri Lankan representative at the APICTA Invention Competition 2021, and a Merit at the Young Computer Scientist Competition 2021.**

![Role](https://img.shields.io/badge/Role-Individual_Project_%7C_Electronics_%7C_Firmware_%7C_App-8A2BE2)

![Gold Medal](https://img.shields.io/badge/🥇_Gold_Medal-SLAAS_Invention_Competition_2019-gold) ![APICTA](https://img.shields.io/badge/APICTA_Invention_Competition_2021-Sri_Lanka_Representative-brightgreen) ![YCSC](https://img.shields.io/badge/Young_Computer_Scientist_2021-Merit-blue) ![School](https://img.shields.io/badge/Royal_College-Colombo-8A1538)

![Arduino](https://img.shields.io/badge/Arduino-blue?logo=arduino&logoColor=white) ![TRIAC AC control](https://img.shields.io/badge/TRIAC_Zero--Cross_AC_Control-blue) ![DHT11](https://img.shields.io/badge/DHT11_Heat_Index-blue) ![RTC](https://img.shields.io/badge/RTC_24h_Scheduling-blue) ![Nokia 5110](https://img.shields.io/badge/Nokia_5110_LCD-blue) ![EEPROM](https://img.shields.io/badge/EEPROM_Persistence-blue) ![Bluetooth](https://img.shields.io/badge/HC--05_Bluetooth-blue) ![Flutter](https://img.shields.io/badge/Flutter_App-blue?logo=flutter&logoColor=white) ![Altium](https://img.shields.io/badge/Altium_Designer-blue)

![Smart Fan — assembled controller with LCD, buttons and switched AC outlet](images/device.jpg)

---

## Overview

Ordinary fans have one knob and no memory. The Smart Fan lets you define a **24-hour temperature profile** — a desired temperature for each hour — and then **automatically regulates an AC fan's speed** to keep the room at that target, measuring the actual heat index with a sensor and closing the loop. You set the schedule from on-device buttons or from a phone (Bluetooth / Wi-Fi app). It won a **Gold Medal at the SLAAS Invention Competition (2019)**, was selected as a **Sri Lankan representative at the APICTA (Asia Pacific ICT Alliance) Invention Competition 2021**, and earned a **Merit at the Young Computer Scientist Competition 2021**.

## The problem

Human thermal comfort is **time-dependent** — for example, people often prefer the first half of the night cooler than the morning. A normal fan can't express that: you wake up to change it, or run it at full speed all night and waste energy. There was no consumer fan that could follow a temperature *schedule*. Goal: an **energy-saving, comfort-aware, low-cost** controller that maintains a target temperature over time, retrofittable to fans (and extendable to ACs/heaters).

## How it works

**Sense.** A **DHT11** reads temperature and humidity; the firmware computes the **heat index** (apparent temperature) rather than raw temperature, so control tracks real comfort.

**Decide.** A **real-time clock** (DS1302 in the prototype firmware; the PCB revision moved to a DS3231) gives the current hour; the firmware looks up that hour's target temperature from a **24-slot schedule stored in EEPROM** (so it survives power loss) and computes the error between apparent and desired temperature.

**Actuate — continuous AC speed control.** This is the core: a **zero-crossing detector** plus a **TRIAC** perform phase-angle control on the AC mains, so the fan runs at a *continuously variable* speed (not just on/off). The firmware maps the temperature error to a chop time, driving the fan faster when the room is hotter than target and easing off as it approaches — a closed control loop on every mains half-cycle.

**Interact.** A **Nokia 5110 LCD** shows time, measured temperature, the active setpoint and fan speed; five analog buttons (Temp −/+, Update, Hour −/+) let you edit the per-hour schedule on the device. An **HC-05 Bluetooth** link (and a later **ESP Wi-Fi** version with a companion app and web server) lets you set the schedule from a phone.

### Hardware

A single Altium board carries the mains power connectors, the 3.3 V supply, the zero-crossing detector (4N35 opto) and TRIAC gate driver (MOC3021 → BT136), the RTC, DHT11 and Nokia 5110 interfaces, and the Arduino:

| Schematic | PCB layout |
|---|---|
| ![Smart Fan schematic](images/schematic.png) | ![Smart Fan PCB](images/pcb.png) |

### Mobile app

A companion app sets the 24-hour temperature profile remotely — one slider per hour:

![Smart Fan app — per-hour temperature schedule](images/app_schedule.png)

## Design evolution

- **Concept (APICTA build):** Arduino Nano + relay + HC-05 + temperature sensor + heater option — total bill of materials **~US$9.20**.

  ![Concept wiring — Arduino, relay module, DHT sensor and HC-05 Bluetooth](images/wiring_concept.png)

- **Refined firmware:** moved from a relay to **TRIAC zero-crossing phase control** for smooth, continuous speed; added the RTC schedule, EEPROM persistence, heat-index computation and LCD UI.
- **Connected version:** ESP-based Wi-Fi + web server and a mobile app for remote scheduling.

## Results

- Working closed-loop fan controller that maintains a scheduled target temperature and visibly varies fan speed with room conditions.
- Low cost (~$9) with a genuinely novel feature (scheduled, temperature-tracking fan control) not available in market fans.

## 🏆 Recognition

- 🥇 **Gold Medal — Invention Competition 2019**, Sri Lanka Association for the Advancement of Science (SLAAS).
- 🌏 **Asia Pacific ICT Alliance (APICTA) Awards — Invention Competition 2021** — selected as a **Sri Lankan representative**.
- 🎖️ **Young Computer Scientist Competition 2021 — Merit.**

## What I learned

- **Phase-angle AC control.** Safely chopping mains with a zero-crossing detector + TRIAC to get continuous speed — and why interrupt timing matters on every half-cycle.
- **Control the right variable.** Using heat index instead of raw temperature made the regulation track actual comfort.
- **Persist state.** Storing the schedule in EEPROM so a power cut doesn't wipe the user's profile.
- **One idea, many UIs.** The same controller works from buttons, Bluetooth, or a web app.

> ⚠️ **Mains-voltage warning:** this project switches **230 V AC mains** with a TRIAC. The AC section is dangerous and must only be built, powered and handled with proper isolation, enclosure and care by someone competent to work with mains. Treat this repo as a design reference, not a build-it-blind guide.

## 📂 Repository contents

- [`firmware/`](firmware) — Arduino sketches: the main controller progression (`Version1` → `Version1.1` → [`Version1.2`](firmware/Version1.2/Version1.2.ino), the final build with TRIAC zero-crossing control, RTC scheduling, EEPROM persistence, heat-index and the Nokia 5110 UI), plus standalone [`tests/`](firmware/tests) for each subsystem (zero-crossing, RTC, DHT11, LCD, Bluetooth, Wi-Fi web server)
- [`hardware/`](hardware) — Altium Designer source for the controller board ([`altium/`](hardware/altium))
- [`app/`](app) — Flutter companion-app source for remote scheduling
- [`images/`](images) — device photo, schematic, PCB layout, concept wiring and app screenshot
