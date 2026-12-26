import svgwrite

W, H = 1900, 980
dwg = svgwrite.Drawing('/tmp/wiring2.svg', size=(W, H))
dwg.add(dwg.rect((0,0),(W,H), fill='#1a1a2e'))  # dark background

# ── Colour palette ────────────────────────────────────────────────────────────
C_RED    = '#e63946'
C_BLACK  = '#333333'
C_BLUE   = '#4895ef'
C_AMBER  = '#f4a261'
C_WHITE  = '#f1faee'
C_GRAY   = '#adb5bd'
C_WARN   = '#ffd166'
BG       = '#1a1a2e'

BOX_SOLAR  = ('#1b4332','#2d6a4f')   # fill, stroke
BOX_DIODE  = ('#2d2d4a','#6c757d')
BOX_TP5000 = ('#1a3a4a','#4895ef')
BOX_BAT    = ('#2a1a4a','#7b2d8b')
BOX_WV     = ('#2a1a4a','#9b59b6')
BOX_IMU    = ('#1a3a1a','#52b788')

# Bus Y positions
PWR_Y  = 68    # top power bus
GND_Y  = 760   # bottom GND bus

def rr(x,y,w,h,fill,stroke,rx=8):
    dwg.add(dwg.rect((x,y),(w,h), fill=fill, stroke=stroke, stroke_width=2.5, rx=rx))

def txt(x,y,s,sz=13,anc='middle',wt='normal',col=C_WHITE):
    dwg.add(dwg.text(s, insert=(x,y), font_size=sz, font_family='Arial,sans-serif',
                     text_anchor=anc, font_weight=wt, fill=col))

def htxt(x,y,lines,sz=12,anc='middle',col=C_WHITE):
    for i,l in enumerate(lines):
        txt(x, y+i*(sz+4), l, sz=sz, anc=anc, col=col)

# ── Pin helpers (draw circle + return coordinate) ─────────────────────────────
def pin(x,y,col,r=5):
    dwg.add(dwg.circle((x,y),r=r, fill=col, stroke='white', stroke_width=1))
    return (x,y)

def junction(x,y,r=7):
    dwg.add(dwg.circle((x,y),r=r, fill=C_RED))

# ── Wire segments (orthogonal only) ──────────────────────────────────────────
def hwire(x1,y1,x2,y2,col,w=2.5):
    """Route H then V from (x1,y1) to (x2,y2)."""
    dwg.add(dwg.line((x1,y1),(x2,y1), stroke=col, stroke_width=w))
    if y1 != y2:
        dwg.add(dwg.line((x2,y1),(x2,y2), stroke=col, stroke_width=w))

def vwire(x1,y1,x2,y2,col,w=2.5):
    """Route V then H from (x1,y1) to (x2,y2)."""
    dwg.add(dwg.line((x1,y1),(x1,y2), stroke=col, stroke_width=w))
    if x1 != x2:
        dwg.add(dwg.line((x1,y2),(x2,y2), stroke=col, stroke_width=w))

def straight(x1,y1,x2,y2,col,w=2.5):
    dwg.add(dwg.line((x1,y1),(x2,y2), stroke=col, stroke_width=w))

# ── Power bus (horizontal red bar at top) ────────────────────────────────────
straight(100, PWR_Y, 1180, PWR_Y, C_RED, 3)
txt(640, PWR_Y-10, 'POSITIVE POWER BUS  (+)', sz=10, col=C_RED)

# ── GND bus ───────────────────────────────────────────────────────────────────
straight(100, GND_Y, 1760, GND_Y, '#555', 3)
txt(900, GND_Y+20, 'COMMON GROUND', sz=10, col=C_GRAY)

def gnd_drop(x, lbl, y_from=None):
    yf = y_from if y_from else GND_Y-10
    straight(x, yf, x, GND_Y, '#555', 2)
    dwg.add(dwg.circle((x,GND_Y), r=4, fill='#aaa'))
    txt(x, GND_Y+36, lbl, sz=9, col=C_GRAY)

# ═══════════════════════════════════════════════════════════════════════════════
# 1. SOLAR PANEL
# ═══════════════════════════════════════════════════════════════════════════════
SX,SY,SW,SH = 40, 160, 150, 260
rr(SX,SY,SW,SH, *BOX_SOLAR)
# Solar panel grid lines
for gy in range(SY+30, SY+SH-10, 30):
    straight(SX+10, gy, SX+SW-10, gy, '#2d6a4f', 1)
