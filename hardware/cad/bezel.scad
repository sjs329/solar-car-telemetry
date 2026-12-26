// ═══════════════════════════════════════════════════════════════════════════════
// bezel.scad — Part 1: Front Bezel with Sun Hood
// Waveshare ESP32-S3-Touch-LCD-3.5 Solar Telemetry Enclosure
// Print face-down on PEI sheet. ASA @ 250°C/100°C. 3 perimeters. 20% gyroid infill.
// ═══════════════════════════════════════════════════════════════════════════════

$fn = 48;

// ── Enclosure Dimensions ──────────────────────────────────────────────────────
enc_w        = 85;     // overall outer width  (X)
enc_h        = 100;    // outer height excluding sun hood (Y)
enc_d        = 34;     // overall outer depth  (Z)
wall         = 2.5;    // wall thickness
corner_r     = 4;      // outer corner radius

// ── Display Cutout ────────────────────────────────────────────────────────────
disp_w       = 54;     // display cutout width
disp_h       = 72;     // display cutout height
disp_recess  = 2;      // how deep the display sits below bezel face
disp_corner_r = 2;     // display cutout corner radius

// ── Sun Hood ──────────────────────────────────────────────────────────────────
hood_h       = 12;     // protrusion above enclosure top
hood_angle   = 28;     // forward tilt angle in degrees (blocks glare)

// ── PCB Support ───────────────────────────────────────────────────────────────
pcb_w        = 72.5;
pcb_h        = 94.5;
pcb_boss_h   = 3;      // standoff height from inner floor to PCB bottom
pcb_boss_d   = 5;      // boss outer diameter
pcb_hole_d   = 2.7;    // M2.5 clearance hole through boss

// ── Snap Tabs ─────────────────────────────────────────────────────────────────
snap_w       = 6;      // snap tab width
snap_t       = 1;      // snap tab tooth depth
snap_h       = 2;      // snap tab tooth height

// ── USB-C Port Slot ───────────────────────────────────────────────────────────
usb_w        = 10;     // slot width
usb_h        = 5;      // slot height

// ── Derived ───────────────────────────────────────────────────────────────────
half_d       = enc_d / 2;   // bezel depth (front half)

// PCB mounting boss positions relative to enclosure center
// M2.5 holes at ~65mm × 87mm pattern (3mm from PCB edges)
boss_x       = 65 / 2;   // ±32.5mm from center
boss_y       = 87 / 2;   // ±43.5mm from center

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

module display_cutout() {
    // Full through cutout
    translate([0, 0, -1])
        rounded_rect(disp_w, disp_h, wall + disp_recess + 2, disp_corner_r);
    // Recess ledge — slightly wider pocket on front face
    translate([0, 0, wall - disp_recess])
        rounded_rect(disp_w + 2, disp_h + 2, disp_recess + 1, disp_corner_r + 1);
}

module sun_hood() {
    // Hood spans full enclosure width, tilts forward by hood_angle degrees
    // Pivot at the top edge of the front face
    translate([0, enc_h/2, wall]) {
        rotate([-hood_angle, 0, 0]) {
            difference() {
                // Hood plate
                translate([0, hood_h/2, 0])
                    cube([enc_w, hood_h, wall], center=true);
                // Trim the back edge flush
                translate([0, -1, -wall])
                    cube([enc_w + 2, 2, wall * 3], center=true);
            }
            // Side walls to close the hood
            for (sx = [-1, 1])
                translate([sx * (enc_w/2 - wall/2), hood_h/2, 0])
                    cube([wall, hood_h, wall], center=true);
        }
        // Fillet brace connecting hood to enclosure body
        translate([0, 0, 0])
            rotate([0, 0, 0])
                cube([enc_w, wall, wall], center=true);
    }
}

module pcb_bosses() {
    for (bx = [-boss_x, boss_x], by = [-boss_y/2, boss_y/2]) {
        translate([bx, by, wall]) {
            difference() {
                cylinder(d=pcb_boss_d, h=pcb_boss_h);
                cylinder(d=pcb_hole_d, h=pcb_boss_h + 1);
            }
        }
    }
}

module usb_slot() {
    // Left wall slot at mid-height for USB-C pass-through
    translate([-enc_w/2 - 1, 0, half_d/2])
        cube([wall + 2, usb_w, usb_h], center=true);
}

module snap_tab(side) {
    // Triangular snap tab; side = 1 for outward-facing
    translate([0, 0, half_d - snap_h])
        rotate([0, 90 * side, 0])
            linear_extrude(height=snap_w, center=true)
                polygon([[0,0],[snap_t,0],[0,snap_h]]);
}

module bezel() {
    difference() {
        union() {
            // Main face plate
            translate([0, 0, wall/2])
                rounded_rect(enc_w, enc_h, wall, corner_r);
            // Walls extending back half the depth
            rounded_rect_shell(enc_w, enc_h, half_d, corner_r, wall);
            // Sun hood
            sun_hood();
            // PCB mounting bosses
            pcb_bosses();
            // Snap tabs on perimeter walls — 4 positions
            translate([ enc_w/2 - wall/2,  enc_h/4, 0]) snap_tab(1);
            translate([ enc_w/2 - wall/2, -enc_h/4, 0]) snap_tab(1);
            translate([-enc_w/2 + wall/2,  enc_h/4, 0]) snap_tab(-1);
            translate([-enc_w/2 + wall/2, -enc_h/4, 0]) snap_tab(-1);
        }
        // Display cutout
        translate([0, (enc_h/2 - wall - disp_h/2 - 6), 0])
            display_cutout();
        // USB-C slot on left wall
        usb_slot();
    }
}

bezel();
