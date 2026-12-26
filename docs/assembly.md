# Ordering and assembly

![Right board, underside](board.png)

## 1. Boards (PCBWay)

Upload the Gerbers, BOM and CPL from `pcb/production/left` and `pcb/production/right`. Settings: 4 layers, 1.6 mm, 1 oz, ENIG, assembly on both sides. Paste this into the order notes:

> SW1–SW21 are Kailh Choc v1 hot-swap sockets (CPG135001S30), on the bottom. Solder sockets only, no switches. CPL position is the midpoint of the two solder pads.
> Left DS1: solder the OLED on the 1×4 header (HDR1), glass facing up, pin 1 = GND.
> J3: magnetic connector on the top side, face toward the board edge.
> After assembly, program `nice_nano_bootloader-0.11.0_s140_6.1.1.hex` through J5 (SWD, nRF52840, chip may need a recover/erase first).

Send the `.hex` from `firmware/dist/` with the order. Without this step the boards will not show up over USB.

## 2. Case

- Print `mongo42_*_top` and `mongo42_*_bottom` in MJF PA12, black.
- Cut `panel.step` twice from 0.8 mm sheet: smoked acrylic (screen) and matte black polycarbonate (touchpad).

## 3. Buy separately

| Qty | Part |
| ---: | --- |
| 1 | Azoteq TPS43-201A-S touchpad |
| 1 | Ribbon, GCT `05-06-D-0030-A-4-06-4-G` |
| 2 | LiPo, protected, max 30 × 30 × 3.5 mm, 1.25 mm 2-pin plug |
| 42 | Choc v1 switches and 1u keycaps (18 × 17 mm spacing) |
| 6 | Magnets, 10 × 4 × 2 mm |
| 10 | M2 × 10 thread-forming screws, low head |
| 10 | Rubber feet, 8 mm |
| 1 | USB-C to USB-C cable, USB 2.0, for the wired link |

**Check battery polarity before plugging in.** `+` and `−` are marked next to J4; 1.25 mm plugs are sold both ways round.

## 4. Build

1. Glue three magnets into each top shell. The two halves must attract.
2. Plug in the `USB` port, double-tap reset, and drop `mongo42_left.uf2` or `mongo42_right.uf2` onto the drive.
3. Right half: push the ribbon into J6.
4. Lift the board into the top shell. Bring the ribbon up through the opening, connect the touchpad and test it.
5. Stick the panels on.
6. Tape the battery down in its corner marks, plug it in, and close with five screws.
7. Push in switches and keycaps.

## Ports

- `USB`: computer and charging. One cable charges both halves while they are linked.
- `LINK`: cable to the other half. Carries serial, not USB, so it does nothing in a computer.
- The switch turns the keyboard off. It still charges when off.

## Pins

| Signal | Left | Right |
| --- | --- | --- |
| Link TX / RX / detect | P1.09 / P0.12 / P0.07 | P0.24 / P0.13 / P0.22 |
| I²C SDA / SCL | P0.05 / P0.08 | P0.05 / P0.08 |
| Touchpad RDY / NRST | – | P1.09 / P0.12 |
| Battery sense | P0.04 | P0.04 |

J3, back to front on both halves: 5 V, GND, A (left TX), B (right TX), detect.
