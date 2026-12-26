# Solar Telemetry Enclosure — CAD Models

Parametric OpenSCAD enclosure for the **Waveshare ESP32-S3-Touch-LCD-3.5** solar car telemetry display.

## Files

| File | Description | Print Orientation |
|------|-------------|-------------------|
| `solar_telemetry_enclosure.scad` | Full assembly preview (all 4 parts) | — preview only — |
| `bezel.scad` | Part 1: Front bezel with sun hood | Face-down on PEI |
| `rear_shell.scad` | Part 2: Rear shell with vents + ball mount | Face-up |
| `spacer.scad` | Part 3: Middle structural bracket + IMU mount | Flat |
| `battery_cradle.scad` | Part 4: 18650 snap-in battery holder | Opening facing up |

---

## Software Requirements

- **OpenSCAD 2021.01 or newer** — free, open source  
  Download: <https://openscad.org/downloads.html>

No external libraries required. All files are self-contained.

---

## How to Open and Render

### Assembly preview
1. Open `solar_telemetry_enclosure.scad` in OpenSCAD
2. Press **F5** (preview) to see all parts in position with colors

### Export individual part STLs
1. Open the individual part file (e.g. `bezel.scad`)
2. Press **F6** to fully render (may take 10–30 seconds)
3. Go to **File → Export → Export as STL…**
4. Send the `.stl` to your slicer

---

## Print Settings

| Parameter | Value | Notes |
|-----------|-------|-------|
| **Material** | ASA | Required — survives 60°C+ windshield environment |
| **Nozzle temp** | 250°C | Adjust ±5°C for your brand |
| **Bed temp** | 100°C | PEI sheet recommended |
| **Enclosure** | Required | Prevents ASA warping |
| **Layer height** | 0.2 mm | Standard quality |
| **Perimeters / walls** | 3 | 4 for `battery_cradle.scad` snap arms |
| **Infill** | 20% gyroid | Gyroid for isotropic strength |
| **Supports** | Bezel only | Sun hood underside needs support — use tree supports, interface layer only |

---

## Part Print Order

1. **`bezel.scad`** — Print first; test display cutout fit before printing the rest
2. **`spacer.scad`** — Quick print; validate PCB hole alignment
3. **`battery_cradle.scad`** — Test 18650 snap fit
4. **`rear_shell.scad`** — Largest part; print last once dimensions are confirmed

---

## Assembly Sequence

1. **Seat the display** — lower the Waveshare module into the bezel from the rear; it should sit flush with the 2 mm recess. Secure with 4× M2.5 × 6 mm screws into the PCB bosses.
2. **Install the spacer** — place the spacer plate behind the PCB, aligning M2.5 holes. Snap the BNO085 breakout onto the IMU platform with 4× M2.5 × 4 mm screws.
3. **Route cables** — route I2C, power JST wires through the spacer cable channels; leave enough slack for the rear shell.
4. **Insert battery cradle** — press the loaded 18650 cradle into the rear shell battery bay pocket; it snaps in place.
5. **Close the enclosure** — align bezel and rear shell, press until all 4 snap tabs click. Secure with 4× M2.5 × 10 mm screws through the perimeter (optional for field service).

---

## Modifying Dimensions

All key dimensions are defined as named constants at the top of each `.scad` file. The same constants are repeated in each file so parts are self-contained and can be edited independently.

Key parameters to adjust:

```openscad
enc_w   = 85;    // overall outer width
enc_h   = 100;   // outer height (excluding sun hood)
enc_d   = 34;    // overall depth
wall    = 2.5;   // wall thickness
disp_w  = 54;    // display cutout width
disp_h  = 72;    // display cutout height
```

After changing a value, press **F6** to re-render and **F5** to preview.

---

## Tolerance Notes

- **Display cutout too tight:** increase `disp_w` and/or `disp_h` by 0.2 mm increments
- **Display cutout too loose:** decrease by 0.2 mm increments
- **PCB bosses don't align:** measure your actual module; adjust `boss_x` / `boss_y` in `bezel.scad`
- **Battery doesn't snap in:** increase `batt_d` by 0.2 mm in `battery_cradle.scad`
- **Snap tabs too tight/loose:** adjust `snap_t` (tab tooth depth) and `snap_slot_d` (receiver slot width)

---

## Target Specifications

| Measurement | Value |
|-------------|-------|
| Outer width | 85 mm |
| Outer height (with sun hood) | 112 mm |
| Outer depth | 34 mm |
| Display active area | 52 × 70 mm (3.5", 320×480) |
| Display cutout | 54 × 72 mm |
| Weight (dry) | ~95 g |
| Weight (with 18650) | ~150 g |
| Display module | Waveshare ESP32-S3-Touch-LCD-3.5 |
| PCB dimensions | 72.5 × 94.5 mm |
| Mounting holes | 4× M2.5, 65 × 87 mm pattern |
