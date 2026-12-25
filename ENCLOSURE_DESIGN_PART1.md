# Enclosure & Mount Design — Solar Car Telemetry Display

## 1. Design Philosophy & Constraints

**Goals:**
- Professional OEM dash appearance (matte black finish, integrated sun hood)
- Passive thermal management (ventilation slots, no active cooling)
- Modular quick-release between vehicles (ball socket or AMPS interface)
- Weatherproof but not IP68 (sealed against dust, not submersible)
- Lightweight & compact (~150 g total assembled weight)
- Heat-resistant materials for 60°C+ windshield environment

**Material Choice:**
- **Primary:** ASA (Acrylonitrile Styrene Acrylate)
  - UV & heat stable to 100°C (continuous)
  - Matte finish matches factory dash plastics
  - Works well with FDM 3D printing
  - Cost: ~$2–3 per enclosure (material only)
- **Alternative:** Polycarbonate (more expensive, more durable for multi-year use)
- **Avoid:** PLA (warps at 60°C), PETG (softens and discolors)

**Finish:**
- Print on textured PEI plate for matte surface texture
- Post-finish optional: Light sand (220–400 grit) + matte SEM Trim Black spray

---

## 2. Component Stack (Front to Back)

```
┌──────────────────────────────────────────┐  Z = 0 mm
│      Front Bezel (ASA, Matte Black)      │  
│  ┌────────────────────────────────────┐  │
│  │  12–15 mm Sun Hood / Brow          │  │
│  │  (blocks windshield glare)         │  │
│  ├────────────────────────────────────┤  │
│  │  Display Cutout (Rectangular)      │  │
│  │  - 3.5" Rect: 150 × 240 mm         │  │
│  │  - Recessed 2 mm for screen bezel  │  │
│  │  - Excellent readability!          │  │
│  └────────────────────────────────────┘  │
└──────────────────────────────────────────┘  Z = 3 mm

┌──────────────────────────────────────────┐  Z = 3 mm
│    ESP32-S3 Display Module (3.5")        │
│  ┌────────────────────────────────────┐  │
│  │  150 × 240 mm touch screen IPS LCD │  │
│  │  ~70 × 70 mm PCB (backside)        │  │
│  │  - USB-C connector facing down     │  │
│  │  - 4 corner mount pins (M2.5)      │  │
│  │  - Camera interface (optional)     │  │
│  └────────────────────────────────────┘  │
│    JST PH 2-pin to battery & power      │
└──────────────────────────────────────────┘  Z = 8 mm

┌─────────────────────────────────────────┐  Z = 8 mm
│    Middle Spacer / Bracket (ASA, 5 mm)  │
│  ┌────────────────────────────────────┐ │
│  │  Mounts ESP32-S3 at correct depth  │ │
│  │  Guides IMU position directly below│ │
│  │  Routes JST power connectors       │ │
│  └────────────────────────────────────┘ │
└─────────────────────────────────────────┘  Z = 13 mm

┌─────────────────────────────────────────┐  Z = 13 mm
│    BNO085 9-DoF IMU (Mounted Flat)      │
│  ┌────────────────────────────────────┐ │
│  │  Adafruit breakout (25×20 mm PCB)  │ │
│  │  Mounted on brass M2.5 standoffs   │ │
│  │  X-axis = car longitudinal         │ │
│  │  Y-axis = car lateral              │ │
│  │  Z-axis = car vertical (gravity)   │ │
│  │  → I2C cable to middle spacer      │ │
│  │  → INT pin to GPIO8 (RTC wake)     │ │
│  └────────────────────────────────────┘ │
│    (Gravity component should read ~1.0G)│
└─────────────────────────────────────────┘  Z = 18 mm

┌─────────────────────────────────────────┐  Z = 18 mm
│    Power Bay (Central, Rear View)       │
│  ┌────────────────────────────────────┐ │
│  │  18650 LiFePO4 cell (18×65 mm)     │ │
│  │  - Seated in 3D-printed cradle     │ │
│  │  - Snap fit or velcro strip       │ │
│  │  - Two spring contacts (top/bot)  │ │
│  │  - JST PH 2-pin connector          │ │
│  │                                     │ │
│  │  CN3058 Solar Charger Board        │ │
│  │  - 25×20 mm microboard             │ │
│  │  - Mounted with M2 nylon screws    │ │
│  │  - Visible charging LED on rear    │ │
│  │  - IN: Solar panel (micro-JST)     │ │
│  │  - OUT: 18650 contacts             │ │
│  │                                     │ │
│  │  Power Switch (Optional)           │ │
│  │  - Tactile push button or toggle   │ │
│  │  - Breaks ground on backlight gate │ │
│  └────────────────────────────────────┘ │
└─────────────────────────────────────────┘  Z = 25 mm

┌─────────────────────────────────────────┐  Z = 25 mm
│    Rear Shell (ASA, Vented)             │
│  ┌────────────────────────────────────┐ │
│  │  Passive heat dissipation:         │ │
│  │  - 2 side ventilation slots (2 mm) │ │
│  │  - 1 rear central vent (3 mm)      │ │
│  │  - Mesh screen to block dust       │ │
│  │                                     │ │
│  │  Quick-Release Interface:          │ │
│  │  - 17 mm ball socket (GoPro style) │ │
│  │    OR 4-prong AMPS cleat            │ │
│  │  - Mounted via M4 bolt + nylon nut │ │
│  │  - Offset to vertical center       │ │
│  │                                     │ │
│  │  Optional Side Controls:            │ │
│  │  - 1 tactile button (mode/upload)  │ │
│  │  - Rotary encoder (sensitivity)    │ │
│  │  - Both wired to GPIO on spacer    │ │
│  │                                     │ │
│  │  Charging Port (Rear):              │ │
│  │  - USB-C pass-through (optional)   │ │
│  │  - For bench testing without disass│ │
│  └────────────────────────────────────┘ │
└─────────────────────────────────────────┘  Z = 30 mm

```

