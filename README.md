# MONGO-42

42-key Choc v1 split keyboard in three pieces: two slim halves and a middle block with a screen and a touchpad. They snap together with magnets. Each piece has its own controller, battery, USB-C port and power switch.

![MONGO-42](docs/preview.png)

- The **right half** is the main one. The computer plugs into it, or connects over Bluetooth.
- **Snapped on:** a piece talks to the right half by serial, through the magnetic contacts.
- **Apart:** it uses Bluetooth.
- **Without the middle:** the halves still work, and can snap straight to each other.

Rev 10. Not built yet. The files in `firmware/` are still for rev 9: serial and Bluetooth at the same time needs a modified ZMK, which comes once there are boards to test on.

| Path | Contents |
| --- | --- |
| `pcb/` | KiCad / Kelvin projects and PCBWay files (`production/`) |
| `case/` | Shells, trays, switch cap and the two covers |
| `firmware/` | ZMK board and keymap (rev 9), and the bootloader (`dist/`) |
| `docs/assembly.md` | Ordering and assembly |
