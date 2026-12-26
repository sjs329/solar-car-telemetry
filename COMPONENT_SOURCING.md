# Component Sourcing Guide — Car Telemetry Display

## 1. Electronics Components (Primary Subsystems)

### **Display & Microcontroller**

| Component | Model | Supplier | Part # / Link | Cost | Lead Time | Notes |
|-----------|-------|----------|---------------|------|-----------|-------|
| **✅ PURCHASED: ESP32-S3 3.5" Touch Display** | Waveshare ESP32-S3-Touch-LCD-3.5 | Amazon | **B0F3WS2W5R** | ~$55 | 2–5 days | 320×480 IPS, ST7796 (SPI) + FT6336 touch, 16 MB Flash, 8 MB Octal PSRAM |
| **USB-C Cable (Bench)** | Generic 2m | Amazon | — | $6 | 1–2 days | For firmware flashing |

> **Board revision note:** "3.5" = ST7796 (SPI) + FT6336 touch (I2C). "3.5B" = AXS15231B (QSPI). Check PCB silkscreen.
>
> **Onboard I2C bus (SDA=GPIO 8, SCL=GPIO 7):** AXP2101 PMIC (0x34), TCA9554 I/O Expander (0x20), QMI8658 IMU (0x6B, unused), PCF85063 RTC (0x51), ES8311 Audio (0x18)
>
> ⚠️ **CRITICAL — TCA9554 must be initialized before LCD driver or screen stays in reset.**

**Supplier Preference:**
- **Amazon Prime:** Best for fast shipping (2–5 days)
- **Waveshare Direct:** Sometimes cheaper but 2–3 week lead time from China

---

### **9-Axis IMU (Inertial Measurement Unit)**

| Component | Model | Supplier | Part # / Link | Cost | Lead Time | Notes |
|-----------|-------|----------|---------------|------|-----------|-------|
| **✅ PURCHASED: BNO085 Fusion IMU** | EC Buying BNO080/BNO085 | Amazon | **B0CDGZMLPP** | ~$18 | 2–5 days | 9-DoF SiP, I2C 0x4B, gravity-compensated linear accel, INT→GPIO17 |
| **I2C Cable (1m)** | Dupont F-F | Amazon | — | $5 | 1–2 days | 4-pin SDA/SCL/+3.3V/GND |

> **I2C wiring:** SDA→GPIO 8, SCL→GPIO 7, INT→GPIO 17 (RTC wake), RST→GPIO 21, VCC→3V3 from J8 header
>
> **Address:** 0x4B default (0x4A if ADDR/ADO pulled low). Does NOT conflict with any onboard Waveshare devices.
>
> **Key advantage:** BNO085 `SH2_LINEAR_ACCELERATION` report subtracts gravity regardless of mount angle.
> No manual calibration or coordinate rotation needed.
>
> **Library:** `Adafruit_BNO08x` (or SparkFun BNO080 library)
>
> **Note:** The Waveshare board also has an onboard QMI8658 IMU (I2C 0x6B) but it is **not used** — BNO085 provides superior 9-DoF fusion.

**Recommendation:** Amazon **B0CDGZMLPP** (verified purchased)

---

### **OBD-II Bluetooth Adapter**

| Component | Model | Supplier | Part # / Link | Cost | Lead Time | Notes |
|-----------|-------|----------|---------------|------|-----------|-------|
| **✅ PURCHASED: Veepeak OBDCheck BLE** | Veepeak OBDCheck BLE | Amazon | **B073XKQQQW** | ~$32 | 2–5 days | BLE 4.0, ELM327-compatible, auto-sleep when vehicle off |

> **GATT Profile:**
> - Service: `0xFFF0` (`0000fff0-0000-1000-8000-00805f9b34fb`)
> - Write TX: `0xFFF2` — send AT commands / PIDs
> - Notify RX: `0xFFF1` — receive responses
>
> **AT Init sequence** (`\r`-terminated): `ATZ\r` → `ATE0\r` → `ATL0\r` → `ATS0\r` → `ATSP0\r`
>
> **Speed poll:** `010D1\r` (trailing `1` = immediate return; avoids 200 ms timeout)
>
> **Parse:** `"410DXX"` → `speed_kmh = strtol("XX", NULL, 16)`
>
> ⚠️ **2023 Tucson:** Do NOT use `010C` (RPM) for driving detection — EV-mode coasting sets RPM=0. Use `010D` speed + BNO085 motion only.

