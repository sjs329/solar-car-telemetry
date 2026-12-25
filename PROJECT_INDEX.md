# Car Telemetry Display — Complete Project Documentation Index

## 📚 All Documents

### **Hardware Context (Verified Purchased Components)**
- **[HARDWARE_CONTEXT.md](/root/HARDWARE_CONTEXT.md)** — Reference document for exact purchased hardware
  - ✅ Waveshare ESP32-S3-Touch-LCD-3.5 (ASIN: B0F3WS2W5R) — full pinout + onboard I2C map
  - ✅ EC Buying BNO085 (ASIN: B0CDGZMLPP) — I2C 0x4B, INT→GPIO17, RST→GPIO21
  - ✅ Veepeak OBDCheck BLE (ASIN: B073XKQQQW) — GATT UUIDs FFF0/FFF1/FFF2, AT sequence
  - ✅ LiFePO4 1500mAh 2-Pack (ASIN: B0F487TTDY) — ⚠️ AXP2101 overcharge warning
  - ✅ Onboard I2C map: TCA9554 (0x20), AXP2101 (0x34), BNO085 (0x4B), PCF85063 (0x51), QMI8658 (0x6B, unused)
  - ✅ State machine: STATE_SLEEP / STATE_DRIVING / STATE_PARKED_UPLOAD

---

### **Project Specification**
- **Car_Telemetry_Display_Project_Spec.md** (Attached)
  - Project goals, requirements, and hardware overview
  - 2023 Tucson & 2015 Legacy OBD-II integration
  - Power budget & solar charging strategy
  - Selected components and cost estimates

---

### **1. Firmware Architecture** 
**[FIRMWARE_ARCHITECTURE.md](/root/FIRMWARE_ARCHITECTURE.md)** (~13 KB)

Covers:
- ✅ Power modes (STATE_SLEEP, STATE_DRIVING, STATE_PARKED_UPLOAD)
- ✅ Dual-core architecture (Core 0: sensors, Core 1: UI)
- ✅ Exact GPIO map: GPIO 6 backlight, GPIO 7/8 I2C, GPIO 17 BNO085 INT, GPIO 21 BNO085 RST
- ✅ Onboard I2C device map (TCA9554 0x20, AXP2101 0x34, BNO085 0x4B, PCF85063 0x51, QMI8658 0x6B)
- ✅ ⚠️ TCA9554 must init before LCD (critical boot sequence)
- ✅ IMU driver (BNO085, SH2_LINEAR_ACCELERATION, gravity subtracted regardless of mount angle)
- ✅ OBD-II BLE (GATT FFF0/FFF1/FFF2, AT init sequence, 010D1 parsing)
- ✅ ⚠️ 2023 Tucson: use 010D speed (not 010C RPM) for driving detection
- ✅ Ring log storage (32-byte samples, LittleFS or microSD)
- ✅ LVGL UI (4-tile tileview: gauge, graph, logs, status)
- ✅ Wi-Fi upload to Home Assistant
- ✅ Battery management (AXP2101 SOC via I2C)
- ✅ ⚠️ AXP2101 battery safety warning (do not use BAT/J7 with LiFePO4)
- ✅ Error handling & fallbacks
- ✅ Boot sequence & testing checklist

**Use this for:** Understanding firmware flow, state machine, sensor specs, BLE protocol

---

### **2. Home Assistant Integration**
**[HOMEASSISTANT_INTEGRATION.md](/root/HOMEASSISTANT_INTEGRATION.md)** (~23 KB)

Covers:
- ✅ Webhook receiver architecture
- ✅ Trip payload JSON schema (with samples)
- ✅ File-based storage (/config/car_telemetry/)
- ✅ SQLite integration (optional, for queries)
- ✅ Template sensors (last trip stats)
- ✅ Python scripts (trip persistence, InfluxDB sync)
- ✅ Lovelace dashboard cards
- ✅ Automations (high-accel alerts, archiving)
- ✅ REST API examples
- ✅ Security & encryption
- ✅ Deployment steps

