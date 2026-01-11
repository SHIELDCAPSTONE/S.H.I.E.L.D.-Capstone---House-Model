S.H.I.E.L.D. Capstone – House Model
Overview

This repository contains the complete firmware for the S.H.I.E.L.D. (Smart Home Integrated Emergency Level-monitoring & Disconnection system) house-scale prototype. 
The system is implemented using an ESP32 microcontroller and is designed to monitor water level conditions, control electrical loads, and send SMS-based alerts with supplemental weather information.

The code in this repository supports the residential/house model prototype described in the accompanying scientific paper.

System Features:

Ultrasonic-based water level monitoring
Multi-level alert handling (Level 1, Level 2, Critical)
Automatic load control using LED/MOSFET output
Manual push button override for system reset
Audible alerts using a buzzer
SMS notifications via an external SMS gateway
Weather data retrieval using a public weather API

File Descriptions:

include/
This folder contains all header files used to define interfaces, pin mappings, and configuration parameters.
pins.h
Defines GPIO pin assignments for the ultrasonic sensor, buzzer, LED/MOSFET output, and manual push button.
config.h
Declares system configuration parameters, including network credentials, SMS gateway settings, weather API identifiers, recipient information, and timing variables.
button.h
Declares functions for initializing and reading the manual push button input.
ultrasonic.h
Declares functions for initializing the ultrasonic sensor and reading distance measurements.
alarm.h
Declares functions for controlling the buzzer, including short beep patterns and continuous alarms.
power.h
Declares functions for controlling system power output through LEDs/MOSFETs.
sms.h
Declares functions related to WiFi setup, SMS transmission, weather data retrieval, and alert message handling.

src/
This folder contains the implementation of all system modules and the main control logic.
main.cpp
Integrates all system modules. Handles system initialization, continuous monitoring, alert evaluation, manual override logic, load control, buzzer activation, and SMS processing.
button.cpp
Implements manual push button initialization and state detection.
ultrasonic.cpp
Implements ultrasonic sensor triggering and distance calculation.
alarm.cpp
Implements buzzer control logic for alert signaling.
power.cpp
Implements control of LED/MOSFET outputs for load switching.
sms.cpp
Implements WiFi connection, SMS gateway communication, weather API requests, and formatted SMS alert delivery.
Development Environment
Microcontroller: ESP32
Framework: Arduino
IDE: Visual Studio Code with PlatformIO / Arduino extension   
Communication: WiFi (HTTP-based SMS gateway and weather API)

Notes:

This repository is intended for academic and demonstration purposes.
Hardware wiring details and system operation procedures are documented in the accompanying scientific paper.
Industrial-scale implementation is outside the scope of this repository.

License

This project is provided for educational use. Licensing may be updated as required by the institution (San Diego Parochial Schol, Inc.)





















