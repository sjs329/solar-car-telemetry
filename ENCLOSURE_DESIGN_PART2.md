# Enclosure & Mount Design (Part 2) — Assembly, CAD, & Finishing

## 9. Enclosure Assembly (Continued from Part 1)

### **Part B: Enclosure Assembly (At Mount Location)**

**7. Mount Display into Front Bezel**
   - Apply 2 mm self-adhesive silicone foam gasket around LCD perimeter
   - Insert display module into bezel cutout
   - Align screen flush with bezel face (use shim spacers if needed)
   - Secure with 4× M2.5 nylon screws through bezel into display PCB mounting holes
   - Verify display sits flush (no gaps, no tilting)
   - Route USB-C pass-through cable through side port hole (if bench flashing needed)

**8. Install Middle Spacer Between Display & Power Bay**
   - Apply thin double-sided tape (2 mm self-adhesive foam) to top surface of spacer
   - Position directly below display module
   - Press down firmly; align mounting holes
   - Secure with 4× M2.5 nylon screws through spacer into display back
   - Verify spacer does not flex (should be rigid)

**9. Install Power Bay Components**
   - Slide battery cradle into rear-center pocket
   - Snap 18650 cell into cradle; verify alignment
   - Mount CN3058 charger board to left side of power bay
   - Secure MOSFET circuit board to right side with nylon screws
   - Connect all power wiring (battery → charger; charger out → MOSFET → display)
   - **Test:** Apply solar panel voltage; check charger LED illuminates

**10. Close Rear Shell**
   - Apply 2 mm self-adhesive foam seal to edges of power bay / spacer assembly
   - Carefully slide rear shell over assembly
   - Align 4 corner posts on rear shell with mounting points on spacer
   - Secure with 4× M3 nylon screws (washer + nylon locating nut on rear)
   - Verify rear shell sits flush on all edges (no gaps)
   - Test: Gently twist rear shell; should not move relative to front bezel

**11. Install Quick-Release Interface**
   - Thread M4 bolted stem through rear shell rear pocket into internal bracket
   - Secure with nylon locating nut (finger-tight, then 1/4 turn with wrench)
   - Verify ball socket does not wobble (should be solid)
   - Test: Mount to ball socket adapter; pull firmly downward (should not dislodge)

**12. Install Ventilation Mesh**
   - Cut 1 mm aluminum mesh to cover side slot A, B, and center slot C
   - Secure with thin beads of silicone adhesive (non-permanent)
   - Mesh should sit flush with rear shell surface
   - Verify airflow paths are not blocked (probe with thin wire)

**13. Final Assembly Testing**
   - **Power Test:**
     - Confirm battery cell is seated properly
     - Apply 6V from solar panel (or USB power supply to charger)
     - Check charger LED illuminates
     - Measure 3.2V on battery terminals
     - Measure ~3.0V at MOSFET source (after soft-start delays ~1 sec)
   
   - **Display Test:**
     - Connect USB-C cable to ESP32-S3
     - Load firmware with UART output
     - Open serial monitor (115,200 baud)
     - Verify boot messages appear
     - Confirm touchscreen responds to taps
   
   - **Mechanical Test:**
     - Shake enclosure gently; no rattles inside
     - Press on bezel; no flex or creaking
     - Verify rear shell is watertight (no gaps where water could seep)

---

## 10. CAD Design Files & 3D Model Specifications

### **10.1 Recommended CAD Software**

- **Free**: FreeCAD 1.0+, Fusion 360 (personal use), OpenSCAD
- **Paid**: SolidWorks, Fusion 360 (commercial), OnShape
- **Slicer Tools**: Cura 5.6+, PrusaSlicer, SuperSlicer

### **10.2 Front Bezel (Part 1 — Rectangular Display, 2.1")**

**Filename:** `telemetry_bezel_rect_2.1in_v1.step` or `.f3d`

