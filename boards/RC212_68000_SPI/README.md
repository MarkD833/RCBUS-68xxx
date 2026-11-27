# RC212 - CPLD based SPI Interface Board

![](../../images/RC212-1.png)

# Details
This board is my attempt at a higher speed SPI interface for my RCBus 68000 system. I initially had a design based around the now obsolete TP3465V Microwire device but the TP3465V devices I received were fake. I then discovered a CPLD based alternative that offered very similar functionality. The design uses an an ATMEL ATF1504AS CPLD and is based around Daryl Rictor's [65SPI](https://sbc.rictor.org/65spi2.html) design that was further modified for a 68000 system by Brian Powell.

The design has 4x 3.3V SPI ports and 3x 5V SPI Ports and is currently undergoing bench testing and if successful I will post the design files here.