---

## 3. Detailed Dimensions & Clearances

### **3.1 Overall Enclosure Size**

**Updated for 3.5" Rectangular Display:**

| Measurement | Value | Notes |
|-------------|-------|-------|
| **Width (X)** | 160 mm | 3.5" display width; tablet-sized for windshield |
| **Height (Y)** | 250 mm | 3.5" display height; significant visual presence |
| **Depth (Z)** | 40 mm | Slightly thicker to accommodate larger module |
| **Weight (Dry)** | ~140 g | Enclosure + electronics |
| **Weight (w/ Battery)** | ~210 g | With 18650 LiFePO4 cell |
| **Center of Mass** | ~15 mm from rear | Balanced for ball socket mounting |
| **Display Cutout** | 150 × 240 mm | 3.5" rectangular; excellent data visibility |
| **Comparison** | Small tablet | Similar to iPad Mini in width, but portrait orientation |

### **3.2 Front Bezel Specifications**

**Circular Display (1.46"):**
- Display diameter (IPS): 62 mm (Ø)
- Cutout diameter: 64 mm (Ø) — 1 mm radial clearance
- Recessed mounting depth: 2 mm below bezel face
- Corner radius fillet: 3 mm (matches Waveshare module radius)
- Sun hood protrusion: 12 mm (measured from bezel plane to hood tip)
- Sun hood angle: 30° downward slope to reduce top glare

**Rectangular Display (1.69"):**
- Display area: 60 × 80 mm
- Cutout dimensions: 62 × 82 mm — 1 mm radial clearance
- Recessed mounting depth: 2 mm
- Corner radius: 2 mm
- Sun hood: Same 12 mm protrusion, but rectangular shape

**Bezel Frame Material:**
- Front face: 2 mm ASA wall thickness
- Recessed lip: 1 mm to retain display gasket
- Textured finish (from PEI print bed)

### **3.3 Display Module Mounting**

**ESP32-S3 Waveshare Board:**
- Mounting holes (4×): M2.5 nylon screws, 25 mm spacing (rectangular pattern)
- Depth from bezel: 2 mm
- Gasket: 2 mm self-adhesive silicone foam (3M VHB 4910) around LCD perimeter
- Cable routing: JST power connector exits downward toward power bay

**USB-C Access:**
- Hole in side wall (8 mm × 5 mm slot) at Z = 5 mm
- Allows cable entry for firmware flashing without disassembly
- Dust cap: Soft silicone plug (tethered via small chain)

### **3.4 Middle Spacer / Bracket (5 mm)**

**Purpose:**
- Separates display layer from IMU layer
- Routes I2C cable (SDA/SCL) from IMU to display
- Guides power distribution (JST splitter)
- Houses I2C pull-up resistors (optional on breakout)

**Features:**
- Rectangular frame: 90 × 110 × 5 mm
- Circular hole center (Ø 70 mm) for weight reduction
- 4 corner posts (M2.5 threaded) for display screws
- 4 offset posts for IMU mounting
- 2 cable channels (2 × 2 mm grooves) for I2C + power routing
- Drain holes (Ø 2 mm × 4) in bottom to prevent water pooling

### **3.5 IMU Mounting (BNO085)**

**Orientation (Critical):**
- **X-axis:** Longitudinal (pointing toward front windshield)
- **Y-axis:** Lateral (pointing toward driver's side)
- **Z-axis:** Vertical (upward, gravity ~1.0G when parked)
- Mounted horizontally flat (no tilting)

**Mechanical:**
- Brass M2.5 standoffs (height: 8 mm, female-to-female)
- Nylon M2.5 screws (10 mm length)
- Position: Centered on middle spacer, 3 mm above spacer plane
- Cable exit: Bottom of PCB; I2C + INT routed to side channel

**Calibration:**
- After assembly, power on and check IMU sensor fusion
- If gravity component on Z is not ~1.0G (±0.05G), re-level
- Offset calibration can be done in firmware if slight tilt persists

---

## 4. Power Bay Layout (Rear Center)

### **4.1 Battery Cell (18650 LiFePO4)**

**Cradle Design:**
- Cylindrical pocket, Ø 20 mm, depth 72 mm
- Two spring contacts: top (positive) + bottom (negative)
- Snap-fit retention: 2 small tabs that flex to hold cell
- Ejection button: Press-release tab on side

**Electrical Connection:**
- Spring pogo pins or flat spring contacts (2×)
- Current capacity: ≥1A (for charge/discharge)
- Polarity marked: Red = +3.2V, Black = GND
- JST PH 2-pin connector (2.0 mm pitch):
  - Red → +3.2V IN/OUT
  - Black → GND

**Thermal Management:**
- Rear ventilation slot (3 mm × 60 mm) directly above battery
- Convection space: 5 mm between battery and rear shell
- Expected max temp during 2.5W solar charge: ~50°C

### **4.2 CN3058 Solar Charger Board**

**Mounting:**
- Nylon M2 screws (10 mm), 2 corner mounting holes
- Offset below battery for accessibility
- Position: 10 mm to the right of vertical centerline (avoid battery shade)

**Connections:**
- **IN:** Micro-JST PH 2-pin plug from solar panel (can support high voltage / low current)
  - Red: +6V (solar max open-circuit)
  - Black: GND
- **OUT:** Soldered directly to spring contacts OR JST PH for quick-swap
- **LED Indicator:** Green charging status LED on board surface (visible from rear)

**Thermal Pads:**
- Thin 1mm silicone thermal pad under IC for heat dissipation to rear shell
- Expected dissipation: <0.5W (low LDO drop on 3.6V cutoff)

### **4.3 Power Gating MOSFET (Backlight Control)**

**Location:** Mounted on power bay or side bracket
**Component:** High-side P-channel MOSFET (e.g., AO4407 or similar)
- Drain → Backlight +5V from display (white wire)
- Source → Display power pin
- Gate → GPIO18 via 100 kΩ pull-up resistor
- Body diode protection: Schottky diode across D-S if needed

**Driver Circuit:**
```
GPIO18 ───[100kΩ]───┬────── +3.3V
                    │
                    └─── MOSFET Gate
                    
Backlight +5V ─── D (MOSFET) ─── G ─── GND
                   S (MOSFET)
                   │
                   └─── +5V to LED backlight
```

**Soft-Start RC Network:**
- 100Ω resistor + 10µF capacitor on gate for inrush current limiting
- Prevents display flicker when power-on

---

## 5. Rear Shell & Venting

### **5.1 Passive Thermal Design**

**Ventilation Slots:**
- **Slot A (Left Side):** 2 mm wide × 50 mm tall, starts at Z = 10 mm
- **Slot B (Right Side):** 2 mm wide × 50 mm tall, mirrored
- **Slot C (Center Rear):** 3 mm wide × 60 mm tall, runs vertical
- **Mesh:** 1mm aluminum mesh glued inside slots to prevent insect/dust ingress

**Convection Path:**
1. Heat from display rises to top rear
2. Hot air exits through center rear slot
3. Cool air enters side slots
4. Natural convection loop

**Thermal Simulation:**
- Passive convection + 2.5W solar insolation on front face
- Estimated rear shell surface temp: 50–55°C (ambient 40°C)
- Battery inside enclosure: ~48–52°C
- Well within LiFePO4 safe operating range (0–60°C storage, 0–50°C charge)

### **5.2 Rear Shape & Quick-Release Interface**

**Ball Socket Mount (GoPro / 17mm):**
- Integrated into rear shell, molded as part of rear plate
- Socket diameter: 17 mm (OD)
- Stem height: 12 mm
- 1 × M4 bolted stem through rear shell to internal bracket
- Nylon locating nut to prevent loosening

**OR AMPS Mount (4-Prong Cleat):**
- Alternative: 4-prong cleat pattern for GoPro-compatible arms
- Mounts via same rear bracket as ball socket
- Interchangeable mounting plates (user choice)

**Rear Bracket (Internal ASA):**
- Reinforced pocket on inside rear shell
- Distributes load from ball socket across 20 mm × 20 mm base
- 4 mm ASA thickness for strength
- Thread inserts (M4) for positive mechanical grip

---

## 6. Quick-Release Strategies by Vehicle

### **6.1 2023 Hyundai Tucson — Friction Pad Base Mount**

**Design: Weighted Beanbag Pad**
- **Shape:** Curved wedge contoured to dash shelf
- **Base Dimensions:** 120 mm wide × 80 mm deep × 30 mm tall (tapers to 15 mm at top)
- **Weight:** Filled with steel BBs or lead shot (1.5–2.0 kg total)
- **Liner:** Non-slip silicone rubber (3M VHB-equivalent), 2 mm thick
- **Attachment to Display:** Adhesive-backed 3M VHB 4910 tape (5 mm × 150 mm strip)
  - Sticks to rear ball socket and rear shell
  - No residue on dash plastic; peels cleanly
  - Rated for 5+ years

**Mounting Points:**
- Dash shelf is relatively flat between steering wheel and driver's door
- Keep 5 cm clearance from A-pillar (airbag zone)
- Keep 10 cm clearance from passenger seat (belt anchor)
- Position slightly left of center for optimal driver viewing angle

**Deployment:**
1. Place weighted pad on clean dash shelf
2. Press display ball socket into friction pad dimple (molded target)
3. Secure with VHB tape by pressing firmly for 30 seconds
4. Test: Gently tug display; should not budge during acceleration or braking

**Removal:**
- Peel display off tape (use dental floss to separate)
- Lift pad; store under seat or in trunk
- No adhesive residue remains on dash (VHB is clean)
- Pad can be reused 10+ times

**Pros:**
- No permanent modification to vehicle
- Leaves no marks on factory finish
- Simple one-handed removal
- Looks OEM if pad is covered with matching black fabric

**Cons:**
- Pad takes up dash real estate
- Not ideal for long drives (can shift slightly with hard cornering)

### **6.2 2015 Subaru Legacy — Trim-Seam Wedge Clip**

**Design: Thin Blade Wedge**
- **Shape:** Acute angle wedge (15° slope), tapers from 20 mm to 2 mm height
- **Dimensions:** 100 mm wide × 50 mm deep (front-to-back)
- **Material:** 1.5 mm flexible ASA or TPU blade
- **Insertion Point:** Narrow gap between A-pillar trim and windshield frame

**Mounting Strategy:**
- **Target Seam:** Horizontal trim line running just below driver-side windshield
- **Tape Attachment:** 3M VHB 5952 (high-temp automotive) on hard plastic trim ONLY
  - Avoid soft-touch vinyl (poor adhesion)
  - Avoid leather (permanent stains)
- **Display Connection:** Ball socket plugs into magnetic cone on wedge tip
- **Securing Strap (Optional):** Small velcro cable tie around display back as anti-theft

**Deployment:**
1. Clean trim seam with IPA alcohol pad
2. Remove backing from VHB 5952 tape strip (3 mm × 150 mm)
3. Press tape onto hard plastic trim (wait 24 hours for full cure)
4. Insert wedge into seam; display ball socket locks onto magnetic tip
5. Tighten anti-theft strap if using

**Removal:**
- Wedge pulls straight out; trim seam unchanged
- VHB tape can remain if reusing, or gently peel off after 1 week
- No damage to vehicle trim

**Pros:**
- Completely hidden when not in use
- Very secure for highway driving
- Minimal visual footprint
- Professional appearance

**Cons:**
- Requires trim seam (not all vehicles have)
- Initial installation more complex
- VHB tape needs 24-hour cure time

---

## 7. Solar Panel Integration

### **7.1 Panel Specifications**

**Monocrystalline 5V / 2.5W:**
- **Dimensions:** 178 mm × 88 mm × 2 mm (slim profile)
- **Voltage (Open Circuit):** ~5.8V
- **Current (Short Circuit):** ~500 mA
- **Efficiency:** ~16% (standard monocrystalline)
- **Weight:** ~180 g
- **Temperature Coefficient:** -0.45% per °C (output drops in heat)

### **7.2 Mounting Locations**

**Option A: Windshield Frit Band (Preferred)**
- Tuck solar panel flat into dark frit band at **bottom corner of windshield** (driver side, below wipers)
- Frit band is ~15 mm tall and runs the width of glass
- Panel hides completely behind tinted strip
- Route micro-JST connector down A-pillar trim seam
- **Pros:** Stealth, good angle, protected from debris
- **Cons:** Requires careful threading; may need to remove trim clip temporarily

**Option B: Rearview Mirror Base**
- Mount vertically on rearview mirror trim ring
- Uses mirror support bracket as anchor point
- Route cable behind headliner to display
- **Pros:** Easy installation, good viewing angle
- **Cons:** Blocks small portion of windshield; less stealth

**Option C: Dashboard Suction Cup (Budget)**
- Temporary adhesive suction cups on windshield
- Panel sits at top-center, tilted 30° toward sun
- **Pros:** Reversible, quick swap between cars
- **Cons:** Not aesthetically pleasing; visible to passengers

### **7.3 Cable Routing**

**Connector Type:** Micro-JST PH 2-pin (2.0 mm pitch)
- Positive (Red): +5.8V max (solar open-circuit)
- Negative (Black): GND

**Cable Jacket:** Black heatshrink tubing + outdoor-rated UV-resistant wire
- Gauge: 18 AWG (~1 mm²) for 500 mA @ 2% drop
- Length: 180 cm (allows 90 cm windshield run + 90 cm to display)
- Route behind A-pillar trim, under headliner (concealed)

**Strain Relief:**
- Right-angle connector at solar panel (prevents cable kinking)
- Velcro cable ties every 30 cm along trim seam
- Heatshrink bump-stop near display to prevent unplugging

---

## 8. Assembly Instructions (Step-by-Step)

### **Part A: Electronics Assembly (Bench)**

1. **Prepare Spacer Components**
   - Clean all 3D-printed parts with IPA (remove support material residue)
   - Dry with compressed air
   - Inspect for layer artifacts or cracks

2. **Install IMU on Middle Spacer**
   - Insert 4× M2.5 brass standoffs through spacer holes (female-to-female)
   - Secure with nylon screws loosely (don't tighten yet)
   - Place BNO085 breakout on standoffs
   - Verify orientation: X-axis → windshield direction
   - Tighten screws firmly (not over-tightened, avoid PCB flex)
   - Solder I2C wires: SDA/SCL to breakout → route through side channel
   - Solder INT wire: GPIO8 → route to power bay

3. **Mount Battery Cell**
   - Insert 18650 LiFePO4 into cradle cradle with (+) end facing contacts
   - Snap retention tabs into place (should hold firmly)
   - Verify contacts touch cell cap without excessive force

4. **Mount CN3058 Charger**
   - Apply thin thermal pad to IC underside
   - Position below battery, offset right by 10 mm
   - Secure with 2× M2 nylon screws
   - Solder IN wires (solar): Red/Black to board connectors
   - Solder OUT wires (battery): Connect to spring contacts OR JST plug
   - Test LED indicator powers on (may require solar input)

5. **Assemble Power Gating Circuit**
   - Solder MOSFET, pull-up resistor, and RC soft-start to small perfboard
   - Mount on side bracket with nylon screws
   - Connect: GPIO18 → gate; backlight +5V → drain; +3.3V → body pull-up

6. **Connect Display Module**
   - Solder JST PH 2-pin connector to display power pads (if not factory)
   - Route JST cable downward through middle spacer power channel
   - Connect JST to MOSFET output (backlight) and battery positive via JST splitter

---

## 9. Enclosure Assembly (Continued in Part 2)

[Document continues in next file...]
