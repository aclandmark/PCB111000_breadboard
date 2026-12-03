# PCB111000_breadboard

PCB111000 can be construced on plug in breadboard. 
A single IC is used to drive the display and also host user programs.
Code complexity is therefore greater but construction simpler.

User code is loaded using a copy of the PCB111000 bootloader.

Two versions of PCB111000_breadboard are presented.  

PCB111000_breadboard uses an Arduino Nano to provide the Atmega 328/PB and also the PC connection

PCB111000_breadboard_V2 uses an Atmega 168 and CP2102 USB bridge to achieve connection to a PC.

The Atmega328PB is an enhanced version of the Atmega328.  It appears that these enhancements
were achieved at the cost of certain compromises to the bootloader hardware.

Three versions of the PCB111000 bootloader haver therefore evolved.
A version for the Atmega 168, part of which has to sit at the bottom of the application section of the flash

A version for the Atmega 328 / P that fits entirely in the bootloader partition of the flask

A version for the Atmega 328PB that may also be OK with the Atmega328 / P  

The reason for developing PCB111000_breadboard_V2 is that it can be clocked from its internal 8MHz RC oscillator.
This leaves the crystral port free for a watch crystal