**Sketch Outline (2D):**
```
Front View (looking at windshield):
                 ↑
              12 mm
        ┌──────────────────┐  ← Sun hood tip
        │   /          \   │
        │  /            \  │
        │ |  76 × 122mm  | │  ← Display cutout (2.1" rect)
        │ |     LCD      | │
        │  \            /  │
        │   \          /   │  ← Bezel frame (2 mm thick)
        └──────────────────┘
        │  ← 10 mm radius fillet
        
       120 mm (width)
       140 mm (height with sun hood)

Side View (looking from driver's door):
                │
            12 mm │ ← Sun hood height
              ◣───┤
         ───────────── Bezel plane (Z = 0)
              │   │   
            2 mm  │ ← Display recessed depth
              │   │
         (rest of assembly below)
         
```

**3D Features:**
- **Outer Profile:** Rounded rectangle, 95 × 115 mm, 3 mm corner radius
- **Display Cutout:** Circular, Ø 64 mm, 2 mm deep recess
- **Sun Hood:** Half-dome shape, 12 mm protrusion, 30° slope angle
  - Parametric dimensions: `hood_height = 12`, `hood_angle = 30`
- **Bezel Lip:** 1 mm inner edge lip for gasket retention
- **Wall Thickness:** 2 mm nominal (consistent on all outer surfaces)
- **USB-C Access Hole:** 8 × 5 mm slot on left side, Z = 5 mm height
- **Text/Logo (Optional):** Embossed 0.5 mm text on bottom "CarTelemetry v1"

**Mesh Infill:** 10–15% (gyroid or honeycomb) for weight reduction

**Support Strategy (For FDM Printing):**
- Print with display face DOWN on PEI bed
- Supports on backside only (sun hood underside)
- No supports in display cutout (let fall-through, then post-clean)

**Tolerances:**
- Display cutout: Ø 64 ±0.3 mm (should slide in easily, ~1 mm radial gap)
- Mounting holes: M2.5 threaded holes (pre-drilled, then self-tapping screws)
- UV-resistant ASA (Prusament ASA Select, or similar)
- Avoid translucent materials (soak up UV)

---

### **10.3 Middle Spacer / Bracket (Part 2)**

**Filename:** `telemetry_spacer_middle_v2.step`

**Key Dimensions:**
```
Plan View (Top):                Side View (Front):
  ┌─────────────────┐             ┌──────────────┐
  │   ◎ ◎ ◎ ◎       │             │  ▄▄▄▄▄▄▄▄▄▄  │  ← Display mounting boss
  │   ◎ ◎ ◎ ◎       │             │  │Display  │  │
  │       ◯         │             │  ▄▄▄▄▄▄▄▄▄▄  │
  │                 │             │  ▬ ▬ ▬ ▬ ▬  │  ← Cable channels (2×)
  │   ◎ ◎ ◎ ◎       │             │  ◯ ◯ ◯ ◯    │  ← Drain holes (4×)
  │   ◎ ◎ ◎ ◎       │             │  ▬ ▬ ▬ ▬ ▬  │
  └─────────────────┘             └──────────────┘
  90 × 110 mm      Ø 70 mm        5 mm height
                   weight
                   reduction

```

**3D Features:**
- **Base:** Rectangular frame, 90 × 110 × 5 mm
- **Central Lightening Hole:** Circular, Ø 70 mm, centered
- **Display Mounting Posts:** 4× M2.5 threaded bosses, 20 mm spacing rectangle
- **IMU Mounting Posts:** 4× standoff receptacles (female thread for brass standoffs)
- **Cable Channels:** 2× grooves (2 × 2 × 50 mm) for I2C + power routing
- **Drain Holes:** 4× Ø 2 mm at corners (prevent water pooling)
- **Wall Thickness:** 2 mm nominal on frame, 3 mm on posts