**Critical Note:** Avoid cheap $10 clone ELM327 v2.1 adapters — Classic Bluetooth, slow boot, poor CAN compliance.

**Recommendation:** Invest in **Veepeak OBDCheck BLE** (ASIN: B073XKQQQW — verified purchased)

---

## 2. Power & Charging Components

### **Battery Cell**

| Component | Model | Supplier | Part # / Link | Cost | Lead Time | Notes |
|-----------|-------|----------|---------------|------|-----------|-------|
| **✅ PURCHASED: LiFePO4 1500mAh (2-Pack)** | 3.2V 1500mAh LiFePO4 | Amazon | **B0F487TTDY** | ~$14 | 2–5 days | 3.2V nominal, 3.65V max, 2.5V cutoff |

> ⚠️ **CRITICAL SAFETY WARNING — AXP2101 OVERCHARGE RISK:**
> The Waveshare board's AXP2101 PMIC defaults to **4.2V Li-Ion charging voltage**.
> **DO NOT plug this LiFePO4 cell into the BAT/J7 connector** — it will overcharge
> (max cell voltage is 3.65V) and permanently damage the cell.
>
> **Safe integration options:**
> 1. External CN3058 LiFePO4 charger (3.6V cutoff) → 3.2V→5V boost → Waveshare 5V/VBUS pin
> 2. Regulated 3.3V buck-boost from CN3058/LiFePO4 → Waveshare 3V3 pin (leave BAT disconnected)

**Why LiFePO4 over Li-Ion:**
- Thermal safe range: 0–60°C (storage) — dashboard temps can reach 70°C in summer
- LiFePO4 won't degrade or risk thermal runaway at dash temperatures

**Recommendation:** Amazon **B0F487TTDY** (verified purchased, 2-pack)

---

### **Solar Charge Controller / Battery Charger** ✅ PURCHASED

| Component | Model | ASIN | Specs | Cost | Notes |
|-----------|-------|------|-------|------|-------|
| **Comimark TP5000 (3-pack)** ✅ | Switching Buck Charger | B07XM7WT5M | 4.5–9V in, 3.6V/4.2V selectable | ~$8 | **This is what was purchased** |

**Verified Specifications:**
- **Input voltage:** 4.5V–9.0V DC — safely handles ShillehTek panel Voc ~7.2V directly
- **Topology:** Switching buck (more efficient and cooler than linear CN3058)
- **Charge termination:** 3.6V ±1% (LiFePO4 mode) or 4.2V (Li-Ion) — set via onboard solder jumper
- **Default charge current:** 1.0A (R100 / 0.1Ω sense resistor)
- **PCB dimensions:** 21.5mm × 14.5mm × 4.2mm (compact, fits power bay)
- **Status LED:** Bi-color onboard LED (charging / full)

> ⚠️ **Three critical pre-assembly steps before connecting battery:**
>
> **1. Set 3.6V LiFePO4 mode:** Bridge/short the `3.6V/4.2V` jumper pads on the PCB.
> Verify with a multimeter: apply 5–6V to `IN+`/`IN-` with NO battery connected —
> `BAT+`/`BAT-` should read **3.6V**, not 4.2V. Never connect battery before confirming this.
>
> **2. Swap current-sense resistor to 500mA:** Replace `R100` (0.1Ω) with `R200` (0.2Ω)
> to cap charge current at 500mA, matching the ShillehTek panel's 500mA rating.
> Formula: `I_chg = 0.1V / R_sense` → 0.1V / 0.2Ω = 500mA.
>
> **3. Add 1N5819 Schottky diode:** Place in series between solar panel `+` lead and
> TP5000 `IN+` to prevent battery back-feeding the charger's input divider in a dark garage.

