# RTC-Based Adaptive Street Light Automation Using LPC2148

<p align="center">
  <img src="Images/RTC-Based%20Adaptive%20Street%20Light%20Automation%20Poster.png" alt="Project Poster" width="800">
</p>

## Project Overview

The **RTC-Based Adaptive Street Light Automation System** is an embedded systems project developed using the LPC2148 ARM7 microcontroller.

The system combines Real-Time Clock (RTC) functionality and Light Dependent Resistor (LDR) sensing to automate streetlight operation according to predefined time intervals and surrounding light conditions.

Users can configure the time, date, and streetlight ON/OFF timings through a 4×4 keypad and LCD interface. An external interrupt is used to activate the settings menu.

## Key Features

- RTC-based time, date, and weekday management.
- User-configurable streetlight operating timings.
- Keypad-based settings and menu interface.
- LDR-based ambient light detection.
- ADC-based analog sensor reading.
- Automatic LED control based on time and light intensity.
- External interrupt-based menu activation.
- LCD-based real-time information display.
- Support for operating intervals crossing midnight.

## Hardware Components

| Component | Purpose |
|---|---|
| LPC2148 Development Board | Main controller |
| RTC | Maintains time and date |
| LDR Sensor | Detects ambient light |
| 10 kΩ Resistor | LDR sensing circuit |
| 4×4 Matrix Keypad | User input |
| 16×2 LCD | Displays information |
| LED | Streetlight representation |
| Connecting Wires | Hardware connections |
| Power Supply | Supplies the system |

## Software Requirements

- Keil µVision
- Embedded C
- LPC2148 Device Support

## System Architecture

<p align="center">
  <img src="Images/Block_Diagrams/LPC2148%20Smart%20Streetlight%20Architecture.png" alt="System Architecture" width="850">
</p>

## System Flowchart

<p align="center">
  <img src="Images/Flowcharts/LPC2148%20Smart%20Streetlight%20System%20Flowchart.png" alt="System Flowchart" width="850">
</p>

## Working Principle

1. The LPC2148 initializes the required peripherals.
2. The RTC maintains the current time, date, and weekday.
3. The LCD displays the current RTC information.
4. The user activates the settings menu through an external interrupt.
5. The keypad allows configuration of time, date, and streetlight ON/OFF timings.
6. The controller checks whether the current RTC time is within the configured operating interval.
7. If the current time is outside the interval, the LED remains OFF.
8. Within the configured interval, the ADC reads the LDR sensor value.
9. If the surroundings are dark, the LED turns ON. If sufficient ambient light is detected, the LED turns OFF.
10. The controller continuously repeats the process.

## Hardware Implementation

The following photographs show the actual hardware implementation.

### Complete Hardware Setup

<p align="center">
  <img src="Images/Hardware/Hardware_Setup.jpeg" alt="LPC2148 Hardware Setup" width="650">
</p>

### LCD Outputs

**RTC Time and Date Display**

<p align="center">
  <img src="Images/LCD_Outputs/RTC_Time_Date_Display.jpeg" alt="RTC Time and Date Display" width="550">
</p>

**LCD Menu Display**

<p align="center">
  <img src="Images/LCD_Outputs/LCD_Menu_Display.jpeg" alt="LCD Menu Display" width="550">
</p>

## Firmware Modules

| Module | Description |
|---|---|
| Main | Overall application control |
| RTC | Time, date, and weekday management |
| Keypad | User input and menu selection |
| LCD | Information display |
| ADC | Analog sensor value acquisition |
| LDR | Ambient light detection |
| External Interrupt | Menu activation |
| Delay | Software timing functions |

## Repository Structure

```text
project/
│
├── Documentation/
│   ├── Applications.txt
│   ├── Limitations_and_Future_Enhancements.txt
│   ├── Module_Description.txt
│   ├── System_Architecture.txt
│   ├── System_Flowchart.txt
│   ├── System_Overview.txt
│   ├── Testing_and_Verification.txt
│   └── Working_Principle.txt
│
├── Firmware/
│   ├── Source/
│   └── Headers/
│
├── Hardware/
│   └── Hardware_Components.txt
│
├── Images/
│   ├── Block_Diagrams/
│   ├── Flowcharts/
│   ├── Hardware/
│   └── LCD_Outputs/
│
└── README.md
```

## Applications

- Automatic street lighting
- Campus and college lighting
- Parking area illumination
- Residential outdoor lighting
- Industrial outdoor lighting

## Limitations and Future Enhancements

- Wireless monitoring and control.
- Energy consumption monitoring.
- Multiple streetlight management.
- IoT-based remote configuration.
- Advanced scheduling and monitoring.

## Conclusion

This project demonstrates an RTC-based and sensor-controlled streetlight automation system using the LPC2148 microcontroller. By combining scheduled operation with ambient light detection, the system provides automatic lighting control based on time and environmental conditions.

---

**Developed as an academic Embedded Systems project using the LPC2148 ARM7 microcontroller.**
