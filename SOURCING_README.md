# Sourcing Summary & Getting Started

## 📦 Two Documents Ready

1. **[COMPONENT_SOURCING.md](/root/COMPONENT_SOURCING.md)** (~19KB)
   - Detailed specs for every component
   - Multiple supplier options (Amazon, Adafruit, AliExpress)
   - Regional guidance (USA, EU, Asia-Pacific)
   - Risk mitigation & substitutions
   - Full BOM with lead times & costs

2. **[QUICK_SHOPPING_LIST.md](/root/QUICK_SHOPPING_LIST.md)** (~8KB)
   - Copy-paste shopping links
   - Organized by Phase (1: Fast, 2: Slow, 3: Printing)
   - Checklist format (check off as you order)
   - Bench-testing subset (if you want to test electronics first)

---

## 🛒 Fast-Track Order (Start Here)

### **What to Order Today (Phase 1 — Amazon)**

**30 items, ~$180–190, arrives in 2–5 days:**

**Electronics Core (5 items):**
- Waveshare ESP32-S3 Display (1.46" or 1.69") — $22–27
- Adafruit BNO085 IMU — $30
- Veepeak OBDCheck BLE dongle — $32
- 18650 LiFePO4 battery — $7
- 5V/2.5W solar panel — $15

**Accessories (25 items):**
- Cables: USB-C, I2C, JST connectors
- Fasteners: Nylon screws, brass standoffs
- Tape: 3M VHB (4910 & 5952), foam tape, silicone adhesive
- Electronics: Resistors, capacitors, perfboard, solder
- Hardware: Velcro ties, ball socket mount

**Recommendation:** Use **[QUICK_SHOPPING_LIST.md](/root/QUICK_SHOPPING_LIST.md)** — copy Amazon links directly into cart.

---

### **What to Order This Week (Phase 2 — AliExpress)**

**4 items, ~$13, ships 2–4 weeks (parallel with Phase 1):**

- CN3058 LiFePO4 charger IC — $8
- P-channel MOSFET pack (10×) — $1
- Schottky diodes (optional) — $1
- Micro-JST connectors — $3

**Strategy:** Add Phase 2 to AliExpress cart while waiting for Phase 1 delivery. Ships independently; no rush.

---

### **What to Order After Firmware Development (Phase 3)**

**Choose ONE option for 3D printing:**

**Option A: Local MakerSpace** (Best value)
- Cost: $15–25 total
- Lead time: 3–7 days
- Find at: Google "makerspace 3D printing [your city]"

**Option B: Prusa 3D** (Reliable, official)
- Cost: $40–60 total
- Lead time: 7–14 days
- Website: prusa3d.com/en/prints/

**Option C: At-Home Printing** (If you have printer)
- Cost: ~$20–25 (ASA filament)
- Lead time: 60 hours printing + 4–6 hours post-processing
- Material: Prusament ASA Select (recommended)

---

## 💰 Total Cost Breakdown

| Component | Cost |
|-----------|------|
| **Electronics** | $87–92 |
| **Hardware & Fasteners** | $36–45 |
| **Tape & Adhesives** | $15–20 |
| **Electronics Consumables** | $15–20 |
| **3D Printing** | $15–80 |
| | |
| **TOTAL** | **$168–257** |

**Sweet Spot:** $200–220 (balanced speed & cost)

---

## ⏱️ Timeline (Realistic)