**✅ Correct wiring path (simplified — no boost converter needed):**
```
ShillehTek Solar Panel (6V/3W, Voc ~7.2V)
      ↓  JST-PH 2.0mm connector + strain relief
1N5819 Schottky diode (reverse-leakage protection)
      ↓
TP5000 IN+ / IN-   (switching buck, 3.6V LiFePO4 mode, 500mA)
      ↓
LiFePO4 18650 (3.2V / 1500mAh)   ←→   TP5000 BAT+ / BAT-
      ↓  also wired to:
Waveshare MX1.25 battery connector (verify +/- polarity!)
      ↓
AXP2101 PMIC handles power regulation for ESP32-S3
(AXP2101 charging MUST be disabled in firmware — see board_init.cpp)
```

> 💡 **Architecture note:** The TP5000 eliminates the need for a separate 5V boost converter.
> The AXP2101 accepts LiFePO4 voltage (2.5–3.65V) on its BAT pin and provides regulated
> 3.3V/1.8V rails to the ESP32-S3 — as long as its own charging is disabled via firmware.

---

### **Solar Panel** ✅ PURCHASED

| Component | Model | Supplier | Specs | Cost | Notes |
|-----------|-------|----------|-------|------|-------|
| **ShillehTek 6V 3W** ✅ | ShillehTek 110×162mm | Amazon | 6V / 500mA / 3W | ~$18 | **This is what was purchased** |

**Verified Electrical Specifications:**
- **Vmp (operating):** 6.0V DC (unregulated PV output)
- **Voc (open circuit):** ~7.2V in direct sun
- **Imp (max current):** 500mA at full sun; expect **200–350mA through tinted automotive glass**
- **Pmax:** 3W

**⚠️ CRITICAL — DO NOT connect panel directly to:**
- Waveshare USB-C port (Voc 7.2V > 5V USB limit — will damage board)
- Waveshare VBUS pin (same reason)
- AXP2101 BAT connector (wrong chemistry, would overcharge LiFePO4)

**✅ Correct wiring path:**
```
Solar Panel (6V/3W)
      ↓  (bare leads → JST-PH 2.0mm connector with strain relief)
CN3058 LiFePO4 Charge Controller  (3.6–3.65V CV cutoff, 500mA max)
      ↓
LiFePO4 18650 (3.2V / 1500mAh)
      ↓
3.2V → 5V Boost Converter  (enable pin gated off during deep sleep)
      ↓
Waveshare 5V / VBUS pin
```

**Physical / Mounting:**
- Footprint: **110mm × 162mm** rigid epoxy encapsulated panel
- Slim profile — fits windshield lower frit band or angled ASA dash cradle
- Terminate bare wire leads with **JST-PH 2.0mm 2-pin connector** before connecting to CN3058
- Add strain relief at cable exit point

**Firmware note:** `PMU.disableCharge()` / AXP2101 register 0x18 CHG_EN bit must be cleared at boot — see `board_init.cpp`

---

## 3. Power Gating & Control Components

### **High-Side MOSFET Switch**

| Component | Model | Supplier | Part # / Link | Cost | Lead Time | Notes |
|-----------|-------|----------|---------------|------|-----------|-------|
| **P-Channel MOSFET** | AO4407A | AliExpress | — | $1 | 2–3 wks | 30V/8A, common, low Rds(on) |
| **P-Channel Alt** | Si4435DY | Amazon | — | $2 | 2–5 days | Slightly better specs |
| **MOSFET Kit (10×)** | Mixed P&N channel | AliExpress | — | $3 | 2–3 wks | Good for learning/prototyping |

**Backlight Gating Circuit:**
```
Backlight +5V ──[D]─ MOSFET ─── Backlight LED
                  │
              [Body Diode] 
                  │
                 [S]
                  │
                 GND
                 
Gate: GPIO18 ──[100kΩ pull-up]─── +3.3V
      (soft-start: 100Ω + 10µF RC)
```

**Recommendation:** AliExpress **AO4407A** (cheapest, proven in similar circuits)

---

### **Supporting Components (Resistors, Capacitors, etc.)**