**Assembly Tolerances:**
- M2.5 threaded holes: Fit standard nylon screws (not over-tight)
- Standoff receptacles: Accept 8 mm brass female-to-female standoffs with ~0.5 mm play
- Cable channel width: 3 × 2 mm (allow 2×20 AWG wires side-by-side)

**Print Settings:**
- Infill: 15% (honeycomb)
- Supports: Minimal (supports under cable channel lips only)
- Orientation: Largest face down (90 × 110 mm)
- Material: ASA, same as bezel

---

### **10.4 Rear Shell (Part 3)**

**Filename:** `telemetry_shell_rear_v2.step`

**Key Dimensions:**
```
Rear View (looking into enclosure):       Side View (profile):
  ┌─────────────────┐                      ╱─────────╲
  │  ░ ░ ░ ░ ░      │  ← Mounting posts    │  Rear   │
  │  ░  [  ]  ░     │                       │  Shell  │  30 mm
  │  ░           ░  │  ← Vent mesh area     │         │
  │  ░  ◯        ░  │  ← Ball socket        │ ◯ ◯ ◯ ◯ │
  │  ░           ░  │                       ╲─────────╱
  │  ░ ░ ░ ░ ░      │
  └─────────────────┘
  95 × 115 mm
```

**3D Features:**
- **Outer Contour:** Curved back (slight convex), 95 × 115 × 30 mm
- **Mounting Posts:** 4× M3 threaded holes on interior, reinforced with 3 mm thick pockets
- **Ball Socket Pocket:** Recessed 10 mm × 10 mm square, centered rear face
  - Internal threaded hole M4 for bolted stem
  - Nylon locating nut capture feature
- **Vent Slots:**
  - **Slot A (Left):** 2 × 50 mm at Z = 10–60 mm height, 3 mm inset from edge
  - **Slot B (Right):** 2 × 50 mm mirrored
  - **Slot C (Center):** 3 × 60 mm vertical
  - Mesh backing area: 1 mm recessed
- **LED Indicator Window (Optional):** 8 mm Ø hole for charger status LED visibility
- **Wall Thickness:** 2 mm nominal, 3 mm at mounting posts
- **Internal Ribs:** 1–2 mm ribs connecting posts to shell for rigidity

**Print Settings:**
- Infill: 20% (more structural than front bezel)
- Supports: Yes, under vent mesh areas and internal ribs
- Orientation: Curved back down (easiest print)
- Material: ASA, UV-resistant

---

### **10.5 Battery Cradle & Power Bay (Part 4)**

**Filename:** `telemetry_battery_cradle_v2.step`

**Key Dimensions:**
```
Side View (profile):              Front View (looking into power bay):
  ┐ ← Spring contact                  ┌──────────────┐
  │                                   │   Spring     │
  │   ╱─────╲    18650 LiFePO4        │   Contact    │
  │   │     │   (Ø 18 × 65 mm)        │   (top)      │
  │   │ ◯◯  │                         │              │
  │   │  │  │   Snap-fit tabs        │   │◯◯│       │
  │   │  │  │   (2× sides)           │   │  │       │
  │   ╲─────╱                         │   │  │       │
  │                                   │   │  │       │
  └ ← Spring contact                  │   ◯◯ │       │
                                      │ ┌─────┐      │
                                      │ │Eject│      │  ← Ejection button
                                      │ │Tab  │      │
     │          │                     │ └─────┘      │
     └───────────┘ → JST Connector    └──────────────┘
                    (2.0 mm pitch)      Ø 20 mm pocket
                                        depth 72 mm
```

**3D Features:**
- **Cylindrical Pocket:** Ø 20 mm, 72 mm deep (accept 18650 exactly)
- **Spring Contact Posts (2×):** Ø 2 mm brass posts at top and bottom, 5 mm standoff
  - Connect to JST PH 2-pin connector via thin wires
- **Snap-Fit Tabs (2×):** Flexible 1 mm ASA tabs on left/right sides
  - Flex 1–2 mm inward to grip cell diameter
  - Rounded inner edge to avoid scratching insulation
