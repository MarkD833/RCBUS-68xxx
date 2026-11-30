# BOOT ROM & RAM board - 1M ROM + 3M RAM

![](../../images/RC209_1.JPG)

# Details
This is my RC209 BOOT ROM & RAM board and it is designed to plug into an RCBus-80 backplane with support for 1M ROM (via 2x AM29F040 FLASH chips) and 3M RAM (via 6x Toshiba TC554001 SRAMs). The FLASH chips and SRAMs are used as a pair to allow 16-bit wide memory accesses.

This board is an enhanced version of my earlier RC208 board. This board presents the flash memory at address 0x000000 at reset and disables access to the RAM. After 4 address strobes, the flash memory is automatically moved up to address 0x700000 and the RAM becomes available at address 0x000000.

## Address Decoding
The address decoding is carried out by a 74LS138 that divides the lower 8Mb of memory space into eight 1Mb blocks.

After reset, the 74LS165 sets its Q7 output to a '1'. This '1' is then OR'd with address lines A20, A21 and A22 using 3 OR gates of the 74LS32 forcing their outputs to be a '1'. The outputs of the 3 OR gates are then fed into the A0, A1 and A2 inputs of the 74LS138 which forces output O7 of the 74LS138 low selecting the ROMs.

**68000**: After 4 address strobes, the 68000 has read the initial stack pointer and initial program counter from the ROMs and Q7 of the 74LS165 goes to a '0' allowing the outputs of the 3 OR gates to follow the logic levels on A20, A21 and A22. The 74LS138 then selects the RAM for any address between 0x000000..0x0FFFFF and the ROM for any address between 0x700000..0x7FFFFF.

**68008**: After 8 address strobes, the 68008 has read the initial stack pointer and initial program counter from the ROMs and Q7 of the 74LS165 goes to a '0' allowing the outputs of the 3 OR gates to follow the logic levels on A20, A21 and A22. The 74LS138 then selects the RAM for any address between 0x000000..0x0FFFFF and the ROM for any address between 0x700000..0x7FFFFF.

**Note:** If this board is used with an MC68302 processor, then see the note further down regarding the ability to externally remap the ROM & RAM devices.

## Bus Width 
A 74LS139 generates the read and write signals for each of the memory chips and takes care of byte or word accesses.

## DTACK
A 74LS125 is used to generate a simple /DTACK signal driven directly from the EEPROM and SRAM chip select signals without any wait period.

# Board Assembly
This is my first board that makes extensive use of SMD components. There are some SMD decoupling capacitors on the rear of the board but the bulk of the SMD components are on the top side of the board.

My SMD soldering skill as fairly primative, revolving around the use of 0805 devices, so this board is a major stepping stone. The one thing that makes the board look really tidy is that I purchased an SMD stencil for the top side of the board at the same time as I had the boards manufactured.

Once the solder paste was applied - with the aid of the stencil - the SMD components were all placed on the top of the board. I used a fairly simple 2 inch square hot plate as my heat source and slowly worked my way along the board till all the solder paste melted and the devices were soldered to the board.

After that, solder the remaining 8 decoupling capacitors to the rear of the board followed by the PLCC sockets, 2x3 pin header and the 2x40 edge connector.

When fitting the 80-pin right angle connector, initially only solder a couple of pins at opposite ends of the connector so that you can make any adjustments if the board is not vertical when fitted to the backplane.

Finally, set the jumpers for on-board or off-board chip select for your specific configuration - i.e. 680x0 or 68302 processor.

# Jumpers
+ J2 & J3 - Chip Selects
  + On board chip selects: jumper ROM /CS to INT and RAM bank #0 /CS to INT.
  + External Chip Selects: jumper ROM /CS to EXT and RAM bank #0 /CS to EXT.
+ JP1 - /AS counter
  + 68000/68010: Solder pads 2-3
  + 68008: Solder pads 1-2

Note that RAM banks #1 & #2 are hard wired to be decoded on board using address ranges 0x100000..0x1FFFFF and 0x200000..0x2FFFFF.

# Errors
+ The silk screen printing for the RAM /CS INT/EXT jumper incorrectly shows bank #3 instead of bank #0.

# History
+ v1.0 - initial design




This is a 3D render of my new BOOT ROM & RAM board. It is almost identical to my RC204 board but incorporates the same automatic BOOT ROM switching that my RC208 board uses.

The ROMs are at address 0x000000 at reset. The ROMs stay mapped to this address for the first 4 address strobes after a reset and then automatically get mapped to address 0x700000 and the RAMs become available at addresses 0x000000..0x0FFFFF, 0x100000..0x1FFFFF and 0x200000..0x2FFFFF until the next reset. 

This memory board should automatically remap the memory chips.

This is very much a prototype at the moment and I need to see if my SMD soldering is up to the task!
  