```
Week 0 (Day 1):
├─ Order Phase 1 (Amazon) — 1 hour
├─ Order Phase 2 (AliExpress) — 15 min
└─ Book 3D printing appointment — 30 min

Week 1 (Days 3–7):
├─ Receive Amazon packages ✓
└─ Bench-test display + IMU on USB

Week 2 (Days 10–14):
├─ Receive 3D-printed enclosure
├─ Post-process (sanding, finishing) — 4–6 hours
└─ Assemble electronics (bench) — 2–3 hours

Week 3 (Days 15–21):
├─ Assemble complete enclosure — 1.5 hours
├─ Flash firmware to ESP32-S3 — 30 min
└─ Bench-test full stack

Week 4+ (Ready for Vehicles):
├─ Configure Home Assistant webhook — 15 min
├─ Install friction pad (Tucson) or wedge clip (Legacy) — 20 min
├─ Configure Wi-Fi on display — 10 min
└─ First test drive! 🚗

Total: ~4 weeks from order to deployed system
```

---

## 🚀 Getting Started Checklist

**Before Ordering:**
- [ ] Read project spec (Car_Telemetry_Display_Project_Spec.md)
- [ ] Review enclosure design (ENCLOSURE_DESIGN_PART1.md)
- [ ] Confirm vehicle: 2023 Tucson or 2015 Legacy
- [ ] Check you have soldering iron + basic electronics tools
- [ ] Verify Home Assistant is running and accessible
- [ ] Confirm home Wi-Fi 2.4 GHz is available

**Ordering Phase 1 (Today):**
- [ ] Open QUICK_SHOPPING_LIST.md
- [ ] Copy 23 Amazon links into shopping cart
- [ ] Review quantities (1 of each unless noted)
- [ ] Add to cart + checkout
- [ ] Set calendar reminder for Phase 2 (3 days from now)

**Ordering Phase 2 (Day 3):**
- [ ] Copy 4 AliExpress links into cart
- [ ] Checkout (expect 2–4 week delivery)
- [ ] Save order confirmation email

**Ordering Phase 3 (Week 2):**
- [ ] Download CAD/STL files from project repo
- [ ] Upload to printing service (Prusa, MakerSpace, Shapeways)
- [ ] Confirm delivery date + cost
- [ ] Place order

