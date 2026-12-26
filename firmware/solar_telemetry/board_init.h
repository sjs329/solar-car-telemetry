#pragma once

// =============================================================================
// board_init.h — Hardware initialization (TCA9554, AXP2101, LovyanGFX display)
//
// CRITICAL: TCA9554 must be initialized FIRST — it holds the LCD in reset via
// EXIO1. Calling display init before TCA9554 init will leave the screen blank.
// =============================================================================

#include <Arduino.h>
#include <Wire.h>
#include <LovyanGFX.hpp>
#include "config.h"

// ---------------------------------------------------------------------------
// LovyanGFX display class for ST7796 on SPI3
// ---------------------------------------------------------------------------
class LGFX : public lgfx::LGFX_Device {
    lgfx::Panel_ST7796  _panel_instance;
    lgfx::Bus_SPI       _bus_instance;
    lgfx::Light_PWM     _light_instance;

public:
    LGFX() {
        // SPI bus configuration
        {
            auto cfg = _bus_instance.config();
            cfg.spi_host   = SPI3_HOST;
            cfg.spi_mode   = 0;
            cfg.freq_write = 40000000;
            cfg.freq_read  = 16000000;
            cfg.spi_3wire  = false;
            cfg.use_lock   = true;
            cfg.dma_channel = SPI_DMA_CH_AUTO;
            cfg.pin_sclk   = PIN_LCD_SCK;
            cfg.pin_mosi   = PIN_LCD_MOSI;
            cfg.pin_miso   = PIN_LCD_MISO;
            cfg.pin_dc     = PIN_LCD_DC;
            _bus_instance.config(cfg);
            _panel_instance.setBus(&_bus_instance);
        }

        // Panel configuration
        {
            auto cfg = _panel_instance.config();
            cfg.pin_cs          = PIN_LCD_CS;
            cfg.pin_rst         = -1;    // RST is via TCA9554 EXIO1, managed in board_init
            cfg.pin_busy        = -1;
            cfg.memory_width    = DISPLAY_WIDTH;
            cfg.memory_height   = DISPLAY_HEIGHT;
            cfg.panel_width     = DISPLAY_WIDTH;
            cfg.panel_height    = DISPLAY_HEIGHT;
            cfg.offset_x        = 0;
            cfg.offset_y        = 0;
            cfg.offset_rotation = 0;
            cfg.dummy_read_pixel = 8;
            cfg.dummy_read_bits  = 1;
            cfg.readable        = true;
            cfg.invert          = false;
            cfg.rgb_order       = false;
            cfg.dlen_16bit      = false;
            cfg.bus_shared      = false;
            _panel_instance.config(cfg);
        }

        // Backlight configuration (PWM via GPIO 6)
        {
            auto cfg = _light_instance.config();
            cfg.pin_bl      = PIN_BACKLIGHT;
            cfg.invert      = false;
            cfg.freq        = 5000;
            cfg.pwm_channel = 0;
            _light_instance.config(cfg);
            _panel_instance.setLight(&_light_instance);
        }

        setPanel(&_panel_instance);
    }
};

extern LGFX display;

// ---------------------------------------------------------------------------
// Public API
// ---------------------------------------------------------------------------

/**
 * Initialize all board hardware in the correct order:
 *   1. Wire (I2C)
 *   2. I2C bus scan
 *   3. TCA9554 (releases LCD from reset)
 *   4. AXP2101 (disable battery charging)
 *   5. LovyanGFX ST7796 display
 *   6. Backlight PWM
 *
 * Returns true on success. Display will be functional even if BNO085/touch
 * are absent.
 */
bool board_init();

/** Write a single byte to an I2C register. */
bool i2c_write_reg(uint8_t addr, uint8_t reg, uint8_t val);

/** Read a single byte from an I2C register. */
uint8_t i2c_read_reg(uint8_t addr, uint8_t reg);