| Component | Specification | Qty | Supplier | Cost | Lead Time |
|-----------|---------------|-----|----------|------|-----------|
| **Resistor Assortment** | 1/4W, 1–1M Ω | 1 kit | Amazon | $8 | 1–2 days |
| **Capacitor Assortment** | Ceramic & electrolytic | 1 kit | Amazon | $7 | 1–2 days |
| **Schottky Diode** | 1N5819 (optional) | 10 | AliExpress | $1 | 2–3 wks |
| **Perfboard** | 2×3 cm, single-sided | 5 | Amazon | $5 | 2–5 days |
| **Solder & Flux** | Lead-free, 1 mm | 1 spool | Amazon | $6 | 1–2 days |

**Recommendation:** Buy assortment kits from **Amazon** (faster, good value)

---

## 4. Connectors & Cables

| Component | Type | Supplier | Cost | Lead Time | Notes |
|-----------|------|----------|------|-----------|-------|
| **JST PH 2-pin (5-pack)** | Battery/power | Amazon | $5 | 1–2 days | 2.0 mm pitch (standard) |
| **Micro-JST 2-pin (10-pack)** | Solar panel | AliExpress | $3 | 2–3 wks | Smaller footprint |
| **Dupont F-F Wires (1m)** | I2C/sensor | Amazon | $5 | 1–2 days | Breadboard-compatible |
| **Heatshrink Tubing Assort** | 1–5mm diameters | Amazon | $6 | 1–2 days | Cable jacketing |
| **Velcro Cable Ties** | Reusable, 20×1cm | Amazon | $6 | 1–2 days | Cable management |

---

## 5. Mechanical & Hardware

### **Fasteners & Standoffs**

| Component | Size | Qty | Supplier | Cost | Lead Time | Notes |
|-----------|------|-----|----------|------|-----------|-------|
| **Nylon Screws M2.5** | 10–15 mm | 20 | Amazon | $4 | 1–2 days | Non-conductive, won't strip |
| **Nylon Screws M3** | 10–15 mm | 10 | Amazon | $3 | 1–2 days | For rear shell mounting |
| **Brass Standoffs** | M2.5, 8 mm, F-F | 4 | Amazon | $4 | 1–2 days | IMU support |
| **M4 Bolt + Nut** | Stainless, 20 mm | 1 | Amazon | $2 | 1–2 days | Ball socket mounting |
| **Nylon Washers** | Various sizes | 10 | Amazon | $2 | 1–2 days | Distribute load on plastic |

---

### **Adhesives & Tape**

| Component | Grade | Supplier | Cost | Lead Time | Notes |
|-----------|-------|----------|------|-----------|-------|
| **3M VHB 4910 Tape** | 2 mm thick | Amazon | $6 | 1–2 days | Display mounting (removable) |
| **3M VHB 5952 Tape** | High-temp automotive | Home Depot | $8 | 1–2 days | Wedge clip (Legacy) |
| **Silicone Adhesive** | Transparent, automotive | Amazon | $5 | 1–2 days | Mesh gluing (vent slots) |
| **Double-Sided Foam Tape** | 2 mm, self-adhesive | Amazon | $6 | 1–2 days | Enclosure sealing |

---

### **Mounting Interface**

| Component | Style | Supplier | Cost | Lead Time | Notes |
|-----------|-------|----------|------|-----------|-------|
| **Ball Socket Mount** | 17 mm GoPro-style | Amazon | $5 | 2–5 days | Rear shell integrated |
| **Friction Pad (DIY)** | Wedge + steel BBs | Hardware store | $8 | Same day | Tucson mounting |
| **AMPS 4-Prong Cleat** | Alternative mount | Amazon | $8 | 2–5 days | Interchangeable with ball socket |

---

## 6. 3D Printing Materials

### **ASA Filament (For Enclosure)**