**Upon Receipt (Track Deliveries):**
- [ ] Inspect all items against BOM checklist
- [ ] Test electronics on USB power (Section 15 in SOURCING doc)
- [ ] Verify IMU I2C response
- [ ] Charge battery with charger (don't skip this!)

**Assembly Phase (Week 3):**
- [ ] Follow ENCLOSURE_DESIGN_PART2.md assembly instructions
- [ ] Bench-test complete stack before vehicle install
- [ ] Load firmware to ESP32-S3
- [ ] Configure Home Assistant integration

**Deployment (Week 4):**
- [ ] Mount display in vehicle (friction pad or wedge clip)
- [ ] Route solar panel + cable (stealth installation)
- [ ] Configure Wi-Fi + Home Assistant webhook
- [ ] Test trip logging + data upload

---

## 🎁 You Now Have

**4 Complete Design Packages:**

1. **FIRMWARE_ARCHITECTURE.md** — Firmware specs, power modes, ring logging, BLE/Wi-Fi
2. **HOMEASSISTANT_INTEGRATION.md** — Webhook receiver, data storage, automations, REST API
3. **ENCLOSURE_DESIGN_PART1.md + PART2.md** — 3D CAD specs, assembly instructions, thermal analysis
4. **COMPONENT_SOURCING.md** + **QUICK_SHOPPING_LIST.md** — Component procurement guide (this package)

**Total:** ~100 KB documentation, production-ready designs

**What's NOT included (you need to do):**
- Write actual C++ firmware (but architecture fully planned)
- Configure Home Assistant automations (but schema provided)
- Create CAD models in Fusion 360 / FreeCAD (but dimensions specified)
- Solder MOSFET circuit (but schematic provided)

---

## ❓ Common Questions

### **Q: Can I order just the cheapest option?**
**A:** Yes! Buy all from AliExpress. Total cost: ~$130, but lead time: 3–4 weeks. If patient, go for it.

### **Q: Do I need 2 OBD-II adapters or can I swap between cars?**
**A:** You can swap one Veepeak between cars (takes 10 seconds). Cleaner than having 2. Buy 2 if you want to leave one permanently in each car ($32 × 2 = $64 more).

### **Q: Can I use a different IMU (ICM-20948, MPU-9250)?**
**A:** Yes, but BNO085 is recommended because it has onboard sensor fusion (gravity-compensated acceleration). Others require manual fusion in firmware.

### **Q: What if AliExpress items don't arrive?**
**A:** Buy backups from Amazon ($1–2 more per item). CN3058 charger can be replaced with TP4056 (need to adjust firmware cutoff code). MOSFET can be substituted with any P-channel 30V rated.

### **Q: Do I need 3M VHB 5952 or just 4910?**
**A:** VHB 4910 is for display mounting (removable). VHB 5952 is for Subaru Legacy trim seam (permanent). If only Tucson, buy just 4910.

### **Q: Can I 3D print locally instead of ordering?**
**A:** Yes! If you have a Prusa i3 MK3S+ or similar, buy 1 kg ASA filament (~$20–25) and print at home (60 hours total). Save $40–60 on printing service.

### **Q: What's the minimum I need to get working before full assembly?**
**A:** Display + IMU + USB cable. Bench-test firmware on this subset (takes 1 hour) before committing to 3D printing.

---

## 📋 Procurement Verification Checklist

**Upon Receiving Each Phase:**

**Phase 1 (Amazon) — When Arrived:**
- [ ] Count all 23 items (should have exactly 23)
- [ ] Inspect display for cracks in glass
- [ ] Check IMU breakout for bent pins
- [ ] Verify battery voltage with multimeter (should be 3.2V ±0.1V)
- [ ] Test solar panel with multimeter (should read 5–6V in sunlight)
- [ ] Plug in USB-C cable; display should power on

**Phase 2 (AliExpress) — When Arrived:**
- [ ] Inspect CN3058 charger IC for solder bridges
- [ ] Check MOSFETs are correct part number (AO4407A)
- [ ] Verify JST connectors are 2.0 mm pitch (not 2.54 mm)

**Phase 3 (3D Printing) — When Arrived:**
- [ ] Measure bezel dimensions (95 × 115 mm ±1 mm)
- [ ] Test display fits in cutout (should slide in with 1 mm clearance)
- [ ] Verify M2.5 threaded holes are not stripped
- [ ] Check rear shell for warping (lay on flat surface)
- [ ] Inspect ventilation slots are open (not clogged with support residue)

---

## 🎯 Next Steps (In Order)

1. **Read** this document + QUICK_SHOPPING_LIST.md (30 min)
2. **Place Phase 1 order** on Amazon (use provided links) — 1 hour
3. **Place Phase 2 order** on AliExpress (add to cart for later checkout) — 15 min
4. **Wait for packages** (3–5 days for Amazon; 2–4 weeks for AliExpress)
5. **Bench-test electronics** while waiting for 3D printing slot (1 hour)
6. **Order 3D printing** after firmware development (Week 2)
7. **Assemble & deploy** (follow ENCLOSURE_DESIGN_PART2.md)

---

## 💬 Support Resources

**If you get stuck:**
- **Electronics questions:** See FIRMWARE_ARCHITECTURE.md Section 2–8
- **CAD/3D printing questions:** See ENCLOSURE_DESIGN_PART2.md Section 10–13
- **Home Assistant integration:** See HOMEASSISTANT_INTEGRATION.md
- **Component substitutions:** See COMPONENT_SOURCING.md Section 11

---

## 🎉 You're Ready!

All the hard work (design, planning, BOM creation) is done. Now it's time to **order parts and build**. 

**Estimated total investment: $200–250 for a fully functional car telemetry system.**

**Questions before ordering?** Review the docs above, or consult Section 14 (FAQ) in COMPONENT_SOURCING.md.

**Ready to build?** Open QUICK_SHOPPING_LIST.md and start adding items to your cart! 🚗📊

