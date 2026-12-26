# Quick Shopping List — Car Telemetry Display

## Instant Copy-Paste Shopping Links

### **PHASE 1: Amazon (Order Today — Arrive 2–5 Days)**

#### Display & Microcontroller
1. **✅ PURCHASED: Waveshare ESP32-S3-Touch-LCD-3.5**
   - Amazon: https://www.amazon.com/dp/B0F3WS2W5R (ASIN: **B0F3WS2W5R**)
   - Cost: ~$55 | Qty: 1
   - **Specs:** 3.5" IPS 320×480, ESP32-S3R8, 16 MB Flash, 8 MB Octal PSRAM, ST7796+FT6336, Wi-Fi+BT5 LE
   - **Note:** "3.5" (not "3.5B") — ST7796 (SPI) + FT6336 touch. Check PCB silkscreen.
   - ⚠️ **TCA9554 (0x20) MUST be initialized before LCD or screen stays in reset**

2. **USB-C Cable (2m)**
   - Amazon: https://www.amazon.com/s?k=USB-C+cable+2m+braided (ASIN: B07VFDRWFV)
   - Cost: ~$6 | Qty: 1

#### Sensors & OBD-II
3. **✅ PURCHASED: EC Buying BNO085 IMU**
   - Amazon: https://www.amazon.com/dp/B0CDGZMLPP (ASIN: **B0CDGZMLPP**)
   - Cost: ~$18 | Qty: 1
   - **Wiring:** SDA→GPIO8, SCL→GPIO7, INT→GPIO17 (deep sleep wake), RST→GPIO21, VCC→3V3
   - **I2C Address:** 0x4B (default)
   - **Library:** `Adafruit_BNO08x`

4. **✅ PURCHASED: Veepeak OBDCheck BLE Adapter**
   - Amazon: https://www.amazon.com/dp/B073XKQQQW (ASIN: **B073XKQQQW**)
   - Cost: ~$32 | Qty: 1 (buy 2 if supporting 2 vehicles)
   - **GATT:** Service 0xFFF0, Write 0xFFF2, Notify 0xFFF1
   - ⚠️ **2023 Tucson:** Use `010D` speed (not `010C` RPM) for driving detection

5. **I2C Sensor Cable (1m, Dupont F-F)**
   - Amazon: https://www.amazon.com/s?k=Dupont+cable+female+female+1m (ASIN: B08F7N6KP5)
   - Cost: ~$5 | Qty: 1

#### Power & Charging
6. **✅ PURCHASED: LiFePO4 1500mAh 2-Pack**
   - Amazon: https://www.amazon.com/dp/B0F487TTDY (ASIN: **B0F487TTDY**)
   - Cost: ~$14 | Qty: 1 (2-pack)
   - ⚠️ **CRITICAL: DO NOT plug into Waveshare BAT/J7 connector** — AXP2101 defaults to 4.2V Li-Ion charging; LiFePO4 max is 3.65V. Use external CN3058 charger or 3V3 rail integration.

7. **ShillehTek 6V 3W Solar Panel (110×162mm)** ✅ PURCHASED
   - Amazon: https://www.amazon.com/s?k=ShillehTek+6V+3W+Solar+Panel
   - Cost: ~$18 | Qty: 1
   - Vmp: 6.0V | Voc: ~7.2V | Imp: 500mA | Pmax: 3W
   - ⚠️ **DO NOT connect directly to Waveshare USB-C/VBUS** — Voc 7.2V exceeds 5V USB rating
   - ✅ Must feed through CN3058 LiFePO4 charge controller (500mA rated, matches panel)

#### Fasteners & Hardware
8. **Nylon M2.5 Screws (20 pack, 10–15mm)**
   - Amazon: https://www.amazon.com/s?k=nylon+M2.5+screw+10mm+pack (ASIN: B08FDD3PJY)
   - Cost: ~$4 | Qty: 1

10. **Nylon M3 Screws (10 pack, 10–15mm)**
    - Amazon: https://www.amazon.com/s?k=nylon+M3+screw+10mm+pack (ASIN: B08FDD3G2X)
    - Cost: ~$3 | Qty: 1

11. **Brass Standoffs (M2.5, 8mm, Female-Female, 4 pack)**
    - Amazon: https://www.amazon.com/s?k=brass+standoff+M2.5+8mm (ASIN: B07JBP4L7P)
    - Cost: ~$4 | Qty: 1

12. **M4 Stainless Bolt + Nylon Nut (20mm)**
    - Amazon: https://www.amazon.com/s?k=M4+stainless+bolt+20mm+nylon+nut (ASIN: B08FGT8K4X)
    - Cost: ~$2 | Qty: 1