**Use this for:** Home Assistant backend setup, webhook configuration, automations

---

### **3. Enclosure & Mount Design**
**[ENCLOSURE_DESIGN_PART1.md](/root/ENCLOSURE_DESIGN_PART1.md)** (~19 KB)
**[ENCLOSURE_DESIGN_PART2.md](/root/ENCLOSURE_DESIGN_PART2.md)** (~20 KB)
**[ENCLOSURE_QUICKREF.md](/root/ENCLOSURE_QUICKREF.md)** (~11 KB)

Part 1 covers:
- ✅ Design philosophy & constraints
- ✅ Component stack (front to back, 30mm total)
- ✅ Detailed dimensions & clearances
- ✅ IMU orientation & mounting
- ✅ Power bay layout (battery, charger, MOSFET)
- ✅ Ventilation & thermal design
- ✅ Quick-release ball socket interface
- ✅ Vehicle-specific mounting (Tucson friction pad, Legacy wedge clip)
- ✅ Solar panel integration & cable routing
- ✅ Assembly instructions (13 steps)

Part 2 covers:
- ✅ CAD specifications (all 4 3D-printable parts)
- ✅ 3D printing parameters (nozzle temp, infill, supports)
- ✅ Post-processing workflow (sanding, finishing)
- ✅ Component sourcing & BOM (~$130–180 per unit)
- ✅ Thermal & mechanical analysis
- ✅ Testing & verification checklist
- ✅ Future design iterations

Quick Reference covers:
- ✅ Executive summary of key specs
- ✅ Printing workflow & parameters
- ✅ Assembly timeline
- ✅ Next steps checklist

**Use these for:** 3D CAD design, enclosure specifications, assembly instructions

---

### **4. Component Sourcing**
**[COMPONENT_SOURCING.md](/root/COMPONENT_SOURCING.md)** (~19 KB)

Covers:
- ✅ All components with supplier links (Amazon, AliExpress, Adafruit, etc.)
- ✅ Part numbers and costs
- ✅ Lead times and delivery estimates
- ✅ Procurement checklist (Phase 1, 2, 3)
- ✅ Total cost breakdown ($168–262 per unit)
- ✅ Regional supplier guide (USA, EU, Asia-Pacific)
- ✅ Risk mitigation & substitutions
- ✅ 3D printing service comparisons
- ✅ Testing & verification upon receipt
- ✅ FAQ (14 common questions)
- ✅ Money-saving tips

**Use this for:** Detailed component selection, supplier comparison, risk management

---

### **5. Quick Shopping List**
**[QUICK_SHOPPING_LIST.md](/root/QUICK_SHOPPING_LIST.md)** (~8 KB)

Covers:
- ✅ Copy-paste Amazon links (Phase 1, 23 items)
- ✅ Copy-paste AliExpress links (Phase 2, 4 items)
- ✅ 3D printing service options (Phase 3)
- ✅ Minimum parts for bench testing ($128)
- ✅ Checklist format (check off as you order)
- ✅ Procurement timeline

**Use this for:** Actually ordering components (direct links ready to click)

---

### **6. Sourcing README & Overview**
**[SOURCING_README.md](/root/SOURCING_README.md)** (~10 KB)
**[SOURCING_OVERVIEW.txt](/root/SOURCING_OVERVIEW.txt)** (ASCII guide)

Covers:
- ✅ Quick-start guide (what to order today)
- ✅ Total cost & timeline summary
- ✅ Getting started checklist
- ✅ Common Q&A
- ✅ Procurement verification
- ✅ Next steps in order

**Use these for:** Quick reference, project overview, getting started

---

## 🎯 Where to Start

### **If you want to understand the whole project:**
1. Read **Car_Telemetry_Display_Project_Spec.md** (5 min)
2. Skim **FIRMWARE_ARCHITECTURE.md** (10 min)
3. Skim **HOMEASSISTANT_INTEGRATION.md** (10 min)
4. Review **ENCLOSURE_QUICKREF.md** (5 min)
5. Check **SOURCING_OVERVIEW.txt** (5 min)

