// ═══════════════════════════════════════════════════════════════════════════════
// Solar Telemetry Enclosure — Full Assembly Preview
// Waveshare ESP32-S3-Touch-LCD-3.5 (ASIN: B0F3WS2W5R)
// Print each part separately — see individual .scad files
// Material: ASA | Nozzle: 250°C | Bed: 100°C | Infill: 20% gyroid
// Part 1: bezel.scad          (print face-down)
// Part 2: rear_shell.scad     (print face-up)
// Part 3: spacer.scad         (print flat)
// Part 4: battery_cradle.scad (print opening-up)
// ═══════════════════════════════════════════════════════════════════════════════

$fn = 48;

// ── Enclosure Dimensions ──────────────────────────────────────────────────────
enc_w        = 85;
enc_h        = 100;
enc_d        = 34;
wall         = 2.5;
corner_r     = 4;

disp_w       = 54;
disp_h       = 72;
disp_recess  = 2;
disp_corner_r = 2;

hood_h       = 12;
hood_angle   = 28;

pcb_w        = 72.5;
pcb_h        = 94.5;
pcb_boss_h   = 3;
pcb_boss_d   = 5;
pcb_hole_d   = 2.7;

batt_d       = 18.6;
batt_l       = 66;

vent_w       = 2;
vent_count   = 5;

half_d       = enc_d / 2;
boss_x       = 65 / 2;
boss_y       = 87 / 2;

// ─────────────────────────────────────────────────────────────────────────────
// Inline geometry helpers (duplicated here to keep this file self-contained)
// ─────────────────────────────────────────────────────────────────────────────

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

// ─────────────────────────────────────────────────────────────────────────────
// Part 1 — Front Bezel
// ─────────────────────────────────────────────────────────────────────────────
module assembly_bezel() {
    color("DimGray") {
        difference() {
            union() {
                translate([0, 0, wall/2])
                    rounded_rect(enc_w, enc_h, wall, corner_r);
                rounded_rect_shell(enc_w, enc_h, half_d, corner_r, wall);
                // Sun hood
                translate([0, enc_h/2, wall]) {
                    rotate([-hood_angle, 0, 0]) {
                        translate([0, hood_h/2, 0])
                            cube([enc_w, hood_h, wall], center=true);
                        for (sx = [-1, 1])
                            translate([sx * (enc_w/2 - wall/2), hood_h/2, 0])
                                cube([wall, hood_h, wall], center=true);
                    }
                    cube([enc_w, wall, wall], center=true);
                }
                // PCB bosses
                for (bx = [-boss_x, boss_x], by = [-boss_y/2, boss_y/2])
                    translate([bx, by, wall])
                        difference() {
                            cylinder(d=pcb_boss_d, h=pcb_boss_h);
                            cylinder(d=pcb_hole_d, h=pcb_boss_h + 1);
                        }
            }
            // Display cutout
            translate([0, (enc_h/2 - wall - disp_h/2 - 6), -1])
                hull() {
                    for (xi = [-1, 1], yi = [-1, 1])
                        translate([xi * (disp_w/2 - disp_corner_r), yi * (disp_h/2 - disp_corner_r), 0])
                            cylinder(r=disp_corner_r, h=wall + disp_recess + 2);
                }
            // USB-C slot
            translate([-enc_w/2 - 1, 0, half_d/2])
                cube([wall + 2, 10, 5], center=true);
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Part 2 — Rear Shell
// ─────────────────────────────────────────────────────────────────────────────
module assembly_rear_shell() {
    color("DarkGray") {
        translate([0, 0, enc_d]) {
            rotate([180, 0, 0]) {
                difference() {
                    union() {
                        translate([0, 0, -wall/2])
                            rounded_rect(enc_w, enc_h, wall, corner_r);
                        rounded_rect_shell(enc_w, enc_h, half_d, corner_r, wall);
                        // Ball mount boss
                        translate([0, 0, -8])
                            difference() {
                                cylinder(d=20, h=8);
                                cylinder(d=4.5, h=10);
                            }
                    }
                    // Vent slots
                    vent_spacing = (enc_h * 0.6) / (vent_count + 1);
                    for (vi = [1 : vent_count]) {
                        y_pos = -enc_h * 0.1 + vi * vent_spacing;
                        for (sx = [-1, 1])
                            translate([sx * (enc_w/2), y_pos, half_d * 0.4])
                                cube([wall * 3, 15, vent_w], center=true);
                    }
                    // Battery bay pocket
                    translate([0, -enc_h * 0.15, wall])
                        cube([batt_l + 4, batt_d + 4, batt_d/2 + 3], center=true);
                }
            }
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Part 3 — Middle Spacer
// ─────────────────────────────────────────────────────────────────────────────
module assembly_spacer() {
    color("Gray") {
        translate([0, 0, half_d - 2]) {
            plate_w = pcb_w + 4;
            plate_h = pcb_h + 4;
            plate_t = 4;
            arm = 10;
            cw = (plate_w - arm) / 2 - 4;
            ch = (plate_h - arm) / 2 - 4;
            difference() {
                hull() {
                    for (xi = [-1, 1], yi = [-1, 1])
                        translate([xi * (plate_w/2 - 3), yi * (plate_h/2 - 3), 0])
                            cylinder(r=3, h=plate_t);
                }
                // Weight cutouts
                for (xi = [-1, 1], yi = [-1, 1])
                    translate([xi * (arm/2 + cw/2), yi * (arm/2 + ch/2), -1])
                        hull() {
                            for (xi2 = [-1, 1], yi2 = [-1, 1])
                                translate([xi2 * (cw/2 - 3), yi2 * (ch/2 - 3), 0])
                                    cylinder(r=3, h=plate_t + 2);
                        }
                // PCB holes
                for (bx = [-boss_x, boss_x], by = [-boss_y/2, boss_y/2])
                    translate([bx, by, -1])
                        cylinder(d=pcb_hole_d, h=plate_t + 2);
            }
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Part 4 — Battery Cradle
// ─────────────────────────────────────────────────────────────────────────────
module assembly_battery_cradle() {
    color("LightGray") {
        translate([0, -enc_h * 0.15, enc_d * 0.65]) {
            rotate([0, 90, 0]) {
                // Simplified cradle for preview — full detail in battery_cradle.scad
                inner_r = batt_d / 2;
                outer_r = inner_r + 3;
                difference() {
                    cylinder(r=outer_r, h=batt_l, center=true);
                    cylinder(r=inner_r, h=batt_l + 2, center=true);
                    // Open top
                    translate([0, outer_r, 0])
                        cube([outer_r * 3, outer_r * 2, batt_l + 2], center=true);
                }
            }
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Assembly
// ─────────────────────────────────────────────────────────────────────────────
assembly_bezel();
assembly_rear_shell();
assembly_spacer();
assembly_battery_cradle();