#### Adhesives & Tape
13. **3M VHB 4910 Tape (2mm, adhesive-backed, 1m roll)**
    - Amazon: https://www.amazon.com/s?k=3M+VHB+4910+tape (ASIN: B008JF2QJE)
    - Cost: ~$6 | Qty: 1

14. **3M VHB 5952 High-Temp Automotive Tape (1m roll)**
    - Amazon: https://www.amazon.com/s?k=3M+VHB+5952+automotive+tape (ASIN: B00M2F9FVQ)
    - Home Depot: https://www.homedepot.com/s?q=3M+VHB+5952
    - Cost: ~$8 | Qty: 1 (for wedge clip installation)

15. **Double-Sided Foam Tape (2mm, self-adhesive, 10m roll)**
    - Amazon: https://www.amazon.com/s?k=double-sided+foam+tape+2mm (ASIN: B0829VR1R4)
    - Cost: ~$6 | Qty: 1

16. **Silicone Adhesive (Clear, 100ml tube)**
    - Amazon: https://www.amazon.com/s?k=silicone+adhesive+automotive+clear (ASIN: B00M2YYD1U)
    - Cost: ~$5 | Qty: 1

#### Electronics Components
17. **Resistor Assortment (1/4W, 1Ω–1MΩ, 100+ pcs)**
    - Amazon: https://www.amazon.com/s?k=resistor+assortment+100pcs+1ohm+1mohm (ASIN: B0BXGM8YSL)
    - Cost: ~$8 | Qty: 1

18. **Capacitor Assortment (Ceramic & Electrolytic, 100+ pcs)**
    - Amazon: https://www.amazon.com/s?k=capacitor+assortment+kit+100pcs (ASIN: B081RCDJJK)
    - Cost: ~$7 | Qty: 1

19. **Perfboard (2×3cm, single-sided, 5 pack)**
    - Amazon: https://www.amazon.com/s?k=perfboard+2x3cm+5pack (ASIN: B00V1VT6ZC)
    - Cost: ~$5 | Qty: 1

20. **Lead-Free Solder (1mm, 100g spool) + Flux Pen**
    - Amazon: https://www.amazon.com/s?k=lead-free+solder+1mm+100g+flux (ASIN: B07BTZN2LK)
    - Cost: ~$6 | Qty: 1

#### Cable Management
21. **Velcro Cable Ties (Reusable, 20×1cm, pack of 20)**
    - Amazon: https://www.amazon.com/s?k=velcro+cable+ties+reusable+pack (ASIN: B00E1GHE04)
    - Cost: ~$6 | Qty: 1

22. **JST PH 2-Pin Connector Set (5 pairs, 2.0mm pitch)**
    - Amazon: https://www.amazon.com/s?k=JST+PH+2-pin+connector+2.0mm (ASIN: B07BTZN2LK)
    - Cost: ~$5 | Qty: 1

#### Mounting Interface
23. **17mm GoPro Ball Socket Mount**
    - Amazon: https://www.amazon.com/s?k=GoPro+ball+socket+17mm+quick+release (ASIN: B07Y8NN8VK)
    - Cost: ~$5 | Qty: 1

---

**Phase 1 Subtotal: ~$191–201** ✅

**Add all 23 items to cart now. Expected delivery: 3–7 days.**

---

### **PHASE 2: AliExpress (Order This Week — Arrive 2–4 Weeks)**

#### Power Charging IC
24. **Comimark TP5000 Charger Module** ✅ PURCHASED
    - Amazon: https://www.amazon.com/dp/B07XM7WT5M (ASIN: B07XM7WT5M)
    - Cost: ~$8 (3-pack) | ✅ Already purchased
    - ⚠️ **Before connecting battery:** bridge 3.6V jumper, swap R100→R200 (500mA), add 1N5819 diode on solar `IN+`

#### MOSFETs & Diodes
25. **P-Channel MOSFET AO4407A (10 pack)**
    - AliExpress: https://www.aliexpress.com/w/wholesale-AO4407A-MOSFET.html
    - Cost: ~$1 | Qty: 1 | Lead time: 2–3 weeks

26. **Schottky Diode 1N5819 (10 pack)** ← NOW REQUIRED (not optional)
    - AliExpress: https://www.aliexpress.com/w/wholesale-1N5819-Schottky-diode.html
    - Cost: ~$1 | Qty: 1 | Lead time: 2–3 weeks
    - **Why:** Prevents battery back-feeding TP5000 input in dark garage