| Supplier | Brand | Diameter | Spool | Cost | Lead Time |
|----------|-------|----------|-------|------|-----------|
| **Prusa** | Prusament ASA Select | 1.75 mm | 1 kg | $25 | 2–5 days |
| **Amazon** | Generic ASA | 1.75 mm | 1 kg | $20 | 2–5 days |
| **MatterHackers** | MatterHackers ASA | 1.75 mm | 1 kg | $28 | 1–3 days |
| **Hatchbox** | Hatchbox ASA | 1.75 mm | 1 kg | $22 | 2–5 days |

**Material Recommendation:**
- **Prusa Prusament ASA Select** (official, consistent quality)
- Need ~200–250 g for all 4 parts
- Buy 1 kg spool (reuse leftovers for prototyping)

**Print Settings (Critical for ASA):**
- Nozzle: 250°C
- Bed: 100°C
- Enclosure: 50–60°C chamber (reduces warping)
- No cooling fan (ASA needs heat)

---

## 7. 3D Printing Service (Alternative to Home Printing)

### **Online 3D Printing Services**

| Service | Material | Cost/Unit | Lead Time | Quality | Notes |
|---------|----------|-----------|-----------|---------|-------|
| **Prusa 3D** | ASA | $40–60 | 7–14 days | ⭐⭐⭐⭐⭐ | Official, excellent finish |
| **Shapeways** | Nylon | $60–80 | 7–14 days | ⭐⭐⭐⭐ | Durable, pre-finished |
| **i.materialise** | ASA | $50–70 | 7–14 days | ⭐⭐⭐⭐ | Good detail |
| **Local MakerSpace** | ASA (if available) | $15–25 | 3–7 days | ⭐⭐⭐⭐ | Cheapest, fastest (community-based) |
| **Craftcloud (Aggregator)** | Various | $30–50 | 10–21 days | ⭐⭐⭐ | Multiple vendor options |

**Recommendation for First Unit:**
1. **Local MakerSpace** (cheapest: $15–25, fastest: 3–7 days)
2. **Prusa 3D** (reliable, official support)
3. **Online service** if no local access (quality guaranteed)

**Cost Comparison (All 4 Parts):**
- **At-home:** ~$8 material + 60 hrs time = ~$30 (if you value time free)
- **MakerSpace:** $15–25 (best value)
- **Prusa 3D:** $40–60 (convenient, guaranteed)
- **Shapeways:** $60–80 (highest quality finish)

---

## 8. Complete Procurement Checklist

### **Phase 1: Fast-Track (Order Immediately)**
Target: Arrive within 1–2 weeks

**Electronics (Amazon):**
- [ ] Waveshare ESP32-S3-Touch-LCD-3.5 — ASIN **B0F3WS2W5R** (~$55)
- [ ] EC Buying BNO085 IMU — ASIN **B0CDGZMLPP** (~$18)
- [ ] Veepeak OBDCheck BLE dongle — ASIN **B073XKQQQW** (~$32)
- [ ] LiFePO4 1500mAh 2-Pack — ASIN **B0F487TTDY** (~$14)
- [ ] 5V/2.5W Solar panel — $15
- [ ] USB-C cable — $6
- [ ] I2C cable (1m) — $5

**Hardware (Amazon):**
- [ ] Nylon M2.5 screws (20×) — $4
- [ ] Nylon M3 screws (10×) — $3
- [ ] Brass standoffs (4×) — $4
- [ ] 3M VHB 4910 tape — $6
- [ ] 3M VHB 5952 tape — $8
- [ ] Double-sided foam tape — $6
- [ ] Velcro cable ties — $6
- [ ] Resistor/capacitor assortment — $15
- [ ] Perfboard (5×) — $5
- [ ] Solder + flux — $6
- [ ] Ball socket mount — $5

**Subtotal (Phase 1):** ~$180

---

### **Phase 2: Flexible (Order by Week 2)**
Can tolerate 2–3 week lead time

**Power Components (AliExpress):**
- [ ] CN3058 LiFePO4 charger module — $8
- [ ] P-channel MOSFET AO4407A (10×) — $1
- [ ] Schottky diodes 1N5819 (10×) — $1
- [ ] Micro-JST 2-pin connectors (10×) — $3

**Subtotal (Phase 2):** ~$13

---

### **Phase 3: Long-Lead (Order Early if Needed)**
3+ week lead time; consider ordering in parallel

