# PIC18F4580 Cooking Safety Alarm System

<p align="center">
  <img src="assets/project-header.svg" alt="PIC18F4580 Cooking Safety Alarm System" width="100%">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/PIC18F4580-Microcontroller-0b7285" alt="PIC18F4580">
  <img src="https://img.shields.io/badge/Embedded%20C-XC8-198754" alt="Embedded C / XC8">
  <img src="https://img.shields.io/badge/MPLAB%20X-IDE-6f42c1" alt="MPLAB X">
  <img src="https://img.shields.io/badge/Proteus-8-f59f00" alt="Proteus 8">
  <img src="https://img.shields.io/badge/ADC-10--bit-0d6efd" alt="10-bit ADC">
  <img src="https://img.shields.io/badge/License-Educational-6c757d" alt="Educational">
</p>

> **EE366 — Microprocessors and Microcontrollers** · King Abdulaziz University · Electrical & Computer Engineering

A PIC18F4580-based embedded monitoring system for a cooking-safety scenario. The firmware acquires analog temperature and gas-sensor signals through the MCU ADC, presents live readings on a 16×2 LCD, and controls visual/audible alarm outputs according to the implemented control logic.

---

## What This Project Demonstrates

This is a practical **microcontroller + Embedded C** project rather than a software-only simulation. It brings together the complete embedded loop:

```text
Analog Sensors
     │
     ▼
PIC18F4580 ADC
     │
     ▼
Sensor Processing
     │
     ├──────────────► 16×2 LCD
     │
     ▼
Alarm Decision
     │
     ├──────────────► LED
     └──────────────► Buzzer
```

### Core Features

- PIC18F4580 microcontroller firmware
- XC8 Embedded C implementation
- Analog-to-digital conversion for sensor inputs
- LM35 temperature sensing
- Analog gas-sensor input
- 16×2 LCD in 4-bit interface mode
- LED visual alarm
- Buzzer audible alarm
- Proteus 8 simulation
- Physical breadboard prototype
- Reproducible firmware HEX output

## Hardware & Pin Mapping

| Device / Function | PIC18F4580 Pin | Purpose |
|---|---|---|
| LM35 temperature | `RA0 / AN0` | Analog temperature input |
| Gas sensor | `RA1 / AN1` | Analog gas input |
| LCD RS | `RB0` | LCD register select |
| LCD EN | `RB1` | LCD enable |
| LCD D4–D7 | `RB4–RB7` | 4-bit LCD data bus |
| Alarm LED | `RD0` | Visual indication |
| Buzzer | `RD1` | Audible indication |

## Firmware

The firmware is organized around the typical bare-metal PIC workflow:

1. Configure oscillator and MCU configuration bits.
2. Configure analog inputs and GPIO directions.
3. Initialize the LCD interface.
4. Read the temperature and gas channels through the ADC.
5. Convert/display the sensor readings.
6. Apply the implemented threshold logic.
7. Drive the LED and buzzer outputs.
8. Repeat continuously with the project delay interval.

### Technologies

`C` · `XC8` · `PIC18F4580` · `MPLAB X IDE` · `ADC` · `GPIO` · `LCD 16×2` · `Proteus 8`

## Proteus Verification

The project includes two reference simulation states. **These screenshots are the original project evidence and should be kept visually unchanged.**

### Normal State — Alarm OFF

The normal simulation state shows the system monitoring the sensors while the alarm outputs remain inactive.

![Proteus normal condition](assets/proteus-normal.png)

### Unsafe State — Alarm ON

The alarm-state simulation shows the threshold condition and the corresponding LED/buzzer response.

![Proteus alarm condition](assets/proteus-alarm.png)

## Control Flow

The original project flowchart is retained as supplied.

<p align="center">
  <img src="assets/flowchart.png" alt="PIC18F4580 system flowchart" width="620">
</p>

## Physical Prototype

The project was also implemented on a breadboard. **The following photos are the original project photos and are not retouched or reconstructed.**

<table>
<tr>
<td width="50%"><img src="assets/hardware-setup-1.jpg" alt="Physical prototype view 1"></td>
<td width="50%"><img src="assets/hardware-setup-2.jpg" alt="Physical prototype view 2"></td>
</tr>
</table>

## Project Structure

```text
pic18f4580-cooking-safety-alarm/
│
├── README.md
├── .gitignore
│
├── assets/
│   ├── project-header.svg
│   ├── proteus-normal.png
│   ├── proteus-alarm.png
│   ├── flowchart.png
│   ├── hardware-setup-1.jpg
│   └── hardware-setup-2.jpg
│
├── firmware/
│   ├── proj1.X/
│   │   ├── mainc.c
│   │   ├── config.h
│   │   ├── Makefile
│   │   └── nbproject/
│   └── hex/
│       └── proj1.X.production.hex
│
├── proteus/
│   └── Project366.pdsprj
│
└── docs/
    └── Cooking Safety Alarm System Project.docx
```

## Run the Project

### MPLAB X

1. Open `firmware/proj1.X/` in MPLAB X IDE.
2. Select the XC8 toolchain configured for the project.
3. Build the project.
4. The compiled HEX can be used for the Proteus simulation or compatible PIC programming workflow.

### Proteus

1. Open `proteus/Project366.pdsprj` with Proteus 8 Professional.
2. Load the supplied firmware HEX if Proteus requests the program file.
3. Run the simulation and adjust the sensor inputs to reproduce the documented operating states.

## Documentation

The original course report is kept as a project artifact. It documents the project motivation, objectives, hardware/software implementation, Proteus verification, and conclusions.

**The report itself is intentionally not rewritten as part of this GitHub presentation.**

## Repository Hygiene

The repository is intended to contain engineering artifacts that are useful to another developer or reviewer:

- source firmware
- MPLAB X project files required to reopen the project
- compiled HEX firmware
- Proteus project
- original simulation evidence
- original hardware photographs
- original course report
- project flowchart

Temporary compiler output, IDE-private state, backups, and generated workspace artifacts are excluded through `.gitignore`.

## Safety Note

This project is an **educational prototype and simulation**, not a certified safety device. It must not be used as the sole protection against fire, gas leakage, or other hazardous conditions.

---

<p align="center">
  <sub>Embedded Systems · Microcontrollers · Firmware · Electrical & Computer Engineering</sub>
</p>
