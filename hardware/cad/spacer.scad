// ═══════════════════════════════════════════════════════════════════════════════
// spacer.scad — Part 3: Middle Spacer / Structural Bracket
// Waveshare ESP32-S3-Touch-LCD-3.5 Solar Telemetry Enclosure
// Print flat. ASA @ 250°C/100°C. 3 perimeters. 20% gyroid infill.
// ═══════════════════════════════════════════════════════════════════════════════

$fn = 48;

// ── PCB Support ───────────────────────────────────────────────────────────────
pcb_w        = 72.5;
pcb_h        = 94.5;
pcb_hole_d   = 2.7;    // M2.5 clearance

// ── Spacer Plate ─────────────────────────────────────────────────────────────
plate_w      = pcb_w + 4;
plate_h      = pcb_h + 4;
plate_t      = 4;      // plate thickness
cutout_r     = 3;      // weight-reduction cutout corner radius

// ── IMU Mount Platform ────────────────────────────────────────────────────────
imu_plat_w   = 28;
imu_plat_h   = 23;
imu_plat_t   = 2;      // platform raise height
imu_hole_x   = 22 / 2; // ±11mm from platform center
imu_hole_y   = 17 / 2; // ±8.5mm from platform center

// ── PCB Hole Pattern (M2.5, 65×87mm pattern) ─────────────────────────────────
boss_x       = 65 / 2;
boss_y       = 87 / 2;

module rounded_rect(w, h, d, r) {
    hull() {
        for (xi = [-1, 1], yi = [-1, 1])
            translate([xi * (w/2 - r), yi * (h/2 - r), 0])
                cylinder(r=r, h=d);
    }
}

module weight_cutouts() {
    // 4 large rectangular pockets leaving a cross-shaped skeleton
    // Cross arms are 10mm wide
    arm = 10;
    cw = (plate_w - arm) / 2 - 4;
    ch = (plate_h - arm) / 2 - 4;
    for (xi = [-1, 1], yi = [-1, 1])
        translate([xi * (arm/2 + cw/2), yi * (arm/2 + ch/2), -1])
            rounded_rect(cw, ch, plate_t + 2, cutout_r);
}

module pcb_mount_holes() {
    for (bx = [-boss_x, boss_x], by = [-boss_y/2, boss_y/2])
        translate([bx, by, -1])
            cylinder(d=pcb_hole_d, h=plate_t + 2);
}

module imu_platform() {
    translate([0, plate_h/2 - imu_plat_h/2 - 6, plate_t]) {
        difference() {
            cube([imu_plat_w, imu_plat_h, imu_plat_t], center=true);
            for (ix = [-imu_hole_x, imu_hole_x], iy = [-imu_hole_y, imu_hole_y])
                translate([ix, iy, -1])
                    cylinder(d=pcb_hole_d, h=imu_plat_t + 2);
        }
    }
}

module cable_channels() {
    // 2 slots 6mm wide × 2mm deep for JST wires
    for (cx = [-plate_w/4, plate_w/4])
        translate([cx, 0, plate_t - 2])
            cube([6, plate_h * 0.6, 2 + 1], center=true);
}

module drain_holes() {
    // 3mm round holes at corners for condensation drainage
    offset = 5;
    for (xi = [-1, 1], yi = [-1, 1])
        translate([xi * (plate_w/2 - offset), yi * (plate_h/2 - offset), -1])
            cylinder(d=3, h=plate_t + 2);
}

module spacer() {
    difference() {
        union() {
            rounded_rect(plate_w, plate_h, plate_t, 3);
            imu_platform();
        }
        weight_cutouts();
        pcb_mount_holes();
        cable_channels();
        drain_holes();
    }
}

spacer();