for gx in range(SX+10, SX+SW-5, 30):
    straight(gx, SY+30, gx, SY+SH-10, '#2d6a4f', 1)
txt(SX+SW//2, SY+16, 'ShillehTek', sz=12, wt='bold', col='#74c69d')
txt(SX+SW//2, SY+32, '6V / 3W Solar', sz=11, col='#95d5b2')
txt(SX+SW//2, SY+46, '110×162 mm', sz=10, col=C_GRAY)

S_OUTP_Y = SY + 110
S_OUTM_Y = SY + 170
txt(SX+SW-6, S_OUTP_Y+4, 'OUT+', sz=10, anc='end', col=C_RED)
txt(SX+SW-6, S_OUTM_Y+4, 'OUT−', sz=10, anc='end', col='#aaa')
p_S_OUTP = pin(SX+SW, S_OUTP_Y, C_RED)
p_S_OUTM = pin(SX+SW, S_OUTM_Y, '#aaa')

# Solar OUT+ → power bus (vertical up)
vwire(SX+SW, S_OUTP_Y, SX+SW, PWR_Y, C_RED)
# Solar OUT− → GND bus
gnd_drop(SX+SW, 'Solar\nOUT−', S_OUTM_Y)

# ═══════════════════════════════════════════════════════════════════════════════
# 2. 1N5819 DIODE  (inline on power bus)
# ═══════════════════════════════════════════════════════════════════════════════
DX = 240
DY = PWR_Y
# Diode symbol on the power bus
rr(DX-25, DY-14, 50, 28, '#2a2a4a', '#6c757d', rx=4)
# triangle body
dwg.add(dwg.polygon([(DX-14,DY-8),(DX+8,DY),(DX-14,DY+8)], fill=C_AMBER))
# bar
straight(DX+8, DY-8, DX+8, DY+8, C_AMBER, 2)
txt(DX, DY-20, '1N5819', sz=10, col=C_AMBER)
txt(DX, DY+28, 'Reverse\nprotection', sz=9, col=C_GRAY)

# ═══════════════════════════════════════════════════════════════════════════════
# 3. TP5000 CHARGER
# ═══════════════════════════════════════════════════════════════════════════════
TX,TY,TW,TH = 320, 140, 200, 300
rr(TX,TY,TW,TH, *BOX_TP5000)
txt(TX+TW//2, TY+20, 'TP5000', sz=15, wt='bold', col='#90e0ef')
txt(TX+TW//2, TY+37, 'Charger Module', sz=11, col='#caf0f8')
# instruction sub-labels
htxt(TX+TW//2, TY+58, ['• Bridge 3.6V jumper','  (LiFePO4 mode)','• Swap R100→R200','  for 500mA charge'],
     sz=10, col=C_GRAY)

T_INP_Y  = TY + 180
T_INM_Y  = TY + 230
T_BATP_Y = TY + 160
T_BATM_Y = TY + 220

txt(TX+6,       T_INP_Y+4,  'IN+',  sz=11, anc='start', col=C_RED)
txt(TX+6,       T_INM_Y+4,  'IN−',  sz=11, anc='start', col='#aaa')
txt(TX+TW-6,    T_BATP_Y+4, 'BAT+', sz=11, anc='end',   col=C_RED)
txt(TX+TW-6,    T_BATM_Y+4, 'BAT−', sz=11, anc='end',   col='#aaa')

p_T_INP  = pin(TX,     T_INP_Y,  C_RED)
p_T_INM  = pin(TX,     T_INM_Y,  '#aaa')
p_T_BATP = pin(TX+TW,  T_BATP_Y, C_RED)
p_T_BATM = pin(TX+TW,  T_BATM_Y, '#aaa')

# TP5000 IN+ ← power bus (vertical down from PWR_Y)
vwire(TX, PWR_Y, TX, T_INP_Y, C_RED)
# TP5000 IN− → GND
gnd_drop(TX, 'TP5000\nIN−', T_INM_Y)
# TP5000 BAT− → GND
gnd_drop(TX+TW, 'TP5000\nBAT−', T_BATM_Y)
# TP5000 BAT+ → power bus
vwire(TX+TW, T_BATP_Y, TX+TW, PWR_Y, C_RED)

# ═══════════════════════════════════════════════════════════════════════════════
# 4. BATTERY
# ═══════════════════════════════════════════════════════════════════════════════
BX,BY,BW,BH = 600, 180, 140, 240
rr(BX,BY,BW,BH, '#2e1065','#9b59b6')
txt(BX+BW//2, BY+22, 'LiFePO4', sz=13, wt='bold', col='#c77dff')
txt(BX+BW//2, BY+38, '18650 Cell', sz=12, col='#e0aaff')
txt(BX+BW//2, BY+54, '3.2V / 1500mAh', sz=10, col=C_GRAY)
# battery symbol
rr(BX+30, BY+90, BW-60, 90, '#3c1a6e','#9b59b6', rx=6)
straight(BX+BW//2-12, BY+88, BX+BW//2-12, BY+82, '#c77dff', 4)  # + post
straight(BX+BW//2+12, BY+88, BX+BW//2+12, BY+82, '#c77dff', 2)  # - post
txt(BX+BW//2-12, BY+78, '+', sz=12, wt='bold', col=C_RED)
txt(BX+BW//2+12, BY+78, '−', sz=12, col='#aaa')

# Battery + and - top/bottom terminals
BAT_P_X = BX + BW//2 - 15
BAT_M_X = BX + BW//2 + 15
p_BAT_P = pin(BAT_P_X, BY, C_RED)
p_BAT_M = pin(BAT_M_X, BY, '#aaa')

# Battery + → power bus
vwire(BAT_P_X, BY, BAT_P_X, PWR_Y, C_RED)
junction(BAT_P_X, PWR_Y)   # Y-splice junction on power bus

# Battery − → GND
gnd_drop(BAT_M_X, 'Battery\n−', BY)

# Y-splice labels
txt(BAT_P_X, PWR_Y-18, '★ Y-SPLICE (+)', sz=9, col=C_RED)
txt(BAT_M_X, GND_Y+52, '★ Y-SPLICE (−)', sz=9, col='#aaa')

# ═══════════════════════════════════════════════════════════════════════════════
# 5. WAVESHARE
# ═══════════════════════════════════════════════════════════════════════════════
WX,WY,WW,WH = 840, 80, 320, 600
rr(WX,WY,WW,WH, '#1e1140','#9b59b6')
txt(WX+WW//2, WY+20, 'Waveshare', sz=14, wt='bold', col='#c77dff')
txt(WX+WW//2, WY+36, 'ESP32-S3-Touch-LCD-3.5', sz=11, col='#e0aaff')
txt(WX+WW//2, WY+50, '(AXP2101 PMIC onboard)', sz=10, col=C_GRAY)

# Warning box
rr(WX+12, WY+58, WW-24, 70, '#3d1a00','#f4a261', rx=5)
htxt(WX+WW//2, WY+72,
     ['⚠ PMU.disableCharge() every boot',
      'AXP2101 defaults to 4.2V Li-Ion',
      '—damages LiFePO4 (max 3.65V)'],
     sz=10, col='#f4a261')

# MX1.25 connector (left side)
txt(WX+8, WY+150, 'MX1.25', sz=10, anc='start', col=C_GRAY)
WV_BATP_Y = WY + 165
WV_BATM_Y = WY + 200
txt(WX+6, WV_BATP_Y+4, 'BAT+', sz=11, anc='start', col=C_RED)
txt(WX+6, WV_BATM_Y+4, 'GND', sz=11,  anc='start', col='#aaa')
p_WV_BATP = pin(WX, WV_BATP_Y, C_RED)
p_WV_BATM = pin(WX, WV_BATM_Y, '#aaa')

# Waveshare BAT+ ← power bus
vwire(WX, PWR_Y, WX, WV_BATP_Y, C_RED)
junction(WX, PWR_Y)   # another Y-splice junction

# Waveshare GND → GND bus
gnd_drop(WX, 'Waveshare\nGND', WV_BATM_Y)

# I2C/Sensor header (right side) — 6 signal pins
txt(WX+WW-8, WY+244, 'I2C / Sensor Header', sz=10, anc='end', col=C_GRAY)

SIG_NAMES_WV = ['3.3V OUT','GND','GPIO 8  (SDA)','GPIO 7  (SCL)','GPIO 17 (INT)','GPIO 21 (RST)']
SIG_COLS     = [C_RED, '#aaa', C_BLUE, C_BLUE, C_AMBER, C_AMBER]
SIG_Y0       = WY + 265
SIG_DY       = 56

WV_SIG_PINS = []
for i,(nm,col) in enumerate(zip(SIG_NAMES_WV, SIG_COLS)):
    py = SIG_Y0 + i*SIG_DY
    txt(WX+WW-9, py+4, nm, sz=11, anc='end', col=col)
    WV_SIG_PINS.append(pin(WX+WW, py, col))

# ═══════════════════════════════════════════════════════════════════════════════
# 6. BNO085 — align signal pins to EXACT same Y as Waveshare
# ═══════════════════════════════════════════════════════════════════════════════
IX = 1340
IY = SIG_Y0 - 70   # top of BNO085 box, so first pin is at SIG_Y0
IW, IH = 260, (SIG_DY*6 + 140)
rr(IX,IY,IW,IH, '#0d2818','#52b788')
txt(IX+IW//2, IY+20, 'GY-BNO08X', sz=14, wt='bold', col='#74c69d')
txt(IX+IW//2, IY+36, '9-DoF IMU', sz=12, col='#95d5b2')
txt(IX+IW//2, IY+50, 'I2C address: 0x4B', sz=11, col=C_GRAY)

SIG_NAMES_IMU = ['UCC','GND','SDA','SCL','INT','RST']
IMU_SIG_PINS = []
for i,(nm,col) in enumerate(zip(SIG_NAMES_IMU, SIG_COLS)):
    py = SIG_Y0 + i*SIG_DY   # SAME Y as Waveshare pins
    txt(IX+8, py+4, nm, sz=12, anc='start', col=col, wt='bold')
    IMU_SIG_PINS.append(pin(IX, py, col, r=5))

# Note: unused pins
txt(IX+IW//2, IY+IH-28, 'ADD / CS / PS1 / PS0 / BOOT:', sz=9, col='#555')
txt(IX+IW//2, IY+IH-14, 'leave unconnected', sz=9, col='#555')

# BNO085 GND → GND bus
gnd_drop(IX, 'BNO085\nGND', IMU_SIG_PINS[1][1])

# ═══════════════════════════════════════════════════════════════════════════════
# 7. SIGNAL WIRES — purely horizontal (same Y guaranteed)
# ═══════════════════════════════════════════════════════════════════════════════
# Small horizontal offset labels between the boxes
MID_X = (WX+WW + IX) // 2

for i, (wp, ip, col, lbl) in enumerate(zip(WV_SIG_PINS, IMU_SIG_PINS, SIG_COLS,
        ['3.3V → UCC', 'GND → GND', 'SDA → SDA', 'SCL → SCL',
         'INT (wake-on-motion)', 'RST'])):
    # Purely horizontal wire
    straight(wp[0], wp[1], ip[0], ip[1], col, 2.5)
    # Mid-label
    txt(MID_X, wp[1]-5, lbl, sz=9, col=col)

# ═══════════════════════════════════════════════════════════════════════════════
# 8. WARNING / NOTES BOX
# ═══════════════════════════════════════════════════════════════════════════════
rr(40, GND_Y+50, W-80, 110, '#1a0a00','#f4a261', rx=10)
txt(W//2, GND_Y+70, '⚠  AXP2101 SAFETY: PMU.disableCharge() must run at EVERY boot.',
    sz=13, wt='bold', col=C_WARN)
txt(W//2, GND_Y+90,
    'AXP2101 defaults to 4.2V Li-Ion charging — this WILL damage the LiFePO4 cell (max 3.65V).',
    sz=12, col='#ffd166')
txt(W//2, GND_Y+108,
    'The TP5000 handles all charging externally at 3.6V. Never connect solar panel to Waveshare USB-C or VBUS (Voc ~7.2V).',
    sz=11, col='#f4a261')
txt(W//2, GND_Y+128,
    '⚠  Verify MX1.25 connector polarity with a multimeter before first connection.',
    sz=12, wt='bold', col=C_WARN)

# ═══════════════════════════════════════════════════════════════════════════════
# 9. LEGEND
# ═══════════════════════════════════════════════════════════════════════════════
LY = GND_Y + 178
rr(40, LY-14, W-80, 40, '#111125','#444', rx=6)
items = [(C_RED,'Red = Power / Positive'),(C_GRAY,'Gray = Ground'),(C_BLUE,'Blue = I2C (SDA/SCL)'),(C_AMBER,'Amber = GPIO Signal')]
for i,(col,desc) in enumerate(items):
    ox = 100 + i*440
    straight(ox, LY+8, ox+40, LY+8, col, 4)
    txt(ox+50, LY+12, desc, sz=11, anc='start', col=C_WHITE)

dwg.save()
print("Done → /tmp/wiring2.svg")