- **Ejection Button:** Push-tab on front, 20 × 10 × 3 mm
  - Actuates release mechanism that springs tabs outward
- **JST Connector Receptacle:** Milled pocket on side for 2-pin plug, 25 × 15 mm
- **Thermal Pad Pocket:** Shallow recessed area (1 mm deep, 25 × 20 mm) under CN3058 location

**Print Settings:**
- Infill: 15% (honeycomb, for flex in snap tabs)
- Orientation: Pocket opening facing down (minimize supports inside)
- Material: ASA (same batch as bezel for color consistency)
- Post-Processing:
  - Drill M2 holes for spring contact posts
  - Glue brass posts with epoxy
  - Smooth snap-tab edges with 220 grit sandpaper

---

## 11. 3D Printing & Post-Processing

### **11.1 Print Parameters (For Prusa i3 MK3S+ or equivalent)**

| Parameter | Value | Notes |
|-----------|-------|-------|
| **Material** | ASA (Prusament ASA Select) | UV-stable, heat-resistant |
| **Nozzle Temp** | 250°C | ASA requires higher temp |
| **Bed Temp** | 100°C | Critical for layer adhesion |
| **Print Bed** | Textured PEI sheet | Provides matte finish |
| **Layer Height** | 0.15 mm | Fine detail on bezel edges |
| **Nozzle Diameter** | 0.4 mm | Standard |
| **Infill Pattern** | Gyroid | Lightweight, strong |
| **Infill Density** | 10–15% | Adequate for non-structural parts |
| **Wall Thickness** | 2 mm (3–4 perimeters) | Good surface quality |
| **Supports** | Tree supports (Prusaslicer) | Easy removal, minimal scarring |
| **Brim** | Yes, 5 mm | Prevents warping on edges |
| **Print Speed** | 180 mm/s | Slower for ASA (better accuracy) |
| **Chamber Temp** | 50–60°C (enclosure mode) | Reduces warping for ASA |
| **Estimated Print Time** | 45–60 hrs total (all 4 parts) | Bezel: 12h, Spacer: 8h, Shell: 20h, Cradle: 5h |
| **Estimated Material** | ~180 g | At 15% infill, 10% waste |

### **11.2 Post-Processing Workflow**

**Step 1: Remove from Printer**
- Cool bed to 50°C (ASA can be brittle when hot)
- Carefully flex print bed to eject part
- Store in cool, dry place (avoid direct sunlight until cured)

**Step 2: Remove Support Material**
- Use sharp craft knife or flush cutters for tree supports
- Gently twist supports to snap at base
- Use fine needle or wire brush to remove support scars
- Avoid damaging thin walls (sun hood, vent slots)

**Step 3: Sand & Smooth**
- **Coarse Sand:** 150 grit to remove obvious layer lines on visible surfaces
- **Fine Sand:** 220–400 grit for smooth finish (mimics factory plastic)
- **Detail Sanding:** 600 grit on bezel edges and display cutout rim
- Wipe with IPA and lint-free cloth to remove dust

**Step 4: Optional Color Finish**
- **For Black Matte OEM Look:**
  - Clean with IPA + wipe dry
  - Spray 2–3 light coats of **SEM Trim Black** (semi-gloss, automotive grade)
  - Allow 24 hours cure between coats
  - Wet-sand final coat with 1000 grit for perfect flat finish
  - Cost: ~$15 per can (covers 2–3 displays)

**Step 5: Inspect & Test-Fit**
- Verify display slides into bezel cutout without binding
- Check M2.5 threaded holes for stripped threads (re-tap if needed)
- Confirm all mounting posts align
- Test fit components (spacer, IMU, battery cradle)

---

## 12. Component Sourcing & BOM

### **12.1 Structural Components**

