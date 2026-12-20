# Contactless Respiration Monitor with Irregular Breathing Alert
## ENGR498_CourseProject

San Francisco State University
ENGR-498-1: ADVANCED DESIGN WITH MICROCONTROLLERS

Group "Elijah's II"
- Elijah Chua, ragdollphysix@gmail.com
- Joshua Howard
- Gavin Funk, gfunk@sfsu.edu

# Overview
This GitHub repository consists of the firmware required to run the system as follows: use a 24 GHz doppler radar to read chest displacement of a person, output that displacement to a waveform on a serial terminal that also displays average breathing rate, with an alarm that sounds when breathing has not been detected in 10 seconds. This project matters because current devices that can monitor breathing are cumbersome or otherwise intrusive. 

# Features
- Contactless breathing detection
- Breaths per minute
- Live breathing graph on serial terminal
- Apnea alarm with buzzer and LED that requires intervention (button press) to turn off

# Hardware
Hardware used is as follows: 
- NUCLEO-L476RG for use as the microcontroller
- K-LC5 radar to detect chest displacement
- buzzers, LED to alarm
- button to turn off alarm
- resistors to safely connect to peripherals and to enable use of button through pull-up/pull-down
Pin connections are as follows:
- PA0 - radar I output (through 1k resistor)
- PA1 - radar Q output (through 1k resistor)
- PA15 - buzzers (two in parallel, through 10Ω resistor)
- PC9 - LED (through 1k resistor)
- PA8 - button (1k pull-up to 3.3V)
- PA2 / PA3 - USART2 TX / RX to the PC serial terminal over the ST-LINK USB
- 3V3 - radar VCC and button pull-up
- GND - radar GND, buzzers, LED, and button
- Radar VCO pin unconnected

# System Architecture
Data flows through the system as follows:
- radar outputs I and Q signals from chest movement
- ADC reads I and Q on PA0 and PA1
- STM32 calculates chest displacement and breathing rate
- DMA sends terminal output to USART2, which goes to the PC over USB
- buzzers (PWM) and LED (GPIO) turn on when apnea is detected
- button (GPIO) turns off the alarm

# Software
The firmware runs on FreeRTOS with three tasks, which are as follows:
- Sensor task - reads the radar, calculates breathing rate, checks for apnea
- Terminal task - prints the breathing waveform and average breathing rate
- Alarm task - turns the alarm on during apnea, off when the button is pressed

The signal is processed as follows:
1. Average 20 I and Q readings
2. Remove DC offset
3. Convert I and Q into chest displacement (mm)
4. Remove slow drift
5. Count breaths when the signal swings past ±1 mm
6. Calculate breathing rate from time between breaths
7. Flag apnea after 10 seconds with no breath

# How to Build and Run
1. Open ENGR498Final in STM32CubeIDE
2. Build and flash to the NUCLEO-L476RG
3. Open a serial terminal at 115200 baud
4. Sit in front of the radar and stay still

# Limitations
- person has to stay fairly still
- radar has a limited range

# Resources
https://docs.google.com/document/d/1FqPgWp000bjYJKgCIJuSnylXU9pVWBd1XsgnG04JGKk/edit?usp=sharing

# Repository Layout
- ENGR498Final/Core/Src/main.c - FreeRTOS tasks and signal processing
- ENGR498Final/Core/Src/phase_tracker.c - converts I and Q into chest displacement
- ENGR498Final/ENGR498Final.ioc - CubeMX configuration
