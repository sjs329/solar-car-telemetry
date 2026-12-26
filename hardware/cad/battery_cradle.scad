// ═══════════════════════════════════════════════════════════════════════════════
// battery_cradle.scad — Part 4: 18650 LiFePO4 Battery Cradle
// Waveshare ESP32-S3-Touch-LCD-3.5 Solar Telemetry Enclosure
// Print with opening facing UP. Use 4 perimeters for snap arms.
// ═══════════════════════════════════════════════════════════════════════════════

$fn = 72;

// ── 18650 Battery Bay ─────────────────────────────────────────────────────────
batt_d       = 18.6;   // battery diameter + 0.1mm clearance
batt_l       = 66;     // battery length + 0.5mm clearance

// ── Cradle Wall ───────────────────────────────────────────────────────────────
wall_t       = 3;      // cradle wall thickness
inner_r      = batt_d / 2;
outer_r      = inner_r + wall_t;

// ── End Walls ─────────────────────────────────────────────────────────────────
end_t        = 3;      // end wall thickness
contact_hole = 4;      // wire pass-through for spring contacts

// ── Snap Arms ─────────────────────────────────────────────────────────────────
arm_t        = 1.5;    // arm thickness
arm_l        = 15;     // arm length
arm_tooth    = 1;      // inward tooth depth at tip
arm_w        = 8;      // arm width

// ── Retention Ribs ────────────────────────────────────────────────────────────
rib_h        = 1;      // rib height above inner surface
rib_w        = 2;      // rib width

module half_cylinder_shell(inner, outer, length, open_top=true) {
    // U-shaped channel (bottom half + sides slightly past center)
    // "open_top" means the top 60° arc is open for battery insertion
    clip_angle = 30; // degrees past horizontal to grip
    difference() {
        cylinder(r=outer, h=length);
        // Remove interior
        translate([0, 0, -1])
            cylinder(r=inner, h=length + 2);
        // Cut away top opening — keep from -90° to +(90°+clip_angle)
        // Remove top wedge above clip_angle line
        translate([0, inner * sin(90 + clip_angle), -1])
            cube([outer * 3, outer * 2, length + 2], center=true);
    }
}

module retention_ribs() {
    // 4 ribs at 45°, 135°, 225°, 315° inside the cradle
    for (ang = [45, 135, 225, 315])
        rotate([0, 0, ang])
            translate([inner_r - rib_h/2, 0, 0])
                cube([rib_h, rib_w, batt_l], center=true);
}

module snap_arm(side) {
    // Flexible snap arm at mid-length
    // side = +1 (right) or -1 (left)
    x_pos = side * (outer_r + arm_t/2);
    translate([x_pos, 0, batt_l/2]) {
        difference() {
            cube([arm_t, arm_w, arm_l], center=true);
            // Thin slot at base for flexibility
            translate([0, 0, -arm_l/2 + 1])
                cube([arm_t + 1, arm_w - 4, 1.5], center=true);
        }
        // Inward tooth at tip
        translate([side * (arm_tooth/2), 0, arm_l/2 - arm_tooth])
            cube([arm_tooth, arm_w, arm_tooth * 1.5], center=true);
    }
}

module end_walls() {
    for (z_pos = [0, batt_l]) {
        translate([0, 0, z_pos]) {
            difference() {
                cylinder(r=outer_r, h=end_t * (z_pos == 0 ? -1 : 1));
                // Contact wire hole
                translate([0, 0, z_pos == 0 ? -end_t - 1 : -1])
                    cylinder(d=contact_hole, h=end_t + 2);
                // Open top — same cut as the shell
                translate([0, inner_r * sin(120), z_pos == 0 ? -end_t - 1 : -1])
                    cube([outer_r * 3, outer_r * 2, end_t + 2], center=true);
            }
        }
    }
}

module battery_cradle() {
    union() {
        // Main U-channel body
        half_cylinder_shell(inner_r, outer_r, batt_l);
        // Retention ribs on inner surface
        retention_ribs();
        // Snap arms on both sides
        snap_arm(1);
        snap_arm(-1);
        // End walls with contact holes
        end_walls();
    }
}

battery_cradle();