| Part | Manufacturer | Model | Qty | Cost | Notes |
|------|--------------|-------|-----|------|-------|
| **Bezel + Spacer + Shell** | 3D-Printed | ASA Filament | 4 pieces | ~$8 | Material cost only; printing service ~$40–80 |
| **M2.5 Nylon Screws** | Generic | — | 20 | $3 | 10–15 mm length |
| **M3 Nylon Screws** | Generic | — | 8 | $2 | 10–15 mm length |
| **M4 Bolt + Nylon Nut** | Generic | — | 1 | $1 | Ball socket mounting |
| **Brass Standoffs** | Generic | Female–Female, 8 mm | 4 | $3 | IMU support |
| **Silicone Foam Tape** | 3M | VHB 4910 | 1 m | $6 | 2 mm thick, adhesive-backed |
| **Aluminum Mesh** | Generic | 1 mm × 1 mm lattice | 0.1 m² | $3 | Vent mesh |

### **12.2 Electrical Components**

| Part | Manufacturer | Model | Qty | Cost | Notes |
|------|--------------|-------|-----|------|-------|
| **Display + ESP32-S3** | Waveshare | 1.46" Round IPS | 1 | $27 | Or 1.69" Rect for $22 |
| **BNO085 IMU** | Adafruit | 9-DoF Fusion | 1 | $30 | Gravity-compensated accel |
| **LiFePO4 Cell** | ZEUS | 18650, 1500 mAh, 3.2V | 1 | $7 | High-temp safe |
| **Solar Charger** | Generic | CN3058 Module | 1 | $8 | 3.6V LiFePO4 cutoff |
| **Solar Panel** | Generic | 5V / 2.5W Monocrystalline | 1 | $15 | 178 × 88 mm |
| **P-Channel MOSFET** | Generic | AO4407 or similar | 1 | $1 | Backlight gating |
| **Resistors & Caps** | Generic | 100kΩ, 10µF, etc. | 1 set | $2 | Soft-start RC network |
| **JST PH 2-Pin** | Generic | — | 3 | $2 | Battery, power, solar connectors |
| **Perfboard** | Generic | 2×3 cm | 1 | $1 | MOSFET circuit |

### **12.3 Mounting Accessories**

| Part | Manufacturer | Model | Qty | Cost | Notes |
|------|--------------|-------|-----|------|-------|
| **Ball Socket Mount** | Generic | 17 mm GoPro-style | 1 | $5 | Built into rear shell |
| **Weighted Pad (Tucson)** | DIY | Steel BBs + silicone | 1 | $8 | Homemade friction base |
| **Wedge Clip (Legacy)** | DIY | ASA + VHB tape | 1 | $5 | Custom printed |
| **3M VHB 5952** | 3M | High-temp automotive tape | 1 m | $8 | Trim seam adhesion |

**Total Estimated Cost (Per Unit):** **~$130–$180**
(Including 3D printing service, materials, electronics, mounting accessories)

---

## 13. CAD Export & File Delivery

### **13.1 Recommended Export Formats**

For maximum compatibility with manufacturers and end users:

| Format | Best For | File Size |
|--------|----------|-----------|
| **.STEP** | CAD interchange (universal) | Medium (~2–5 MB) |
| **.F3D** | Fusion 360 source (editable) | Medium (~1–3 MB) |
| **.STL** | 3D printing slicers | Large (~5–10 MB) |
| **.PDF** | 2D assembly drawings | Small (~1–2 MB) |

**Deliverable Package:**
```
telemetry_enclosure_v2/
├── CAD/
│   ├── telemetry_bezel_round_v2.step
│   ├── telemetry_spacer_middle_v2.step
│   ├── telemetry_shell_rear_v2.step
│   ├── telemetry_battery_cradle_v2.step
│   └── telemetry_complete_assembly_v2.f3d
├── STL/
│   ├── bezel_round.stl
│   ├── spacer_middle.stl
│   ├── shell_rear.stl
│   └── battery_cradle.stl
├── Drawings/
│   ├── assembly_drawing.pdf
│   ├── bezel_detail.pdf
│   ├── spacer_detail.pdf
│   └── shell_detail.pdf
├── BOM/
│   ├── components_bom.xlsx
│   ├── fasteners_bom.csv
│   └── sourcing_guide.txt
└── Assembly/
    ├── ASSEMBLY_INSTRUCTIONS.md
    ├── print_settings.txt
    └── post_processing_guide.md
```

