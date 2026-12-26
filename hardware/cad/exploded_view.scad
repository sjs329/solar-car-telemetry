// ═══════════════════════════════════════════════════════════════════════════════
// Solar Telemetry Enclosure — Exploded View
// All parts separated vertically so every component is visible
// ═══════════════════════════════════════════════════════════════════════════════

$fn = 48;

// ── Shared dimensions ─────────────────────────────────────────────────────────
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

// ── Explosion offsets (each part pulled apart in Z) ───────────────────────────
GAP          = 14;   // spacing between layers

Z_BEZEL      = GAP * 5;
Z_PCB        = GAP * 3.8;
Z_SPACER     = GAP * 2.6;
Z_IMU        = GAP * 1.6;
Z_TP5000     = GAP * 0.7;
Z_BATT       = GAP * -0.2;
Z_CRADLE     = GAP * -1.4;
Z_SHELL      = GAP * -2.8;

// ── Helpers ───────────────────────────────────────────────────────────────────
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
            rounded_rect(w - 2*t, h - 2*t, d, r - t + 0.01);
    }
}

// ── 1. Front Bezel ────────────────────────────────────────────────────────────
module part_bezel() {
    color([0.18, 0.18, 0.18]) translate([0, 0, Z_BEZEL]) {
        difference() {
            union() {
                // Main shell (front half)
                rounded_rect_shell(enc_w, enc_h, half_d, corner_r, wall);
                // Sun hood
                translate([0, enc_h/2, 0])
                    rotate([-hood_angle, 0, 0])
                        difference() {
                            cube([enc_w - 2*wall, hood_h, wall], center=true);
                            translate([0, 0, -wall])
                                cube([enc_w, hood_h + 2, wall], center=true);
                        }
            }
            // Display cutout
            translate([0, 2, -1])
                hull() {
                    for (xi = [-1,1], yi = [-1,1])
                        translate([xi*(disp_w/2 - disp_corner_r), yi*(disp_h/2 - disp_corner_r), 0])
                            cylinder(r=disp_corner_r, h=wall+2);
                }
            // USB-C slot
            translate([-enc_w/2 - 1, 0, half_d * 0.3])
                cube([wall + 2, 10, 5]);
        }
        // PCB bosses
        for (bx = [-boss_x, boss_x], by = [-boss_y/2, boss_y/2])
            translate([bx, by, wall])
                difference() {
                    cylinder(d=pcb_boss_d, h=pcb_boss_h);
                    cylinder(d=pcb_hole_d, h=pcb_boss_h + 1);
                }
    }
}

// ── 2. Waveshare Display PCB ──────────────────────────────────────────────────
module part_display_pcb() {
    color([0.1, 0.35, 0.1]) translate([0, 0, Z_PCB]) {
        // PCB board
        difference() {
            cube([pcb_w, pcb_h, 1.6], center=true);
            // Mounting holes
            for (bx = [-boss_x, boss_x], by = [-boss_y/2, boss_y/2])
                translate([bx, by, -1])
                    cylinder(d=pcb_hole_d, h=4);
        }
        // Display glass (IPS panel on front face)
        translate([0, 2, 1.0])
            color([0.05, 0.1, 0.4, 0.85])
                cube([disp_w + 2, disp_h + 2, 2.5], center=true);
        // USB-C connector stub
        translate([-pcb_w/2 - 3, 0, 0])
            color([0.6, 0.6, 0.6])
                cube([6, 9, 3.5], center=true);
    }
}

// ── 3. Middle Spacer ──────────────────────────────────────────────────────────
module part_spacer() {
    color([0.42, 0.42, 0.42]) translate([0, 0, Z_SPACER]) {
        plate_w = pcb_w + 4;
        plate_h = pcb_h + 4;
        plate_t = 4;
        arm     = 10;
        cw      = (plate_w - arm) / 2 - 4;
        ch      = (plate_h - arm) / 2 - 4;
        difference() {
            hull() {
                for (xi = [-1, 1], yi = [-1, 1])
                    translate([xi * (plate_w/2 - 3), yi * (plate_h/2 - 3), 0])
                        cylinder(r=3, h=plate_t);
            }
            // Large cross cutouts
            for (xi = [-1, 1], yi = [-1, 1])
                translate([xi * (arm/2 + cw/2), yi * (arm/2 + ch/2), -1])
                    hull() {
                        for (xi2 = [-1, 1], yi2 = [-1, 1])
                            translate([xi2 * (cw/2 - 3), yi2 * (ch/2 - 3), 0])
                                cylinder(r=3, h=plate_t + 2);
                    }
            // Mounting holes
            for (bx = [-boss_x, boss_x], by = [-boss_y/2, boss_y/2])
                translate([bx, by, -1])
                    cylinder(d=pcb_hole_d, h=plate_t + 2);
        }
        // IMU mount platform (top-right corner)
        translate([boss_x - 4, boss_y/2 + 6, plate_t])
            color([0.35, 0.35, 0.35])
                cube([22, 18, 2], center=true);
    }
}

