# RCBus-80 Backplane

![](../../images/RC214-1.png)

# Details
This is my second offering of an RCBus-80 backplane. In the past I have used Steve Cousins SC701 6-slot backplanes for my boards. However, I found that at 6 slots, I might run out slots.

I had a chat with Steve to get his approval for me to take his SC701 backplane design and alter it for my own needs.

This backplane I've put together has 2 additional slots - making 8 in total. It also incorporates parts of Steve's SC719 digital I/O board to give 8 debug LEDs and 8 tactile pushbuttons. I also incorporated his SC729 CompactFlash module (with electronics by Tadeusz Pycio - www.vtsys.pl) as well.

The downside is that there is no expansion RCBus-80 connector to extend the bus further.

As well as combining Steve's SC701, SC719 and SC729 into one board, I've also added an LED driven by the /HALT signal buffered by one of the spare 74LS32 OR gates.

**NOTE** This board has provision for an optional voltage regulator such as the Recom Power R-78K-2.0 DC-DC converter.

# Board Assembly
Assembly of the board should be fairly straightforward. There are no surface mount devices to deal with.

If you choose to use a DC voltage regulator in your configuration, then fit the regulator U9 as well as the capacitors C19, C20 & C21. If powering from an external +5V supply, you can simply insert a wire link between J13 & J14 instead of fitting U9, C19, C20 & C21.
 
Note regarding C17 - the capacitor is rather close to the pins that poke out the back of a board fitted to slot 8. Either use a standard height 100uF capacitor and bend the legs to 90 degrees so it sits horizontal to the board or use one of the lower profile capacitors that are around 7mm or 8mm tall.

Depending on your choice of LED colours, the associated current limiting resistor may need to be altered to give visually similar brightnesses.

# CompactFlash Adapter Header
The 2x20 header for the CompactFlash adapter can be a standard 2x20 0.1in (2.54mm) pin header or you can use a 2x20 shrouded IDC connector with ejector levers. The latter provides keying to avoid inserting the CompactFlash adapter the wrong way round and ejector levers to avoid bending pins.

# Jumpers
I have replicated some of the jumpers that Steve provides on his SC701 whilst removing a lot of the signal jumpers that the SC701 and my RC200 board provided as my RCBus 68000 design requres those signals to pass straight through from one backplane connector to the next.

J11 should normally have a jumper fitted to connect the DS1233 reset signal to the backplane.

J12 can be used to provide an off-board reset switch if needed.
 
# Future Enhancements
None yet.

# Errors
+ C17 - depending on the height of this capacitor, you may find it isn't possible to fully insert a board into the last backplane slot without bending the capacitor out of the way slightly.

# History
+ v1.0 - initial design