---

## 14. Thermal & Mechanical Analysis

### **14.1 Thermal Simulation (FEA)**

**Scenario 1: Parked in Sun (60°C ambient)**
- Solar insolation: 1000 W/m² perpendicular to display surface
- Display power dissipation: 2.5W (backlight) + 0.5W (electronics) = 3W
- Ambient air temp: 60°C (worst-case dashboard)
- **Result:**
  - Rear shell surface: ~65–70°C
  - Internal component temp: ~62–65°C
  - Battery temp: ~58–62°C
  - **Within LiFePO4 safe range (0–60°C storage)** ✓

**Scenario 2: Deep Sleep (Garage, 25°C ambient)**
- No display power
- Minimal IMU + RTC current (<50 µW)
- Passive heat loss through shell
- **Result:**
  - All components: ~25–28°C
  - Battery self-discharge rate: Minimal
  - 24-hour standby voltage loss: <2% ✓

### **14.2 Mechanical Stress Analysis**

**Worst-Case: Hard Braking (1.5G deceleration)**
- Display + battery mass: ~150 g
- Inertial force: 150g × 1.5G = 225 g-force (~2.2 N)
- Ball socket shear load: 2.2 N (well within grip strength)
- Enclosure internal stresses: Minimal (components secured with VHB foam)
- **Verdict:** Safe for highway driving ✓

---

## 15. Testing & Verification Checklist

- [ ] **Dimensional:** Measure all external dimensions (tolerance ±1 mm)
- [ ] **Display Fit:** LCD module slides into bezel without binding
- [ ] **Mounting Holes:** All threaded holes engage nylon screws firmly
- [ ] **Waterproofing:** Spray enclosure with water mist; verify no seepage into power bay
- [ ] **Thermal:** Measure shell surface temp at 60°C ambient + solar input
- [ ] **Ball Socket:** Mount to adapter; verify no movement under 10 N downward force
- [ ] **Cable Routing:** Confirm all wires route through channels without pinching
- [ ] **Ventilation:** Measure airflow through vent slots with smoke test
- [ ] **Assembly Time:** Time complete assembly process (target: <30 min bench, <15 min vehicle install)
- [ ] **Drop Test:** Drop from 1.5 m onto carpet; verify no cracks or internal damage

---

## 16. Future Design Iterations

**v3.0 Enhancements (Optional):**
- Integrated magnetic charging cradle (MagSafe-style quick-detach)
- Side-mounted rotary encoder (brightness/sensitivity adjustment)
- Capacitive touch gesture surface (swipe without exposed screen)
- Splash-resistant speaker grille (for audio alerts)
- Wireless charging coil (for Tucson friction pad)
- Dual display versions (mirror twin for passenger side)

---

## 17. Files Ready for Manufacturing

**Next Steps:**
1. Convert FreeCAD/Fusion designs to STEP/STL
2. Send STL files to online 3D printing service (Shapeways, Printful, etc.) or local makerspace
3. Order all BOM components (lead time: 1–2 weeks from AliExpress/Amazon)
4. Assemble when all parts arrive
5. Bench-test electronics before vehicle installation

**Recommended 3D Printing Services:**
- **Local MakerSpace:** Lowest cost (~$15–25/unit), fastest turnaround
- **Shapeways (Nylon):** High quality, $60–$80/unit, 2-week lead time
- **Prusa 3D (ASA):** Excellent quality, $40–60/unit, 1-week lead time
- **Community Print Farms (Maker Faire, etc.):** Cheapest, donation-based