**3D Printing:**
- [ ] ASA filament 1 kg (if home printing) — $20–25
- **OR**
- [ ] Upload STL to online service (Prusa/Shapeways) — $40–80

**Subtotal (Phase 3):** $20–80

---

## 9. Total Cost Summary

| Category | Estimated Cost | Timeline |
|----------|-----------------|----------|
| **Electronics (Core)** | $87–92 | 2–5 days (Amazon) |
| **Hardware & Fasteners** | $36–45 | 1–2 days (Amazon) + 2–3 wks (AliExpress) |
| **3D Printing** | $20–80 | Home: 60 hrs labor + material OR Service: 7–14 days |
| **Misc (Tape, Adhesive, Solder)** | $15–25 | 1–2 days (Amazon) |
| **Spare Components** | $10–20 | Same as above |
| **TOTAL PER UNIT** | **$168–262** | **2–3 weeks (with international shipping)** |

**Budget Optimization:**
- **Tight Budget:** $130–150 (source from AliExpress, long lead times)
- **Balanced:** $160–180 (mix Amazon fast + AliExpress slow)
- **Fast-Track:** $200–220 (all Amazon, arrives within 1 week)
- **Premium:** $250–280 (official Prusa printing + best components)

---

## 10. Regional Supplier Guide

### **USA & North America**

| Supplier | Best For | Shipping | Cost |
|----------|----------|----------|------|
| **Amazon Prime** | Electronics, hardware | 1–2 days | Free (Prime) |
| **Adafruit** | Sensors, breakouts | 2–5 days | $5–10 |
| **SparkFun** | Development tools | 2–5 days | $5–10 |
| **AliExpress** | Cheap parts | 2–4 weeks | Free/Cheap |
| **Home Depot** | Hardware, tape | Same day | Local pickup |
| **MakerSpace** | 3D printing | 3–7 days | $15–25 |

### **Europe**

| Supplier | Best For | Shipping | Cost |
|----------|----------|----------|------|
| **Amazon.de / .co.uk** | Electronics | 2–5 days | Varies |
| **Conrad.de** | Electronics | 2–3 days | €5–10 |
| **Farnell / Element14** | Professional | 1–3 days | €10–20 |
| **AliExpress** | Budget | 2–4 weeks | Free |
| **Local 3D Print Farm** | Enclosure | 3–7 days | €20–40 |

### **Asia-Pacific**

| Supplier | Best For | Shipping | Cost |
|----------|----------|----------|------|
| **Taobao** | Electronics | 1–2 weeks | Free/Cheap |
| **AliExpress** | General | 2–3 weeks | Free |
| **DFRobot** | Sensors | 2–5 days | Local |
| **Local electronics shop** | Quick turnaround | Same day | Premium |

---

## 11. Risk Mitigation & Contingencies

### **Component Substitutions (If Unavailable)**

| Original | Issue | Substitute | Trade-off |
|----------|-------|-----------|-----------|
| **Veepeak OBDCheck BLE** | Out of stock | FitEngine OBD2 BLE | Slightly higher power draw |
| **BNO085** | Delayed | ICM-20948 (Adafruit) | Requires manual sensor fusion |
| **ZEUS LiFePO4** | Unavailable | Lishen LiFePO4 (AliExpress) | Longer lead time |
| **5V/2.5W Solar** | Unavailable | 5V/5W Solar (AliExpress) | Overkill, but works |
| **Waveshare Display** | Out of stock | M5Stack Core2 + ILI9341 | Different form factor, more complex |

### **If Delivery Delays**

**Plan A (Delay >3 weeks):**
- Bench-test firmware on dev board (Arduino Nano, ESP32-DevKit)
- Order from alternative supplier (even if slightly more expensive)
- Prepare 3D models while waiting for components

**Plan B (Delay >6 weeks):**
- Consider switching to rectangular display (usually more in stock)
- Order multiple OBD-II adapters (one per car, eliminate swap logistics)
- Upgrade to larger solar panel (5W) for more charging margin

---

## 12. First-Time Buyer Checklist

