// ═══════════════════════════════════════════════════════════════════════════════
// rear_shell.scad — Part 2: Rear Shell with Vents & Ball Mount Boss
// Waveshare ESP32-S3-Touch-LCD-3.5 Solar Telemetry Enclosure
// Print face-up. ASA @ 250°C/100°C. 3 perimeters. 20% gyroid infill.
// ═══════════════════════════════════════════════════════════════════════════════

$fn = 48;

// ── Enclosure Dimensions ──────────────────────────────────────────────────────
enc_w        = 85;
enc_h        = 100;
enc_d        = 34;
wall         = 2.5;
corner_r     = 4;

// ── 18650 Battery Bay ─────────────────────────────────────────────────────────
batt_d       = 18.6;   // battery diameter + 0.1mm clearance
batt_l       = 66;     // battery length + 0.5mm clearance

// ── Rear Vents ────────────────────────────────────────────────────────────────
vent_w       = 2;      // vent slot width
vent_count   = 5;      // number of vent slots per side
vent_len     = 15;     // vent slot length

// ── Ball Mount Boss ───────────────────────────────────────────────────────────
boss_od      = 20;     // boss outer diameter
boss_h       = 8;      // boss height protruding outward
m4_d         = 4.5;    // M4 bolt clearance hole
m4_nut_d     = 8.1;    // M4 nut flat-to-flat + clearance (countersink hex)
m4_nut_h     = 3.5;    // M4 nut height

// ── Snap Tab Receivers ────────────────────────────────────────────────────────
snap_w       = 6;
snap_slot_d  = 1.2;    // slightly larger than tab tooth
snap_slot_h  = 2.5;

// ── Derived ───────────────────────────────────────────────────────────────────
half_d       = enc_d / 2;

module rounded_rect(w, h, d, r) {
    hull() {
        for (xi = [-1, 1], yi = [-1, 1])
            translate([xi * (w/2 - r), yi * (h/2 - r), 0])
                cylinder(r=r, h=d);
    }
}

module rounded_rect_shell(w, h, d, r, t) {
    difference() {
        rounded_rect(w, h, d, r);
        translate([0, 0, t])
            rounded_rect(w - 2*t, h - 2*t, d, r - t > 1 ? r - t : 1);
    }
}

module vent_slots() {
    // 5 horizontal slots on left and right side walls
    vent_spacing = (enc_h * 0.6) / (vent_count + 1);
    for (vi = [1 : vent_count]) {
        y_pos = -enc_h * 0.1 + vi * vent_spacing;
        for (sx = [-1, 1])
            translate([sx * (enc_w/2), y_pos, half_d * 0.4])
                cube([wall * 3, vent_len, vent_w], center=true);
    }
}

module ball_mount_boss() {
    // Outward boss on rear face centered
    translate([0, 0, -boss_h]) {
        difference() {
            cylinder(d=boss_od, h=boss_h);
            // M4 through-hole
            translate([0, 0, -1])
                cylinder(d=m4_d, h=boss_h + 2);
            // Hex nut countersink on interior (top) side
            translate([0, 0, boss_h - m4_nut_h])
                cylinder(d=m4_nut_d, h=m4_nut_h + 1, $fn=6);
        }
    }
}

module battery_bay() {
    // Recessed pocket for 18650 cradle insert, bottom-center
    bw = batt_l + 4;
    bd = batt_d + 4;
    bh = batt_d / 2 + 2;
    translate([0, -enc_h * 0.15, wall]) {
        cube([bw, bd, bh + 1], center=true);
        // Cable routing channel from bay toward center
        translate([0, bd/2, 0])
            cube([6, enc_h * 0.4, 3], center=true);
    }
}

module snap_receivers() {
    // Matching receiver slots for bezel snap tabs
    slot_positions = [
        [ enc_w/2 - wall,  enc_h/4],
        [ enc_w/2 - wall, -enc_h/4],
        [-enc_w/2 + wall,  enc_h/4],
        [-enc_w/2 + wall, -enc_h/4]
    ];
    for (pos = slot_positions)
        translate([pos[0], pos[1], half_d - snap_slot_h])
            cube([snap_slot_d * 2, snap_w, snap_slot_h + 1], center=true);
}

module rear_shell() {
    difference() {
        union() {
            // Rear face plate
            translate([0, 0, -wall/2])
                rounded_rect(enc_w, enc_h, wall, corner_r);
            // Walls extending forward half the depth
            translate([0, 0, 0])
                rounded_rect_shell(enc_w, enc_h, half_d, corner_r, wall);
            // Ball mount boss (protruding outward, below Z=0)
            ball_mount_boss();
        }
        // Rear vent slots
        vent_slots();
        // Battery bay pocket on interior
        battery_bay();
        // M4 through-hole in rear face
        translate([0, 0, -wall - 1])
            cylinder(d=m4_d, h=wall + 2);
        // Snap receivers
        snap_receivers();
    }
}

rear_shell();
