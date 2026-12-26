# Enclosure & Mount Design — Quick Reference & CAD Models

## Overview

**Two-Part Design Package:**
1. **ENCLOSURE_DESIGN_PART1.md** — Component stack, dimensions, power bay, solar integration, quick-release mechanisms
2. **ENCLOSURE_DESIGN_PART2.md** — Assembly instructions, CAD specs, 3D printing parameters, BOM, thermal analysis

---

## Quick Specs

### **Physical Dimensions**
- **Overall:** 85 mm (W) × 112 mm (H, with sun hood) × 34 mm (D)
- **Weight:** ~150 g (with battery)
- **Display:** Waveshare ESP32-S3-Touch-LCD-3.5 (ASIN: B0F3WS2W5R) — 3.5" IPS, 320×480
- **Material:** ASA plastic, printed matte black

### **Key GPIO Assignments**
| GPIO | Function |
|------|----------|
| 6 | Backlight PWM — LOW=off (STATE_SLEEP), HIGH/PWM=on |
| 7 | SCL (I2C shared bus) |
| 8 | SDA (I2C shared bus) |
| 17 | BNO085 INT — RTC-capable ext0/ext1 wake from deep sleep |
| 21 | BNO085 RST — active-low reset |

### **Onboard I2C Devices (GPIO 7/8)**
| Address | Device | Note |
|---------|--------|------|
| 0x20 | TCA9554 I/O Expander | ⚠️ **Init FIRST** — controls LCD reset |
| 0x34 | AXP2101 PMIC | Power mgmt + battery SOC |
| 0x4B | BNO085 (external) | Primary IMU |
| 0x51 | PCF85063 RTC | Timestamps |
| 0x6B | QMI8658 (onboard) | Present but unused |

### **Component Stack (Front to Back)**
1. **Front Bezel** (3 mm) — Display cutout + 12 mm sun hood
2. **ESP32-S3 Display Module** (5 mm) — Waveshare touch screen
3. **Middle Spacer** (5 mm) — IMU bracket + cable routing
4. **BNO085 IMU** (5 mm) — Gravity-compensated acceleration
5. **Power Bay** (5 mm) — 18650 LiFePO4 cell + CN3058 charger
6. **Rear Shell** (5 mm) — Ventilation slots + ball socket mount

**Total Stack Depth:** ~30 mm (compact for dashboard mounting)

---

## 3D Printable Parts (4 Components)

### **Part 1: Front Bezel**
- **Filename:** `telemetry_bezel_round_v2.stl` (or `_rect_` for rectangular)
- **Material:** ASA (textured PEI print bed for matte finish)
- **Print Time:** 12 hours
- **Infill:** 10–15% (gyroid)
- **Features:**
  - Rectangular cutout 54 × 72 mm (1 mm clearance each side) for 3.5" display
  - Integrated 12 mm sun hood (28° slope)
  - USB-C pass-through hole (side, for firmware flashing)
  - 4× M2.5 mounting holes for display
  - Embossed bezel lip for gasket retention

### **Part 2: Middle Spacer / IMU Bracket**
- **Filename:** `telemetry_spacer_middle_v2.stl`
- **Material:** ASA
- **Print Time:** 8 hours
- **Infill:** 15% (structural)
- **Features:**
  - Rectangular frame 76.5 × 98.5 × 5 mm (PCB + 2 mm border)
  - Cross-skeleton weight-reduction cutouts
  - 4× M2.5 threaded bosses (display mounting)
  - 4× standoff receptacles (IMU mounting)
  - 2× cable channels (I2C + power routing)
  - 4× Ø 2 mm drain holes

### **Part 3: Rear Shell**
- **Filename:** `telemetry_shell_rear_v2.stl`
- **Material:** ASA
- **Print Time:** 20 hours
- **Infill:** 20% (more structural)
- **Features:**
  - Rear profile, 85 × 100 × 17 mm
  - 4× M3 mounting posts (reinforced)
  - M4 ball socket pocket (centered rear)
  - 3× ventilation slots (2–3 mm wide × 50–60 mm tall)
  - Aluminum mesh backing for vent slots
  - LED indicator window (optional)
  - Internal ribs for rigidity

### **Part 4: Battery Cradle**
- **Filename:** `telemetry_battery_cradle_v2.stl`
- **Material:** ASA
- **Print Time:** 5 hours
- **Infill:** 15% (flex in snap tabs)
- **Features:**
  - Cylindrical pocket Ø 20 × 72 mm (accept 18650 cell)
  - 2× snap-fit retention tabs (flex 1–2 mm)
  - Ejection button on front
  - 2× brass spring contact posts (top/bottom)
  - JST PH 2-pin connector receptacle (side)
  - Thermal pad pocket under CN3058 charger

---

## Mounting Strategies by Vehicle

### **2023 Hyundai Tucson — Friction Pad Base**