// ── 4. BNO085 IMU Breakout ────────────────────────────────────────────────────
// Mounts on raised platform in upper-right corner of middle spacer.
// Offset outward (+X) in exploded view so it doesn't hide behind the PCB.
module part_imu() {
    color([0.1, 0.3, 0.1]) translate([enc_w * 0.85, boss_y/2 + 6, Z_IMU]) {
        // PCB
        cube([25, 20, 1.6], center=true);
        // Sensor chip
        color([0.15, 0.15, 0.15])
            translate([0, 2, 1.6])
                cube([7, 7, 1.2], center=true);
        // Header pins
        color([0.7, 0.6, 0.1])
            translate([-10, -7, 0])
                cube([2, 14, 3], center=true);
    }
}

// ── 5. TP5000 Charger Module ──────────────────────────────────────────────────
// Sits in charger pocket in rear shell, offset outward (-X) in exploded view.
module part_tp5000() {
    color([0.15, 0.25, 0.15]) translate([-enc_w * 0.85, -enc_h * 0.15, Z_TP5000]) {
        // PCB
        cube([21.5, 14.5, 1.6], center=true);
        // IC chip
        color([0.1, 0.1, 0.1])
            translate([2, 1, 1.4])
                cube([8, 6, 2], center=true);
        // Status LED (bi-color)
        color([0.8, 0.1, 0.1])
            translate([-7, 5, 1.4])
                cylinder(r=1.2, h=2.5);
        // Input terminal pads
        color([0.8, 0.7, 0.1])
            for (px = [-7, 7])
                translate([px, -5.5, -0.5])
                    cube([3, 2, 1.5], center=true);
        // Output terminal pads
        color([0.8, 0.7, 0.1])
            for (px = [-7, 7])
                translate([px, 5.5, -0.5])
                    cube([3, 2, 1.5], center=true);
    }
}

// ── 6. LiFePO4 18650 Battery ─────────────────────────────────────────────────
module part_battery() {
    color([0.15, 0.15, 0.55]) translate([0, -enc_h * 0.15, Z_BATT])
        rotate([0, 90, 0]) {
            cylinder(r=batt_d/2, h=batt_l, center=true);
            // Positive terminal nub
            color([0.7, 0.7, 0.7])
                translate([0, 0, batt_l/2])
                    cylinder(r=2, h=2);
        }
}

// ── 7. Battery Cradle ─────────────────────────────────────────────────────────
module part_cradle() {
    color([0.65, 0.65, 0.65]) translate([0, -enc_h * 0.15, Z_CRADLE])
        rotate([0, 90, 0]) {
            inner_r = batt_d / 2;
            outer_r = inner_r + 3;
            difference() {
                cylinder(r=outer_r, h=batt_l, center=true);
                cylinder(r=inner_r + 0.3, h=batt_l + 2, center=true);
                // Open top slot
                translate([0, outer_r, 0])
                    cube([outer_r * 3, outer_r * 2, batt_l + 2], center=true);
            }
            // End walls
            for (ez = [-batt_l/2, batt_l/2 - 3])
                translate([0, 0, ez])
                    difference() {
                        cylinder(r=outer_r, h=3);
                        cylinder(r=4, h=5, center=true);
                    }
            // Snap arms
            for (ax = [-1, 1])
                translate([ax * (outer_r - 1.5), 0, 0])
                    cube([1.5, outer_r * 1.6, batt_l * 0.4], center=true);
        }
}

// ── 8. Rear Shell ─────────────────────────────────────────────────────────────
module part_rear_shell() {
    color([0.25, 0.25, 0.25]) translate([0, 0, Z_SHELL]) {
        difference() {
            union() {
                // Main shell (rear half)
                rounded_rect_shell(enc_w, enc_h, half_d, corner_r, wall);
                // Ball socket boss on rear face
                translate([0, -5, -wall])
                    cylinder(d=20, h=wall + 8);
            }
            // M4 bolt hole through boss
            translate([0, -5, -wall - 1])
                cylinder(d=4.5, h=wall + 10);
            // Vent slots — left and right walls
            for (side = [-1, 1]) {
                vent_spacing = (enc_h * 0.6) / (vent_count + 1);
                for (vi = [1 : vent_count]) {
                    yp = -enc_h * 0.1 + vi * vent_spacing;
                    translate([side * (enc_w/2), yp, half_d * 0.4])
                        cube([wall * 3, 15, vent_w], center=true);
                }
            }
            // Battery bay pocket
            translate([0, -enc_h * 0.15, wall])
                cube([batt_l + 4, batt_d + 4, batt_d/2 + 3], center=true);
            // TP5000 charger pocket (adjacent to battery bay)
            translate([0, enc_h * 0.18, wall])
                cube([23, 16, 6], center=true);
        }
    }
}

// ── Dashed guide lines connecting parts ──────────────────────────────────────
module guide_line(x, y, z_top, z_bot) {
    translate([x, y, z_bot])
        color([0.5, 0.5, 0.5, 0.4])
            cylinder(d=0.5, h=z_top - z_bot);
}

guide_line(0,  0,         Z_BEZEL - 2,  Z_SHELL + half_d);
guide_line(boss_x - 4, boss_y/2 + 6, Z_PCB - 2, Z_SPACER + 4);

// ── Render all parts ──────────────────────────────────────────────────────────
part_bezel();
part_display_pcb();
part_spacer();
part_imu();
part_tp5000();
part_battery();
part_cradle();
part_rear_shell();
