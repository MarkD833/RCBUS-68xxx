*******************************************************************************
* RCBus MC68000 Memory Map - No CP/M-68K - for rcMON68Kv2.0
* Assumes RC208 memory board that auto remaps the ROM to 0x700000
*******************************************************************************
*    #     # ####### #     # ####### ######  #     # 
*    ##   ## #       ##   ## #     # #     #  #   #  
*    # # # # #       # # # # #     # #     #   # #   
*    #  #  # #####   #  #  # #     # ######     #    
*    #     # #       #     # #     # #   #      #    
*    #     # #       #     # #     # #    #     #    
*    #     # ####### #     # ####### #     #    #    v3 - For RC208
*******************************************************************************
* This file holds the memory layout information for my RCBus MC68000 processor
* board.
*
* ROM : 1M organised as 512K x 16bits (2x SST39SF040 FLASH)
* RAM : 1M organised as 512K x 16bits (2x AS6C4008 SRAM)
*
* RAM starts at 0x000000 up to 0x0FFFFF (1M)
* ROM starts at 0x700000 up to 0x7FFFFF (1M)
*
* Use EASyBIN to split the S-Record into ODD and EVEN bytes.
* The *_0.BIN file goes in the U ROM socket - holding D08..D15
* The *_1.BIN file goes in the L ROM socket - holding D00..D07
*******************************************************************************
* The memory map looks like this:
*
* +--------------------+ <- $000000 (Start of RAM)
* | RAM Exception      |
* | Vector Table       |
* +--------------------+ <- $000400
* | Free RAM           |
* +--------------------+
* .                    .
* .                    .
* +--------------------+
* | Stack              |
* +--------------------+ <- $0FF800
* | rcMON Variables    |
* +--------------------+ <- $0FFFFF (End of RAM)
* .                    .
* .                    .
* .                    .
* +--------------------+ <- $700000 (Start of ROM)
* | ROM Exception      |
* | Vector Table       |
* +--------------------+ <- $700400
* | CP/M-68K v1.3      |
* +--------------------+ <- $704000
* | rcMON68K           |
* +--------------------+ <- $709000
* | EhBASIC            |
* +--------------------+
* .                    .
* .                    .
* +--------------------+ <- $7FFFFF (End of ROM)
*
*******************************************************************************

*******************************************************************************
* ROM_BASE is the start address of the ROM and is hardware configured for
* address $700000. There's 1Mb ROM fitted so ROM_LEN is set to $100000.
*
ROM_BASE		EQU		$700000
ROM_LEN			EQU		$100000

*******************************************************************************
* MON_BASE is the start address in ROM for the simple ROM monitor program.
*
MON_BASE		EQU		$707000

*******************************************************************************
* EHBASIC_BASE is the start address in ROM for EhBASIC.
*
EHBASIC_BASE	EQU		$709000

*******************************************************************************
* RAM_BASE is the start address of the RAM and is hardware configured for
* address $000000. There's 1Mb RAM fitted so RAM_LEN is set to $100000.
*
RAM_BASE		EQU		$000000
RAM_LEN			EQU		$100000

*******************************************************************************
* VEC_BASE is the start address in RAM for the RAM based MC68000 exception
* vector table. It's normally set to RAM_BASE (i.e. start of RAM).
*
VEC_BASE		EQU		RAM_BASE
VEC_SIZE		EQU     $400         * table takes up 1024 bytes

*******************************************************************************
* IO_BASE is the start address of a block of memory in MC68000 memory space
* that maps onto the RCBus 256 byte IO space. Accessing this memory will
* generate an /IORQ on the RCBus.
* For the RC201 processor I/O space is $FA0000..$FBFFFF
*
IO_BASE			EQU		$FA0000

*******************************************************************************
* MEM_BASE is the start address of a block of memory in MC68000 memory space
* that maps onto the RCBus 64K Memory space. Accessing this memory will
* generate an /MREQ on the RCBus.
* For the RC201 processor MEM space is $F80000..$F9FFFF
* 
MEM_BASE		EQU		$F80000

*******************************************************************************
* CPM_BASE is the start address in ROM for CP/M-68K v1.3 and has to match the
* address used when the CCP & BDOS was built.
*
CPM_BASE		EQU		$700400		* CP/M-68K entry point

*******************************************************************************
* CCP_BSS_BASE is the start of a block of RAM for the CP/M-68K CCP & BDOS to
* use and has to match the address used when the CCP & BDOS were built. In my
* case, I set it to $0FD800.
* CCP_PRIV is the amount of RAM that the CCP & BDOS need. This comes from the
* MAP file when the CCP & BDOS was built. I rounded it up to 4096 bytes.
*
CCP_BSS_BASE	EQU     $0FD800
CCP_PRIV		EQU		4096

*******************************************************************************
* MON_PRIV is a block of RAM for the monitor to use to store any private
* variables. It's currently set to be 2048 bytes.
*
MON_PRIV		EQU     2048

*******************************************************************************
* STACK_START is the initial stack start address and is set to be just below
* the monitor private variables area. The stack will grow downwards from this
* address.
*
STACK_START		EQU		RAM_BASE+RAM_LEN-MON_PRIV