**What You Make:**
- Weighted wedge pad (120 × 80 × 30 mm)
- Filled with steel BBs or lead shot (~2 kg)
- Lined with 2 mm non-slip silicone rubber

**Installation:**
1. Place pad on clean flat dash shelf
2. Press display ball socket into dimple target on pad
3. Secure with 3M VHB 4910 adhesive tape (5 mm × 150 mm strip)
4. Test: Gently tug display (should not budge)

**Removal:**
- Peel display off tape (no residue remains)
- Lift pad; store under seat
- Reusable 10+ times

**Pros:** No permanent mods, looks OEM
**Cons:** Takes up dash space, can shift slightly over rough roads

---

### **2015 Subaru Legacy — Trim-Seam Wedge Clip**

**What You Make:**
- Thin wedge blade (100 × 50 × 20→2 mm taper)
- 1.5 mm flexible ASA or TPU
- Affixed with 3M VHB 5952 automotive tape to hard plastic trim

**Installation:**
1. Clean trim seam with IPA alcohol
2. Apply VHB 5952 tape to hard plastic (avoid vinyl)
3. Insert wedge into A-pillar seam; display ball socket locks onto magnetic tip
4. Wait 24 hours for tape to fully cure

**Removal:**
- Wedge pulls straight out
- Trim seam unchanged; no damage

**Pros:** Hidden when not in use, very secure for highway
**Cons:** Requires specific trim seam, complex initial setup, 24h cure time

---

## Quick-Release Interface

**Ball Socket Mount (Standard):**
- **Type:** 17 mm GoPro-style ball socket
- **Connection:** Molded into rear shell, bolted with M4 through internal bracket
- **Interchangeable:** Accepts any GoPro-compatible arm/mount
- **Load Capacity:** >10 N downward force (car vibration safe)

**Alternative: AMPS Mount (4-prong cleat)**
- More compatible with car phone holders
- Same rear bracket as ball socket (user swaps mount plate)

---

## 3D Printing Workflow

### **Quick Start (For Makerspaces)**
1. Export STL files from CAD model
2. Upload to Prusa Slicer (free software)
3. Use recommended print settings (see Part 2 Section 11.1)
4. Send to community print farm or local makerspace
5. Estimated cost: $30–60 total (all 4 parts)
6. Lead time: 1–2 weeks

### **Professional Service**
- **Shapeways (Nylon):** $60–80/unit, excellent finish
- **Prusa 3D (ASA):** $40–60/unit, quick turnaround
- **Local Print Farm:** $15–25/unit, fastest

### **Print Parameters (At-Home Prusa i3 MK3S+)**
```
Material:      ASA (Prusament ASA Select)
Nozzle Temp:   250°C
Bed Temp:      100°C
Infill:        10–20% (gyroid)
Layer Height:  0.15 mm
Supports:      Tree supports (easy removal)
Bed:           Textured PEI (for matte finish)
Time:          ~45–60 hours total (all 4 parts)
Material:      ~180 g total
```

---

## Post-Processing & Finishing

### **5-Step Finishing Workflow**
1. **Cool to 50°C** (avoid brittle breakage)
2. **Remove supports** (flush cutters, fine sanding)
3. **Sand smooth** (150→220→400 grit for OEM finish)
4. **Optional spray** (SEM Trim Black for factory-matched black)
5. **Inspect & test-fit** (verify all mounting holes engage properly)

**Result:** Professional matte-black dashboard appearance

---

## Component Sourcing (BOM)

### **Electronics**
| Part | Cost | Source |
|------|------|--------|
| Waveshare ESP32-S3-Touch-LCD-3.5 (ASIN: B0F3WS2W5R) | ~$55 | Amazon |
| EC Buying BNO085 IMU (ASIN: B0CDGZMLPP) | ~$18 | Amazon |
| LiFePO4 1500mAh 2-Pack (ASIN: B0F487TTDY) | ~$14 | Amazon |
| CN3058 Solar Charger | $8 | AliExpress |
| 5V / 2.5W Solar Panel | $15 | Amazon / AliExpress |

> ⚠️ **CRITICAL:** AXP2101 PMIC defaults to 4.2V Li-Ion charging. **DO NOT plug LiFePO4 cell into BAT/J7 connector.** Use external CN3058 charger.

**Total Electronics:** ~$110

### **Mechanical Hardware**
| Part | Cost | Source |
|------|------|--------|
| Nylon screws (M2.5, M3, M4) | $6 | Generic / Amazon |
| Brass standoffs | $3 | Amazon |
| 3M VHB tape (4910 & 5952) | $14 | Home Depot / Amazon |
| Aluminum vent mesh | $3 | Generic |
| Ball socket mount | $5 | Generic |
| JST connectors & wire | $5 | AliExpress |

**Total Hardware:** ~$36

### **3D Printing & Finishing**
- ASA filament: ~$8 (material cost)
- 3D printing service: $40–80 (all 4 parts) OR materials only if at-home
- Post-finishing (sanding, spray): ~$5