#### Connectors
27. **Micro-JST 2-Pin Connector Set (10 pairs)**
    - AliExpress: https://www.aliexpress.com/w/wholesale-Micro-JST-2-pin-connector.html
    - Cost: ~$3 | Qty: 1 | Lead time: 2–3 weeks

---

**Phase 2 Subtotal: ~$13** ✅

**Add to cart for checkout. Ships from China; expect 2–4 weeks.**

---

### **PHASE 3: 3D Printing (Order After Firmware Development)**

#### Option A: At-Home Printing (If You Have Printer)

28. **ASA Filament (1kg spool, 1.75mm)**
    - Prusa: https://shop.prusa3d.com/en/ASA (Prusament ASA Select ~$25)
    - Amazon: https://www.amazon.com/s?k=ASA+filament+1.75mm+1kg (~$20)
    - Cost: ~$20–25 | Qty: 1 | Lead time: 2–5 days
    - **Note:** Need ~200g for all 4 parts; 1kg allows for failed prints

#### Option B: Professional 3D Printing Service

**Choose ONE:**

29. **Prusa 3D (Official Prusa service)**
    - Website: https://prusa3d.com/en/prints/
    - Upload 4 STL files (bezel, spacer, shell, cradle)
    - Cost: ~$40–60 total | Lead time: 7–14 days
    - Quality: Excellent | Finish: Matte ready-to-use

30. **Local MakerSpace (Cheapest Option)**
    - Finder: https://www.techshoplocator.com/ or Google "[your city] makerspace 3D printing"
    - Cost: ~$15–25 total | Lead time: 3–7 days
    - Quality: Varies | Requires pickup

31. **Shapeways (Premium Option)**
    - Website: https://www.shapeways.com
    - Upload 4 STL files
    - Cost: ~$60–80 total | Lead time: 7–14 days
    - Quality: Professional | Finish: Nylon pre-finished

---

**Phase 3 Subtotal: $20–80** ✅

**Choose printing option; submit after firmware development (Week 2).**

---

## Minimum Parts for Bench Testing (Before 3D Printing)

If you want to **test electronics before committing to 3D printing**, order just these:

1. Waveshare ESP32-S3 3.5" Display — $55
2. Adafruit BNO085 IMU — $30
3. Veepeak OBDCheck BLE — $32
4. 18650 LiFePO4 cell — $7
5. USB-C cable — $6
6. I2C cable — $5
7. Resistor assortment — $8
8. Capacitor assortment — $7
9. Perfboard — $5
10. Solder — $6

**Bench Testing Subtotal: ~$139**

Gives you a working telemetry system to test firmware & Home Assistant integration before investing in 3D printing.

---

## Complete Shopping Summary

| Phase | Category | Cost | Timeline | Action |
|-------|----------|------|----------|--------|
| **1** | Amazon Fast | ~$191 | 2–5 days | ✅ Order NOW |
| **2** | AliExpress Slow | ~$13 | 2–4 weeks | Add to cart (slow shipping OK) |
| **3** | 3D Printing | $20–80 | Varies | Submit after firmware ready |
| | **TOTAL** | **$224–284** | **2–4 weeks** | |

---

## Checklist Before Placing Orders

- [ ] Confirm you own 2023 Tucson or 2015 Legacy (OBD-II compatible)
- [ ] Check you have soldering iron + solder available
- [ ] Verify Home Assistant instance is running and accessible
- [ ] Confirm home Wi-Fi 2.4 GHz network name + password ready
- [ ] Have 3D printer access or book makerspace slot for Week 2
- [ ] Download CAD files (STEP + STL) from project repository

---

## Pro Tips for Ordering

✅ **Do:**
- Create a shared wish list / spreadsheet (share with hardware team)
- Add extra fasteners to cart (always lose 1–2 screws during assembly)
- Order 2× Veepeak adapters if running 2 vehicles (saves swap logistics)
- Set calendar reminders for phase 2 & 3 order deadlines
- Take screenshots of product pages (prices change, listings disappear)

❌ **Don't:**
- Cheap out on the OBD-II adapter (Veepeak is proven reliable)
- Skip the LiFePO4 chemistry (critical for heat safety)
- Order all from AliExpress alone (too slow for prototyping)
- Forget adhesive tape (easy to miss, hard to substitute)

---

## Questions About Specific Components?

Refer back to **COMPONENT_SOURCING.md** Section 1–7 for:
- Detailed product specs
- Multiple supplier options
- Compatibility notes
- Quality trade-offs
- Thermal/electrical ratings

---

**Ready? Click the links above, add items to cart, and hit checkout!** 🛒

