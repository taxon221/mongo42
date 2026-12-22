# MONGO-42

42-key Choc v1 split keyboard. Magnetic unibody, wired split (magnetic cable), or wireless BLE — switches automatically on one firmware.

![MONGO-42](docs/preview.png)

- **Left:** `nice!nano v2`, 1.3" SH1106 I²C OLED, 5-pin magnetic pogo connector
- **Right:** `nice!nano v2`, Azoteq TPS43 touchpad (ZIF), 5-pin magnetic socket
- **Build:** PCBWay turnkey PCBA + MJF PA12 case, plug-and-play final build (no soldering)

## Layout

| Path | Contents |
| --- | --- |
| `pcb/` | KiCad / Kelvin projects (`mongo42_left`, `mongo42_right`) and PCBWay files (`production/`) |
| `case/` | Case shells, OLED lens, touchpad cover, and magnetic cable ends (STEP / STL / DXF) |
| `firmware/` | ZMK shield, keymap, and prebuilt `.uf2` files (`firmware/dist/`) |
| `docs/` | [Assembly, BOM & Pinouts](docs/assembly.md) |
