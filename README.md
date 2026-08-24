# PIC18F4580 Cooking Safety Alarm System

<p align="center">
  <img src="assets/project-header.png" alt="PIC18F4580 Cooking Safety Alarm System" width="100%">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/PIC18F4580-Microcontroller-blue" alt="PIC18F4580">
  <img src="https://img.shields.io/badge/Embedded%20C-XC8-green" alt="Embedded C / XC8">
  <img src="https://img.shields.io/badge/MPLAB%20X-IDE-blueviolet" alt="MPLAB X">
  <img src="https://img.shields.io/badge/Proteus-8-orange" alt="Proteus 8">
  <img src="https://img.shields.io/badge/Course-EE366-lightgrey" alt="EE366">
</p>

Embedded safety-monitoring system built around the **PIC18F4580** microcontroller. The project continuously reads temperature and gas sensor inputs through the MCU ADC, displays live readings on a **16×2 LCD**, and drives **LED/buzzer** alarm outputs according to the implemented threshold logic.

> **Course:** EE366 — Microprocessors and Microcontrollers  
> **Institution:** King Abdulaziz University  
> **Department:** Electrical & Computer Engineering

## System Overview

```text
LM35 Temperature Sensor ──┐
                          ├──> PIC18F4580 ADC ──> Decision Logic ──> LED / Buzzer
Analog Gas Sensor ────────┘             │
                                        └──────────> 16×2 LCD
```

### Hardware Components

| Component | Role |
|---|---|
| PIC18F4580 | Main microcontroller |
| LM35 | Temperature sensing |
| Analog gas sensor | Gas-level sensing |
| 16×2 LCD (HD44780) | Real-time readings |
| LED | Visual alarm indicator |
| Buzzer | Audible alarm indicator |
| Potentiometer(s) | Sensor/LCD adjustment in the simulation |

### Pin Mapping

| Function | PIC18F4580 Connection |
|---|---|
| LM35 temperature | RA0 / AN0 |
| Gas sensor | RA1 / AN1 |
| LCD RS | RB0 |
| LCD EN | RB1 |
| LCD data D4–D7 | RB4–RB7 |
| LED | RD0 |
| Buzzer | RD1 |

## Firmware Concepts

- Embedded C with Microchip **XC8**
- PIC18F4580 ADC configuration and analog input acquisition
- LCD operation in 4-bit mode
- GPIO configuration using TRIS/LAT registers
- Continuous monitoring loop
- Threshold-based alarm control
- Real-time sensor display

The source code in this repository is the project code provided for the course. The behavior shown in the Proteus screenshots and the hardware photos is preserved exactly as supplied.

## Proteus Simulation

The original Proteus project is preserved under `proteus/`. The two reference states below are the exact screenshots supplied for the project; they are intentionally not edited.

### Normal Condition — Alarm OFF

![Proteus normal condition](assets/proteus-normal.png)

### Unsafe Condition — Alarm ON

![Proteus alarm condition](assets/proteus-alarm.png)

## System Logic

![Program flowchart](assets/flowchart.png)

The flowchart is preserved exactly as provided.

## Hardware Prototype

The following photographs are the original project setup images supplied with the project. No retouching or reconstruction has been applied.

### Hardware Setup

![Hardware setup](assets/hardware-setup-1.jpg)

### Additional Hardware View

![Additional hardware view](assets/hardware-setup-2.jpg)

## Project Structure

```text
pic18f4580-cooking-safety-alarm/
├── README.md
├── .gitignore
├── assets/
│   ├── project-header.png
│   ├── flowchart.png
│   ├── proteus-normal.png
│   ├── proteus-alarm.png
│   ├── hardware-setup-1.jpg
│   └── hardware-setup-2.jpg
├── firmware/
│   ├── proj1.X/
│   │   ├── mainc.c
│   │   ├── config.h
│   │   ├── Makefile
│   │   └── nbproject/
│   └── hex/
│       └── proj1.X.production.hex
├── proteus/
│   └── Project366.pdsprj
└── docs/
    └── Cooking Safety Alarm System Project.docx
```

## How to Use

### MPLAB X IDE

1. Open the `firmware/proj1.X/` project in **MPLAB X IDE**.
2. Build the project with the configured **XC8** compiler/toolchain.
3. Use the generated firmware image in `firmware/hex/` for simulation/programming as appropriate.

### Proteus 8

1. Open `proteus/Project366.pdsprj` in **Proteus 8 Professional**.
2. Use the supplied HEX image when the simulation requires the compiled firmware.
3. Use the original project screenshots above as the reference for the documented OFF/ON states.

## Documentation

The original course report is stored in `docs/` **without modification**. It contains the project description, objectives, firmware logic, Proteus simulation discussion, hardware-implementation section, conclusion, and references.

## Repository Scope

This repository is a cleaned presentation of the original course project while preserving the actual technical artifacts:

- Original XC8 C source
- Original MPLAB X project configuration needed to reopen the firmware project
- Original Proteus schematic/project
- Generated HEX firmware image
- Original report
- Original Proteus screenshots
- Original hardware photographs
- Project flowchart

Generated compiler output, machine-specific private IDE metadata, Proteus backup files, and temporary workspace files are intentionally excluded from version control.

## Important

This project is an **educational embedded-systems project**. The demonstrated alarm system should not be treated as a certified safety device or relied upon as the sole protection against fire, gas leakage, or other hazards.