**Total: ~35 min to understand the full system**

---

### **If you're ready to build:**
1. Open **QUICK_SHOPPING_LIST.md**
2. Copy Phase 1 links → Add to Amazon cart
3. Checkout → ~$180–190, arrives 2–5 days
4. While waiting, read **FIRMWARE_ARCHITECTURE.md** (deep dive)
5. By Week 2, order Phase 3 (3D printing)
6. By Week 4, deploy system in vehicle

**Timeline: 4 weeks from order to working system**

---

### **If you need details on specific topics:**

| Topic | Document | Section |
|-------|----------|---------|
| **What's the firmware design?** | FIRMWARE_ARCHITECTURE.md | 1–9 |
| **How does Home Assistant work?** | HOMEASSISTANT_INTEGRATION.md | 2–7 |
| **How do I build the enclosure?** | ENCLOSURE_DESIGN_PART2.md | 9–15 |
| **Which components to buy?** | COMPONENT_SOURCING.md | 1–7 |
| **What are the actual links?** | QUICK_SHOPPING_LIST.md | Copy links |
| **What if something goes wrong?** | COMPONENT_SOURCING.md | Section 11 (Risk mitigation) |
| **How much does this cost?** | SOURCING_OVERVIEW.txt | "Cost Summary" |
| **Can I substitute a component?** | COMPONENT_SOURCING.md | Section 11 |

---

## 📋 Checklists Ready to Use

### **Pre-Ordering Checklist**
- [ ] Confirm vehicle is 2023 Tucson or 2015 Legacy
- [ ] Have soldering iron + solder available
- [ ] Home Assistant running and accessible
- [ ] Home Wi-Fi 2.4 GHz is available
- [ ] 3D printer or makerspace access confirmed

### **Phase 1 (Amazon) Ordering**
- [ ] Open QUICK_SHOPPING_LIST.md
- [ ] Copy 23 links into shopping cart
- [ ] Review quantities (1 of each unless noted)
- [ ] Checkout (~$180–190)
- [ ] Expect delivery in 2–5 days

### **Upon Receipt (Phase 1)**
- [ ] Display powers on and shows graphics (after TCA9554 init)
- [ ] I2C scan confirms: 0x18, 0x20, 0x34, 0x4B, 0x51 (and 0x6B for onboard QMI8658)
- [ ] Battery measures 3.2V ±0.1V
- [ ] Solar panel outputs 5–6V in sunlight
- [ ] All items accounted for

### **Bench Testing (Week 1)**
- [ ] Connect display to USB-C
- [ ] Load test firmware; verify TCA9554 (0x20) initialized before LCD
- [ ] Read BNO085 (0x4B) linear accel via serial monitor (should be ~0 m/s² at rest)
- [ ] Configure Home Assistant webhook URL
- [ ] Verify Wi-Fi network is 2.4 GHz

### **3D Printing (Week 2)**
- [ ] Download CAD/STL files
- [ ] Upload to printing service (Prusa, MakerSpace, Shapeways)
- [ ] Confirm delivery date
- [ ] Place order

### **Assembly (Week 3)**
- [ ] Post-process 3D parts (sand, finish)
- [ ] Assemble electronics in bench test
- [ ] Stack components into enclosure
- [ ] Verify all mounting holes align
- [ ] Test backlight GPIO 6 (LOW=off, HIGH=on)

### **Vehicle Deployment (Week 4)**
- [ ] Install friction pad (Tucson) or wedge clip (Legacy)
- [ ] Route solar panel to windshield frit band
- [ ] Mount display on quick-release ball socket
- [ ] Configure Wi-Fi + Home Assistant webhook
- [ ] Flash firmware to ESP32-S3
- [ ] Test trip logging on first drive

---

## 💰 Cost Summary

| Component | Cost |
|-----------|------|
| Phase 1: Electronics & Hardware | $180–190 |
| Phase 2: Power ICs & Connectors | $13 |
| Phase 3: 3D Printing | $15–80 |
| **TOTAL** | **$208–283** |
| **Realistic Budget** | **$220** |

