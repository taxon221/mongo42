# Ordering and assembly

![The three boards, underside](board.png)

## 1. Boards (PCBWay)

Three boards: upload the Gerbers, BOM and CPL from each folder in `pcb/production`. Settings: 4 layers, 1.6 mm, 1 oz, ENIG, assembly on both sides. Paste this into the order notes:

> SW1–SW21 are Kailh Choc v1 hot-swap sockets (CPG135001S30), on the bottom. Solder sockets only, no switches. CPL position is the midpoint of the two solder pads.
> Magnetic connectors (left J3, right J3, block J2 and J3) go on the underside, contacts facing out over the board edge. The MPNs differ on purpose: pins on one side, flat contacts on the other.
> Block DS1: solder the OLED on a 1×4, 2.54 mm pin header, glass facing up, pin 1 = GND.
> On all three boards, mount the u-blox BMD-340-A-R (U1, LCSC C5456944) on the underside with its PCB antenna facing the top edge of the board.
> All three boards: after assembly, program `nice_nano_bootloader-0.11.0_s140_6.1.1.hex` through J5 (SWD, nRF52840, chip may need a recover/erase first).

Send the `.hex` from `firmware/dist/` with the order. Without it the boards will not show up over USB.

## 2. Case

- Print the six `mongo42_*` parts in MJF PA12, black, and three of `switch_cap` in SLS PA12, white.
- Cut `cover_screen.step` from 0.8 mm smoked acrylic and `cover_pad.step` from 0.8 mm matte black polycarbonate.

## 3. Buy separately

| Qty | Part |
| ---: | --- |
| 1 | Azoteq TPS43-201A-S touchpad |
| 1 | Ribbon, touchpad to middle board: GCT `05-06-D-0030-A-4-06-4-G` |
| 3 | LiPo battery, protected, 302030 (3 × 20 × 32 mm with its protection board, about 120 mAh), 1.25 mm 2-pin plug |
| 42 | Choc v1 switches and 1u keycaps (18 × 17 mm spacing) |
| 8 | Magnets, 10 × 4 × 2 mm, magnetised through the 2 mm |
| 12 | M2 × 8 thread-forming screws, countersunk (halves) |
| 4 | M2 × 8 thread-forming screws, low head (block) |
| 16 | Rubber feet, 8 mm |

The boards charge at 50 mA. Do not use a smaller battery than 100 mAh.

**Check battery polarity before plugging in.** `+` and `−` are marked next to J4; 1.25 mm plugs are sold both ways round.

## 4. Build

1. Glue the magnets into the trays, with this pole facing out:

   | Tray | Magnets | Pole facing out |
   | --- | ---: | --- |
   | Left half | 2 | N |
   | Block, left side | 2 | S |
   | Block, right side | 2 | N |
   | Right half | 2 | S |

   Check that each joint pulls together before the glue sets.
2. Plug each board into USB and double-tap reset. It should show up as a USB drive; firmware for this revision goes on there.
3. Halves: drop a switch cap into the tray's slot, notch up. Plug the battery in and lay it on the board, lower the board so the switch lever sits in the cap's notch, add the shell, then fit six countersunk screws from the top.
4. Block: put the shell over the board, bring the ribbon from J6 up through the opening, connect the touchpad and drop it in. Turn it over, plug the battery in and tape it to the board where it says BATTERY HERE. Drop a switch cap into the tray, add the tray and four screws from below.
5. Test the screen and touchpad, then stick on the two covers. Check Bluetooth range with the block assembled, since the OLED overlaps part of the antenna area.
6. Push in switches and keycaps, and add the feet.

## Port and switch

- Each piece has one USB-C port, for charging and firmware. The computer plugs into the right half.
- One cable charges all three while they are together.
- The switch turns a piece off. It still charges when off. On the halves, the dot next to it glows while charging.

## Pins

| Signal | Left | Right | Middle |
| --- | --- | --- | --- |
| Left–right serial TX / RX / detect | P1.09 / P0.12 / P0.07 | P0.24 / P0.13 / P0.22 | – |
| Middle–right serial TX / RX / detect | – | P0.05 / P0.08 / P1.09 | P0.24 / P0.13 / P0.07 |
| Screen and touchpad SDA / SCL | – | – | P0.05 / P0.08 |
| Touchpad ready / reset | – | – | P1.09 / P0.12 |
| Battery sense | P0.04 | P0.04 | P0.04 |

One strip of eight contacts per joint, the same on every face. Board labels, back to front:

| Label | Carries |
| --- | --- |
| `5V`, `GND` | Power shared across the joint |
| `L>R`, `R>L` | Left–right serial, arrow = direction |
| `LCC` | Detect: drops to about 0.6 V when left and right are joined |
| `M>R`, `R>M` | Middle–right serial |
| `MCC` | Detect: drops to about 0.6 V when middle and right are joined |
| `NC` | Not connected |

J5 is the SWD debug header: `3V3 DIO CLK RST GND`.
