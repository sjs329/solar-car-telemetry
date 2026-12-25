# Component Sourcing Guide — Car Telemetry Display

## 1. Electronics Components (Primary Subsystems)

### **Display & Microcontroller**

| Component | Model | Supplier | Part # / Link | Cost | Lead Time | Notes |
|-----------|-------|----------|---------------|------|-----------|-------|
| **ESP32-S3 1.46" Round Display** | Waveshare ESP32-S3 Round | Amazon | B0D2QQ3JDZ | $27 | 2–5 days | 412×412 IPS, touch, RGB backlight |
| **ESP32-S3 1.69" Rect Display** | Waveshare ESP32-S3 Rect | Amazon | B0CPPQJ26B | $22 | 2–5 days | 240×280 IPS, good for graphs |
| **USB-C Cable (Bench)** | Generic 2m | Amazon | — | $6 | 1–2 days | For firmware flashing |

**Supplier Preference:**
- **Amazon Prime:** Best for fast shipping (2–5 days)
- **Waveshare Direct:** Sometimes cheaper ($2 less) but 2–3 week lead time from China
- **AliExpress:** Cheapest but 3–4 week lead time (not recommended unless patient)

---

### **9-Axis IMU (Inertial Measurement Unit)**

| Component | Model | Supplier | Part # / Link | Cost | Lead Time | Notes |
|-----------|-------|----------|---------------|------|-----------|-------|
| **BNO085 Fusion IMU** | Adafruit 9-DoF | Adafruit | #4754 | $30 | 3–5 days | Gravity-compensated linear accel, I2C/UART |
| **BNO085 Alt** | CJMCU Breakout | AliExpress | — | $18 | 2–3 wks | Cheaper but slower delivery |
| **I2C Cable (1m)** | Dupont F-F | Amazon | — | $5 | 1–2 days | 4-pin SDA/SCL/+3.3V/GND |

**Recommendation:** Buy from **Adafruit** (official breakout, excellent firmware support)

---

### **OBD-II Bluetooth Adapter**

| Component | Model | Supplier | Part # / Link | Cost | Lead Time | Notes |
|-----------|-------|----------|---------------|------|-----------|-------|
| **Veepeak OBDCheck BLE** | Veepeak Mini BLE | Amazon | B00554YKOI | $32 | 2–5 days | ⭐ Recommended (low power, BLE native) |
| **Veepeak OBDCheck BLE+** | Veepeak BLE+ | Amazon | B07JZMVDCB | $37 | 2–5 days | Slight improvements over original |
| **FitEngine OBD2 BLE** | Generic clone | AliExpress | — | $12 | 3–4 wks | ⚠️ Quality inconsistent; avoid cheap ELM327 v2.1 |

**Critical Note:** Avoid cheap $10 clone ELM327 v2.1 adapters—they:
- Use Classic Bluetooth (high power draw, drains 18650 quickly)
- Require 1+ minute boot time
- Poor CAN bus compliance

**Recommendation:** Invest in **Veepeak OBDCheck BLE** (official, proven reliable)

---

## 2. Power & Charging Components

### **Battery Cell**

| Component | Model | Supplier | Part # / Link | Cost | Lead Time | Notes |
|-----------|-------|----------|---------------|------|-----------|-------|
| **LiFePO4 18650 Cell** | ZEUS 1500 mAh | Amazon | B09DQ5VFHS | $7 | 2–5 days | 3.2V, safe for 60°C+ heat |
| **LiFePO4 Bundle (2×)** | Generic 2-pack | AliExpress | — | $12 | 2–3 wks | Spare for second vehicle |
| **18650 Test Kit** | Nitecore D2 Charger | Amazon | B00IVY47OY | $30 | 2–5 days | For bench testing & calibration |

**Why LiFePO4 over Li-Ion:**
- Thermal safe range: 0–60°C (storage), 0–50°C (charging)
- Standard Li-Ion: 0–45°C (storage), 0–40°C (charging)
- Dashboard temp can reach 70°C in summer; LiFePO4 won't degrade

**Recommendation:** Buy **ZEUS 18650 LiFePO4** from Amazon (verified safe chemistry)

---

### **Solar Charge Controller**

| Component | Model | Supplier | Part # / Link | Cost | Lead Time | Notes |
|-----------|-------|----------|---------------|------|-----------|-------|
| **CN3058 Module** | Generic 3.6V LiFePO4 | AliExpress | — | $8 | 2–3 wks | 3.6V cutoff (perfect for LiFePO4) |
| **CN3065 Module** | Generic 4.2V Li-Ion | AliExpress | — | $6 | 2–3 wks | ⚠️ Only use if switching to Li-Ion battery |
| **TP4056 Module** | Generic Micro-USB | Amazon | B07BTZN2LK | $5 | 1–2 days | Simple alternative if solar not needed |

**Critical:** Match charger IC to battery chemistry:
- **LiFePO4** → CN3058 (3.6V cutoff)
- **Li-Ion** → CN3065 (4.2V cutoff)
- Mismatch will overcharge battery (fire risk)

**Recommendation:** AliExpress **CN3058** (cheapest, correct for LiFePO4)

---

### **Solar Panel**

| Component | Model | Supplier | Part # / Link | Cost | Lead Time | Notes |
|-----------|-------|----------|---------------|------|-----------|-------|
| **5V/2.5W Monocrystalline** | Generic 178×88mm | Amazon | B08Z1RPNZC | $15 | 2–5 days | Slim profile (~2 mm), good for windshield frit |
| **5V/2.5W Alt** | Generic 180×90mm | AliExpress | — | $12 | 2–3 wks | Same performance, slower delivery |
| **10W Upgrade** | Generic 5V/10W | AliExpress | — | $22 | 2–3 wks | Overkill for 24h standby (not recommended) |

**Specification Check:**
- Monocrystalline preferred (higher efficiency, smaller footprint)
- Avoid polycrystalline (larger, less efficient)
- Output voltage: 5–6V (open circuit)
- Current capacity: 500 mA minimum (at full sun)
- Windshield-mounted area limited (~200 cm²) = 2.5W max realistic

**Recommendation:** Amazon **5V/2.5W Monocrystalline** (~$15, fast delivery)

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
- [ ] Waveshare ESP32-S3 Display (round or rect) — $22–27
- [ ] Adafruit BNO085 IMU — $30
- [ ] Veepeak OBDCheck BLE dongle — $32
- [ ] ZEUS 18650 LiFePO4 cell — $7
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

