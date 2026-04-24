# Laser Text Transfer System

## Overview
The Laser Text Transfer System is a combined hardware and software project that enables the transmission of unlimited text streams over a laser beam. The system uses an Arduino-controlled laser module as the transmitter and an Arduino-connected solar panel as the receiver. It operates at a speed of 100 bits per second (10ms bit duration) and avoids the standard 64-character USB buffer limit by streaming characters individually with synchronized Python scripts.

## Features
* **Ultra-Fast Mode:** Transmits data at 100 bits per second.
* **Unlimited Text Streaming:** Python scripts manage the transmission buffer, allowing for massive blocks of text (like essays) to be sent without overflowing the Arduino's memory.
* **Start-Bit Synchronization:** The transmitter provides a fresh rising edge (start bit) before every character, allowing the receiver to perfectly synchronize its clock.
* **Precise Microsecond Timing:** Custom delay functions are used instead of standard Arduino delays to ensure accurate 10ms bit timings.
* **Automatic Synchronization:** A 3-second laser pulse automatically synchronizes the transmitter and receiver before data transmission begins.

## Hardware Requirements
### Transmitter
* 1x Arduino Board
* 1x Laser Module (connected to Digital Pin 13)

### Receiver
* 1x Arduino Board
* 1x Solar Panel (connected to Analog Pin A0)

## Software Requirements
* Arduino IDE (for flashing the microcontrollers)
* Python 3.x
* `pyserial` Python library

## Setup Instructions

### 1. Hardware Assembly
* **Transmitter:** Connect the control pin of your laser module to Digital Pin 13 on the transmitting Arduino.
* **Receiver:** Connect the positive output of the solar panel to Analog Pin A0 on the receiving Arduino.
* **Alignment:** Physically align the laser so that its beam points directly into the center of the solar panel. 

### 2. Flashing the Microcontrollers
* Open `transmitter.ino` in the Arduino IDE and upload it to the transmitter Arduino.
* Open `receiver.ino` in the Arduino IDE and upload it to the receiver Arduino.
* Set the baud rate on both Serial Monitors to 9600.

### 3. Configuring the Python Scripts
* Open `transmit.py` in a text editor and update the `PORT` variable to match the COM port of your Transmitter Arduino.
* Open `receive.py` in a text editor and update the `PORT` variable to match the COM port of your Receiver Arduino.

## Usage Guide

1. **Prepare the Receiver:**
   * Close the Arduino IDE Serial Monitor for the receiver port, as only one application can access the COM port at a time.
   * Run the receiver script from your terminal: `python receive.py`
   * The terminal will indicate that it is waiting for a 3-second sync pulse.

2. **Prepare the Transmitter:**
   * Ensure the Arduino IDE Serial Monitor is closed for the transmitter port.
   * Run the transmitter script from your terminal: `python transmit.py`

3. **Transmit Data:**
   * In the `transmit.py` terminal window, type or paste the text you wish to send.
   * Press `Enter` on an empty line to finalize your input.
   * The Python script will automatically send a sync command (`~`), triggering the Arduino to fire a 3-second laser pulse.
   * After the sync pulse and a 2-second gap, the text will stream character by character.
   * The text will appear in real-time in the `receive.py` terminal window.

## Troubleshooting

* **Serial Port Errors in Python:** Make sure the Arduino IDE Serial Monitor is completely closed before running the Python scripts.
* **Garbage Characters or No Data:** Ambient light can cause false reads. Adjust the `THRESHOLD` variable in `receiver.ino` (currently set to 512 out of 1023) to match your room's lighting conditions.
* **Desynchronization:** Ensure the laser remains perfectly steady and aimed at the solar panel for the duration of the transfer. The system relies heavily on the solar panel detecting the 3-second sync pulse to begin.