**Total Per Unit:** ~$130–180 (electronics + hardware + printing/finishing)

---

## Assembly Timeline

| Phase | Time | Notes |
|-------|------|-------|
| **Order Parts** | — | 1–2 weeks (AliExpress + Amazon) |
| **3D Print** | 45–60 hrs | Parallel to parts ordering |
| **Post-Process** | 4–6 hrs | Sanding, support removal, optional spray finish |
| **Electronics Assembly** | 2–3 hrs | Bench testing before enclosure |
| **Enclosure Assembly** | 1.5–2 hrs | Stack components, secure with screws |
| **Vehicle Installation** | 15 min | Friction pad or wedge clip mount |
| **Wi-Fi Setup** | 10 min | Configure SSID/PSK via Bluetooth provisioning |
| **First Test Drive** | 30 min | Verify data logging and Home Assistant upload |

**Total:** ~1–2 weeks from parts order to first successful trip log

---

## Testing Checklist

**Pre-Assembly (Bench):**
- [ ] Display module powers on (USB-C test)
- [ ] IMU responds to I2C (verify on serial monitor)
- [ ] Battery cell reads 3.2V nominal
- [ ] Solar charger LED illuminates with panel input
- [ ] MOSFET gate pin responds to GPIO18 signal

**Post-Assembly (Full Stack):**
- [ ] Display sits flush in bezel (no gaps)
- [ ] All screws engage threaded holes firmly
- [ ] Enclosure has no internal rattles (gently shake)
- [ ] Rear shell seals (spray water mist; check for seepage)
- [ ] Ball socket mount does not wobble

**Vehicle Installation:**
- [ ] Display mounts securely (no movement under acceleration)
- [ ] Solar panel positioned in frit band or trim seam
- [ ] Wi-Fi connects to home network
- [ ] Trip data logs to `/config/car_telemetry/trips/` on Home Assistant
- [ ] Mobile app notification fires on trip completion

---

## CAD Model Delivery

**Files Included:**
```
📦 telemetry_enclosure_v2/
├── 🔵 ENCLOSURE_DESIGN_PART1.md (specs, dimensions, assembly)
├── 🔵 ENCLOSURE_DESIGN_PART2.md (CAD details, printing, BOM)
├── 📄 CAD/
│   ├── telemetry_complete_assembly_v2.f3d (Fusion 360 source)
│   ├── telemetry_bezel_round_v2.step
│   ├── telemetry_spacer_middle_v2.step
│   ├── telemetry_shell_rear_v2.step
│   └── telemetry_battery_cradle_v2.step
├── 📦 STL/ (ready for 3D printing)
│   ├── bezel_round.stl
│   ├── spacer_middle.stl
│   ├── shell_rear.stl
│   └── battery_cradle.stl
├── 📋 ASSEMBLY_INSTRUCTIONS.md (step-by-step)
├── 🛠️ components_bom.xlsx (parts list + sourcing)
└── 📸 reference_photos/ (optional)
    └── [photos of assembled unit if available]
```

---

## Design Philosophy Summary

✅ **Professional Appearance:** Matte black ASA housing matches OEM dash plastics  
✅ **Modular & Reusable:** Quick-release ball socket for easy car swaps  
✅ **Passive Thermal:** Ventilation slots + convection = no active cooling needed  
✅ **Compact & Lightweight:** 150 g total; fits palm-sized dashboard space  
✅ **Cost-Effective:** ~$130–180 per unit (materials + printing)  
✅ **Printable at Home:** Standard FDM 3D printer (Prusa i3 MK3S+, etc.)  
✅ **Expandable:** Future versions can add rotary encoder, speaker, etc.  

---

## Next Steps

1. **Review Design Documents:** Read both ENCLOSURE_DESIGN parts
2. **Obtain CAD Files:** Download STEP/STL from GitHub or CAD repository
3. **Prepare for Printing:**
   - Choose online service (Shapeways, Prusa) OR arrange local makerspace access
   - Upload STL files with recommended print settings
   - Confirm lead time & cost
4. **Source Electronics & Hardware:**
   - Order from BOM (1–2 week lead time)
   - Test electronics on bench before assembly
5. **Assemble & Test:**
   - Follow step-by-step assembly instructions
   - Bench-test all systems before vehicle installation
   - Verify Home Assistant data upload
6. **Install in Vehicle:**
   - Mount friction pad (Tucson) or wedge clip (Legacy)
   - Route solar panel + cable
   - Configure Wi-Fi & webhook on ESP32-S3
7. **Enjoy Real-Time Telemetry!** 🚗📊

---

## Questions?

Refer back to:
- **Part 1** for mechanical/thermal details
- **Part 2** for CAD specifications & printing parameters
- **Firmware Documentation** (FIRMWARE_ARCHITECTURE.md) for electrical system
- **Home Assistant Integration** (HOMEASSISTANT_INTEGRATION.md) for software backend