**Cost per unit decreases with volume** (batch 5+ saves ~15%)

---

## ⏱️ Timeline

```
Week 1:  Order components (all 3 phases begin in parallel)
Week 2:  Bench-test electronics
Week 3:  Receive 3D prints, assemble enclosure
Week 4:  Deploy in vehicle, verify data upload
```

**Total: 4 weeks from order to working system**

---

## 🚗 Vehicle Support

✅ **2023 Hyundai Tucson** (all trims including Hybrid/PHEV)
- OBD-II: ISO 15765-4 (CAN 11/500)
- PID 010D (Vehicle Speed)
- Mounting: Friction pad on flat dash shelf

✅ **2015 Subaru Legacy** (all trims)
- OBD-II: ISO 15765-4 (CAN 11/500)
- PID 010D (Vehicle Speed)
- Mounting: Wedge clip in A-pillar trim seam

---

## 🔧 Key Design Features

| Feature | Benefit |
|---------|---------|
| **Deep Sleep (10–20 µA)** | 24+ hour garage standby on 1500 mAh LiFePO4 |
| **BNO085 INT on GPIO 17** | Wake instantly on motion; RTC-capable ext0/ext1 wake |
| **Ring Log to Flash** | Local storage persists without SD card |
| **BLE OBD-II** | No wires across dash; Veepeak auto-sleeps when vehicle off |
| **Solar Panel** | Charges during day; extends standby to 48+ hours |
| **Quick-Release Mount** | Swap between vehicles in 10 seconds |
| **Passive Thermal** | No fans; ventilation slots keep components cool |
| **Home Assistant Integration** | Cloud-free data storage, local automations |
| **AXP2101 Power Manager** | Onboard PMIC handles display rails + battery SOC |

---

## 🎯 Next Action

**Pick one:**

### **Option A: Quick Start (Do This Now)**
→ Open **QUICK_SHOPPING_LIST.md**
→ Copy Phase 1 Amazon links
→ Add to cart & checkout
→ Arrive in 2–5 days

### **Option B: Learn More First**
→ Read **FIRMWARE_ARCHITECTURE.md** (understand firmware)
→ Read **HOMEASSISTANT_INTEGRATION.md** (understand backend)
→ Read **ENCLOSURE_DESIGN_PART1.md** (understand hardware)
→ Then proceed with Option A

### **Option C: Plan & Schedule**
→ Review **SOURCING_OVERVIEW.txt** (cost & timeline)
→ Check **COMPONENT_SOURCING.md** (supplier options)
→ Schedule meetings with hardware team
→ Create procurement project plan
→ Then proceed with Option A

---

## 📞 Support & Questions

**General Project Questions:**
→ Refer to **Car_Telemetry_Display_Project_Spec.md**

**Firmware Questions:**
→ See **FIRMWARE_ARCHITECTURE.md**

**Home Assistant Questions:**
→ See **HOMEASSISTANT_INTEGRATION.md**

**Enclosure/CAD Questions:**
→ See **ENCLOSURE_DESIGN_PART1.md** or **PART2.md**

**Component/Sourcing Questions:**
→ See **COMPONENT_SOURCING.md** Section 14 (FAQ)

**Shopping Links:**
→ See **QUICK_SHOPPING_LIST.md**

---

## ✅ Project Completion Checklist

- [x] Project specification defined
- [x] Firmware architecture designed
- [x] Home Assistant integration planned
- [x] Enclosure & mount designed (CAD-ready)
- [x] Components sourced & verified
- [x] Complete documentation created
- [ ] Firmware code written (you do this)
- [ ] Home Assistant automations configured (you do this)
- [ ] CAD models created in Fusion 360 / FreeCAD (you do this)
- [ ] Components ordered & received (you do this)
- [ ] Enclosure 3D printed (you do this)
- [ ] Electronics assembled & tested (you do this)
- [ ] Installed in vehicle (you do this)
- [ ] First test drive! 🚗📊

---

**Last updated: 2026-12-25**
**All files ready for download and sharing with your hardware team.**