**Before Ordering:**
- [ ] Confirm vehicle is 2023 Tucson or 2015 Legacy (OBD-II compatible)
- [ ] Check if you have soldering iron + solder available
- [ ] Verify access to 3D printer or makerspace
- [ ] Confirm home Wi-Fi 2.4 GHz is available (5 GHz won't work on ESP32)
- [ ] Test your Home Assistant setup (webhook ready?)

**When Ordering:**
- [ ] Start with **Phase 1 (Amazon fast)** immediately
- [ ] Add **Phase 2 (AliExpress)** to cart for delayed delivery
- [ ] Schedule 3D printing for Week 2 (allows time for file prep)
- [ ] Buy **extra fasteners** (always lose a screw or two during assembly)

**Upon Delivery:**
- [ ] Verify all components present (check against BOM)
- [ ] Test display on USB power (before assembly)
- [ ] Confirm IMU I2C responds
- [ ] Charge 18650 cell with TP4056 or Nitecore charger before use

---

## 13. Final Procurement Timeline (Recommended)

```
Week 0 (Day 1):
├─ Order Phase 1 (Amazon) → Arrives Day 3–5
├─ Upload STL files to Prusa 3D → Print starts Day 7
└─ Order Phase 2 (AliExpress) → Ships Day 2–5

Week 1 (Day 7–14):
├─ Receive Amazon packages
├─ Bench-test display + IMU on USB
├─ Prepare 3D printer (or confirm makerspace booking)
└─ Start firmware development (using test kit if available)

Week 2 (Day 14–21):
├─ Receive 3D-printed enclosure from service (or finish home printing)
├─ Post-process (sanding, finishing)
└─ Order any last-minute missing components

Week 3 (Day 21–28):
├─ Assemble electronics (bench)
├─ Assemble enclosure
├─ Bench-test complete stack
└─ Prepare Home Assistant webhook

Week 4+:
├─ Flash firmware to ESP32-S3
├─ Install in vehicle
├─ Configure Wi-Fi + Home Assistant
└─ First test drive! 🚗📊
```

---

## 14. Money-Saving Tips

1. **Buy in Bulk:** Order 2–3 sets of fast-wearing parts (nylon screws, velcro ties)
2. **Wait for Deals:** AliExpress has seasonal sales (11/11, 12/12); can save 20–30%
3. **Reuse Packaging:** Keep all shipping boxes/padding for future projects
4. **Share Shipping:** Split larger AliExpress orders with friends (cheaper per-unit)
5. **Community Discount:** Some makerspaces offer member discounts on materials
6. **Alternative Display:** Rectangular (1.69") is $5 cheaper than round (1.46"); functionally identical
7. **DIY 3D Printing:** Home printing saves $40–60 per unit if you have access to printer
8. **Student Discount:** Adafruit & SparkFun offer student discounts (10–15%)

---

## 15. Quality Checklist (Upon Receipt)

**Electronics Inspection:**
- Display: Powers on, touch responds, colors vibrant
- IMU: I2C ACK at 0x28 or 0x29 (depending on board address)
- Battery: Measures 3.2V ± 0.1V
- Solar charger: LED indicates ready state
- OBD-II: Pairs via BLE, responds to AT commands

**Hardware Inspection:**
- Screws: All labeled, none stripped
- Tape: Adhesive not dried out
- Standoffs: Threads engage smoothly
- Connectors: No bent pins, contacts clean

**3D Printed Parts Inspection:**
- Surface: Smooth, no layer lines (if post-processed)
- Holes: M2.5/M3 threaded holes are tight but not stripped
- Fit: Display mock-up sits flush in bezel cutout
- Finish: Matte black (if spray-painted), no drips

---

## Ready to Order?

**Start Here:**
1. **Print this checklist** (Section 8)
2. **Copy links from Section 1–6** into shopping cart
3. **Place Phase 1 order** (Amazon, should arrive within 1 week)
4. **Arrange Phase 2 order** (AliExpress, ship in parallel)
5. **Book 3D printing** (local makerspace or online service)
6. **Post link to this document** in your project notes for reference during assembly

