# Assembly, BOM & Pinouts

## Buy separately

| Qty | Part | Notes |
| ---: | --- | --- |
| 2 | [nice!nano v2](https://nicekeyboards.com/docs/nice-nano/pinout-schematic/) | Headerless (presses onto spring headers) |
| 1 | [1.3" SH1106 OLED](https://thepihut.com/products/1-3-oled-display-module-128x64) | 128×64, I²C `0x3C`, pre-soldered 4-pin (`GND VCC SCL SDA`) |
| 1 | [Azoteq TPS43-201A-S](https://www.digikey.com/en/products/detail/azoteq-pty-ltd/TPS43-201A-S/7164940) | Bare ZIF module (`AZC279B02`) |
| 2 | 3.7V LiPo battery | Protected, ≥100 mA charge, ≤13×32×3.5 mm, PH 2.0 (pin 1 = `+`) |
| 42 | Kailh Choc v1 switches & keycaps | 1u, 18×17 mm spacing |
| 1 | Touchpad FFC | GCT `05-06-D-0030-A-4-06-4-G` (30 mm, 6-pin, 0.5 mm, opposite-side) |

## Ordering (PCBWay)

- **PCBA:** Upload `pcb/production/left/` and `pcb/production/right/` (Gerber ZIP, BOM, CPL, `Assembly.txt`). 2-layer, 1.6 mm FR4, 1 oz, ENIG; bottom SMT + top TH (right also uses top SMT for `J3`).
- **Case:** Print the four `case/mongo42_*.step` shells in MJF PA12 matte black.
  - 10× M2×2.5 brass heat-set inserts (flush in lid bosses) + 10× M2×10 extra-low head screws
  - 4× Ø4×1.5 mm NdFeB disc magnets (opposing poles across seam)
  - `case/oled_lens.dxf` (0.8 mm smoke PMMA) + `case/tps43_cover.dxf` (0.7 mm matte black polycarbonate)
- **Magnetic cable (optional, for separated wired split):** 300 mm 5-wire (30 AWG) signal cable using `C56314283` + `C56314411` and `case/extension_*_end.step`.

## Key board parts

| Location | Part |
| --- | --- |
| Left J1 (sprung) | Hong Cheng `HC-CX-PH254-1x5PW-4050B` ([C56314283](https://www.lcsc.com/product-detail/C56314283.html)) |
| Right J1 (flat) | Hong Cheng `HC-CX-FH254-1x5PW-4040B` ([C56314411](https://www.lcsc.com/product-detail/C56314411.html)) |
| Right J3 (FPC) | XUNPU `FPC-05FB-6PH20` ([C2856827](https://www.lcsc.com/product-detail/C2856827.html)) |
| Controller headers | MAC8 `XB-3-3.5-12P` spring headers |
| Power switch | Bailey `MSK12C02-GB1.5` |

## Build order

1. **Controllers:** Press bare `nice!nano v2` onto the spring headers (USB at rear, components up; leave the two rear `B-/B+` holes empty).
2. **Flash:** Plug in one half via USB-C, double-tap `SW23`, drop `firmware/dist/mongo42_left.uf2` or `mongo42_right.uf2`.
3. **Switches:** Seat Choc switches through the top shell into the PCB sockets (support from below).
4. **OLED (left):** Verify `GND VCC SCL SDA` left-to-right (USB at rear) and plug into `J3`.
5. **Touchpad (right):** Point edge notch right toward the keys, connect the 30 mm FFC to the sensor ZIF and `J3` (above PCB), test before taping down.
6. **Batteries & close:** Verify PH 2.0 polarity (pin 1 `+`, pin 2 `GND`), switch `SW22` off, seat packs, fasten 5× M2×10 screws per half.

![Touchpad ribbon](ribbon.png)

## Pinouts

### Magnetic link (`J1`)

| Left J1 | Right J1 | Signal |
| ---: | ---: | --- |
| 1 | 5 | Left detect (`P0.09`) → Right GND |
| 2 | 4 | Left TX (`P0.31`) → Right RX (`P0.29`) |
| 3 | 3 | GND |
| 4 | 2 | Left RX (`P0.29`) ← Right TX (`P0.31`) |
| 5 | 1 | Left GND ← Right detect (`P0.09`) |

Extension cable: wired straight-through (`L1–5` → `R5–1`), no power lines.

### Touchpad (`TPS43` → `Right J3`)

| TPS43 | Signal | Right J3 | MCU |
| ---: | --- | ---: | --- |
| 1 | RDY | 6 | U1.11 |
| 2 | NRST | 5 | U1.12 |
| 3 | GND | 4 | GND |
| 4 | VDDHI | 3 | +3V3 |
| 5 | SCL | 2 | U1.6 |
| 6 | SDA | 1 | U1.5 |
