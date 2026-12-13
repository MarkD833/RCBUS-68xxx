# RCBus Motorola 68xxx Project(s)

This repository is my attempt at introducing some of the Motorola MC68000 (and family) devices into the RCBus ecosystem. 

The image below is of my first RCBus-80 MC68000 system, comprising an MC68000 CPU board (RC101), ROM/RAM board (RC102) and quad serial board (RC103) all plugged into one of Steve Cousin's [SC701](https://smallcomputercentral.com/rcbus/sc700-series/sc701-rcbus-backplane/) backplanes.

![](./images/Board_Set_1.JPG)

**CAUTION:** This is my hobby project and I have no formal training in hardware design. What works for me may be simply down to the logic device series that I happen to have in my stash. There could be some real gotchas here that have yet to reveal themselves.

# Table of contents
- [The RCBus](#the-rcbus)
- [Zilog Compatability](#zilog-compatability)
- [DTACK](#dtack)
- [The Boards](#the-boards)
- [Address Map](#address-map)
- [RCBus Compatability](#rcbus-compatability)
- [Software Development](#software-development)
- [Hardware Library](#hardware-library)
- [Component Sourcing](#component-sourcing)

# The RCBus
RCBus is an extended version of the [RC2014&trade;](https://rc2014.co.uk/) bus that was put together by members of the [retro-comp](https://groups.google.com/g/retro-comp) google group. The latest RCBus specification as of Oct 2025 is v1.0 and can be found [here](https://smallcomputercentral.com/rcbus/).

My boards are designed around the RCBus 80 pin format in order to support the additional address and data signals to support the MC68000 family of devices.

# Zilog Compatability
There is no intention to support any Zilog family of chips such as the PIO, SIO, CTC or KIO as their signals and timing are just too different. The PIO and SIO have equivalents in the MC68230 and MC68681 chips. The KIO has a sort-of equivalent in the MC68901, but note that the single UART in the MC68901 is quite limited in terms of baud rate. A CTC chip may not be needed as the MC68230 and MC68681 each have a built-in timer and the MC68901 has 4 simple timers.

# DTACK
A common design choice when putting together a 68000 based system is to ground the /DTACK (Data Transfer Acknowledge) pin on the processor. With this design choice, there will not be a BUS ERROR exception.

Whilst this simplifies the design, I personally prefer to try and implement a simple /DTACK.

For my memory boards, I generate a /DTACK signal directly from the chip select signal and for the RCBus IO and Memory spaces I have a simple delay before generating a /DTACK on the processor card itself. Boards that use devices that are 68000 compatible (MC68681 or MC68230 for example) generate their own /DTACK internally. 

# The Boards
The boards below are my current suite of MC68xxx processors and peripherals. I have re-organised and re-named the boards in order to more easily identify them.

The board dimensions should be the size of an RCBus "medium" module as detailed in the RCBus specification v1.0 - roughly 4in x 2.1in excluding the edge connector. A lot of the boards are 4-layer boards with +5V and GND on the inner 2 layers, mainly in order to squeeze in all the chips into the small board space.

There are more details of each board in their respective boards folder.

There are currently 2 series of board. The series 1 boards I've give the names RC1xx to and the series 2 boards I've given the names RC2xx to.

## Series 1 Boards
These boards are based around my intial experimentation with an MC68000 ecosystem. The processor boards all use autovectored interrupts and the various I/O boards don't support any form of interrupt acknowledge sequence. These boards were a bit of a designing frenzy with not too much thought after I got carried away with Kicad and JLCPCB!

There are no programable logic devices (PALs, GALs, CPLDs etc) in my series 1 designs. The only programmable devices are the 2 EEPROMs containing my own simple monitor program and optionally CP/M-68K v1.3 and EhBASIC.

**NOTE:** The series 1 boards have been superseeded by the series 2 boards as my knowledge expanded. Going forward, my software examples will now concentrate on the series 2 boards.

| ID | Type | Description |
| :---- | :---- | :---- |
| RC101 | CPU | MC68000 CPU Board |
| RC102 | Memory | 128K ROM & 1M RAM Memory Board |
| RC103 | Serial | Dual MC68681 DUART Serial Board |
| RC104 | Parallel | Dual MC68230 PI/T Board |
| RC105 | Serial & Parallel | Dual MC68901 MFP Board |
| RC106 | CPU | MC68302 CPU Board |
| RC107 | Memory | 1M ROM & 1M RAM Memory Board |
| RC108 | SPI | Hybrid SPI Master Board |
| RC109 | Serial & Parallel | MC68681 DUART & MC68901 MFP Board |
| RC110 | CPU | MC68020 CPU Board |
| RC111 | Serial & Maths | MC68681 DUART & MC68881 Maths |

## Series 2 Boards
These boards are based on my expereince with the earlier series 1 boards and are an attempt to introduce vectored interrupts to the boards that use chips such as the MC68681 DUART or the MC68230 PIO. The introduction of vectored interrupts requires additional interrupt acknowledge signals on the RCBus-80 backplane. In order to not run out of pins, I have chosen to use IRQ2, IRQ3, IRQ5 and IRQ6 as vectored interrupts, leaving IRQ1, IRQ4 and IRQ7 as autovectored interrupts. 

Supporting vectored interrupts requires additional logic on the processor board which in turn requires additional board space which is in very short supply. My 680x0 boards currently under test all appear to successfully handle vectored interrupts without the need for SMD package variants of the DIL chips.

However, the 68020 and 68EC030 boards do require the use of a CPLD device in order to handle the additional logic for bus sizing with the added bonus of being able to remove some of the discrete logic ICs.

| ID | Type | Description |
| :---- | :---- | :---- |
| RC200 | 8-Slot RCBus Backplane | integrated CompactFlash, buttons & LED interfaces |
| RC201 | 68000 PLCC processor board | Supports vectored interrupts |
| RC202 | SCC68692 DUART board | Bit banged SPI & I2C ports |
| RC203 | Dual MC68230 parallel interface / timer board | |
| RC204 | ~~1M ROM & 3M RAM board~~ | Abandoned - use RC209 instead |
| RC205 | 68020 PGA processor board | Supports vectored interrupts |
| RC206 | ~~68008 PLCC processor board~~ | Abandoned |
| RC207 | ~~1M ROM & 1M RAM board - manual BOOT ROM switching~~ | Abandoned - use RC208 instead |
| RC208 | 1M ROM & 1M RAM board | automatic BOOT ROM switching |
| RC209 | 1M ROM & 3M RAM board | some SMD devices & automatic BOOT ROM switching |
| RC212 | CPLD SPI board | Hardware SPI board |
| RC214 | 8-Slot RCBus Backplane | integrated 16-bit CompactFlash, buttons & LED interfaces |
| RC215 | 68EC030 PGA processor board | Supports vectored interrupts |
| RC216 | SCC68692 DUART + MC68882 Maths coprocessor | Bit banged I2C port |

Some of these boards are now working whilst others are on the desk waiting to be populated. For the working boards, there are all the details in their respective boards folder. For the boards under test, I've put some very basic details in their boards folder for now.

# Address Map
I'm trying to keep this global address map as up to date as I can. The current address map is as follows:

| Board | Board | Address Range | Notes |
| :---- | :---- | :---- | :---- |
| RC101 | 68000 CPU | MREQ: 0xF00000..0xF7FFFF<br>IORQ: 0xF80000..0xFFFFFF | Autovectored interrupts only |
| RC102 | 128K EEPROM & 1M RAM | ROM: 0x000000..0x0FFFFF<br>RAM: 0x100000..0x1FFFFF | See note #2 |
| RC103 | DUAL DUARTs | 0xD00000..0xD03FFF | Jumper selectable address range - See note #1 |
| RC104 | DUAL PI/Ts | 0xD08000..0xD0BFFF | Jumper selectable address range |
| RC105 | MFPs | 0xD10000..0xD13FFF | Jumper selectable address range |
| RC106 | 68302 CPU | MREQ: 0xFD0000..0xFDFFFF<br>IORQ: 0xFE0000..0xFEFFFF | Software programmable via /CS3 |
| RC107 | 1M FLASH & 1M RAM | 0x000000..0x5FFFFF | Jumper selectable 1Mb blocks - See note #2 |
| RC108 | Hybrid SPI | 0xD20000..0xD23FFF | |
| RC109 | DUART & MFP | 0xD00000..0xD03FFF | Jumper selectable address range - See note #1|
| RC110 | 68020 CPU | TBD | |
| RC111 | DUART & MATH | TBD | Jumper selectable address range - See note #1 |
| RC200 | 8-Slot RCBus Backplane | LEDs & Buttons: I/O address 0x00<br>CompactFlash: I/O addresses 0x10..0x17 | See Steve Cousin's [SC719](https://smallcomputercentral.com/rcbus/sc700-series/sc719-rcbus-digital-i-o-module/) and [SC729](https://smallcomputercentral.com/rcbus/sc700-series/sc729-rcbus-compact-flash-module/) for more details. |
| RC201 | 68000 CPU | MREQ: 0xF80000..0xF9FFFF<br>IORQ: 0xFA0000..0xFBFFFF | Supports vectored interrupts |
| RC202 | DUART | 0xD00000..0xD027FF | Jumper selectable address range - See note #1 |
| RC203 | DUAL PI/Ts | 0xD08000..0xD0BFFF | Jumper selectable address range |
| RC204 | ~~1M FLASH & 3M RAM~~ | ~~ROM: 0x000000..0x0FFFFF<br>RAM: 0x100000..0x3FFFFF~~ | ~~See note #2~~ |
| RC205 | 68020 CPU | MREQ: 0xF80000..0xF9FFFF<br>IORQ: 0xFA0000..0xFBFFFF | Supports vectored interrupts |
| RC206 | ~~68008 CPU~~ | ~~TBD~~ | |
| RC207 | ~~1M FLASH & 1M RAM~~ | ~~RAM: 0x000000..0x0FFFFF<br>ROM: 0x700000..0x7FFFFF~~ | ~~See note #3~~ |
| RC208 | 1M FLASH & 1M RAM | RAM: 0x000000..0x0FFFFF<br>ROM: 0x700000..0x7FFFFF | See note #4 |
| RC209 | 1M FLASH & 3M RAM | RAM: 0x000000..0x2FFFFF<br>ROM: 0x700000..0x7FFFFF | See note #4 |
| RC210 | 68302 CPU | MREQ: 0xF80000..0xF9FFFF<br>IORQ: 0xFA0000..0xFBFFFF | Software programmable via /CS3 and /CS4 <br>Supports vectored interrupts |
| RC212 | CPLD SPI board | 0xD20000..0xD23FFF |
| RC214 | 8-Slot RCBus Backplane | LEDs & Buttons: I/O address 0x00<br>CompactFlash: I/O addresses 0x10..0x17 | See Steve Cousin's [SC719](https://smallcomputercentral.com/rcbus/sc700-series/sc719-rcbus-digital-i-o-module/) and [SC729](https://smallcomputercentral.com/rcbus/sc700-series/sc729-rcbus-compact-flash-module/) for more details. |
| RC215 | 68EC030 CPU | MREQ: 0xF80000..0xF9FFFF<br>IORQ: 0xFA0000..0xFBFFFF | Supports vectored interrupts |
| RC216 | DUART + MATHS | DUART: 0xD00000..0xD007FF<br>MATHS: 0xD03800..0xD03FFF | Fixed DUART address - See note #1 |

1. These boards share the same address range so that the same monitor code can be used with the MC68681 DUARTs on each of the boards.
2. RAM addresses 0x100000..0x1003FF hold the exception vector table.
3. ~~ROM is at address 0x000000 until 1st write then RAM at 0x000000 and ROM at 0x700000.~~
4. ROM is at address 0x000000 until 4th /AS then RAM at 0x000000 and ROM at 0x700000.

Note: When using the MC68302 CPU board and a modified ROM/RAM board, the ROM devices will initially be mapped to address 0x000000 and selected with the chip select signal /CS0. The MC68302 can then remap /CS0 (and /CS1 for the RAM devices) to an alternate location in the address space. 

# RCBus Compatability
I have a number of Steve Cousin's RC2014&trade; / RCBus boards that I have been able to use successfully in the 68000 system. The code folder holds some example code for these boards as well as CP/M-68K v1.3 using the CompactFlash storage.

| Name | Description |
| :---- | :---- |
| [SC129](https://smallcomputercentral.com/rcbus/sc100-series/sc129-digital-i-o-rc2014/) | digital I/O module |
| [SC145](https://smallcomputercentral.com/rcbus/sc100-series/sc145-compact-flash-rc2014/) | CompactFlash module |
| [SC611](https://smallcomputercentral.com/rcbus/sc600-series/sc611-rcbus-micro-sd/) | MicroSD module |
| [SC704](https://smallcomputercentral.com/rcbus/sc700-series/sc704-rcbus-i2c-bus-master/) | I2C bus master module |
| [SC406](https://smallcomputercentral.com/i2c-bus-modules/sc406-i2c-temperature-sensor-module/) | I2C temperature sensor module |
| [SC705](https://smallcomputercentral.com/rcbus/sc700-series/sc705-rcbus-serial-acia/) | serial ACIA module |
| [SC729](https://smallcomputercentral.com/rcbus/sc700-series/sc729-rcbus-compact-flash-module/) | CompactFlash module |

The SC145 & SC729 CompactFlash modules have both been tested with CP/M-68K v1.3 and appear to operate correctly.

I've ported part of J B Langston's [TMS9918A code](https://github.com/jblang/TMS9918A/tree/master) to work with Shiela Dixon's [TMSEMU RCBus video card](https://peacockmedia.software/RC2014/TMSEMU/). There are now several demos working as I've slowly added more functionality to the TMS library. Some demos have also been ported from assembler to C along with modifications to the library to support C function calls.

I've also had success in porting some of Dean Netherton's [HDMI for RC](https://www.dinoboards.com.au/hdmi-for-rc) (V9958A) demonstration code. There are now several demos working as I've slowly explored his Tang Nano 20K FPGA emulation of a V9958A chip.

# Software Development
All of the early software - i.e. the monitor program - was developed and initially tested using EASy68K & SIM68K under Windows 10.

I moved my development across to a Linux Mint system for a few months but eventually the number of niggles became too much and I've now moved to a Windows 11 system.

I've left the command line version of the EASy68K assembler in another repository as that runs just fine from a Linux command prompt. I made a few tweaks and corrections and you can find it in a separate repository called EASy68K-asm.

Unfortunately I've had little success in building Newlib or similar libraries to create a libc for my system. This is purely down to my lack of experience / understanding of the configuration and build process. I've therefore resorted to rolling my own libc using the code detailed in [The Standard C Library by P.J.Plauger](https://www.amazon.co.uk/Standard-C-Library-P-J-Plauger/dp/0131315099) as a starting point. 

# Hardware Library
I'm not a C++ programmer so I figured I would try and learn about C++ and classes and decided to throw myself in at the deep end - the really deep end!

Having returned to the world of microcontrollers by playing around with some Arduino UNO boards, I figured that I might try and create some hardware libraries in the style of Arduino.

Currently I have a serial port library that provides similar functionality to some of the functions in the [Arduino Serial class](https://docs.arduino.cc/language-reference/en/functions/communication/serial/) that supports the dual MC68681 SIO board.

# Component Sourcing
Whilst many of the TTL logic devices are generally still available as NOS (New Old Stock), almost all the larger chips (CPUs, DUARTS etc) are now obsolete and can be difficult to locate. Here in the UK my sources are either [Silicon Ark](https://www.silicon-ark.co.uk/) or ebay.

I've also used AliExpress but a note of caution. It has been my experience that quite a few sellers on AliExpress are claiming that their chips are new devices. In reality these devices have most likely been reclaimed from old scrapped boards and have solder on their pins. My experience with these devices is that they do work as they should but the presence of the solder makes their pins 'sticky'. After several insertions and removals, either the IC socket breaks or a pin breaks off the device. For me, this was particually the case when using EEPROM or FLASH devices and going through the early burn and learn programming process.

Another source of devices is UTSource. However my only 2 experiences with them have been negative and I've closed my account with them. On the first occasion I ordered 3x Motorola MC68340RP16 devices at $14.61 (USD) each, only to then receive an email stating that the price had gone up to $140 (USD) each! My second order for some standard TTL ICs resulted in an email asking for more money too. This seems to be a common issue according to various reports so I now avoid them.
  