#include "hx8347_spi.h"

#define LCD_CMD  0
#define LCD_DATA 1

/* Simple blocking millisecond delay calibrated for ~100-166 MHz Cortex-M3 */
static void delay_ms(uint32_t ms) {
    volatile uint32_t count;
    while (ms--) {
        count = 20000;
        while (count--) {
            __NOP();
        }
    }
}

static inline void cs_low(void) {
#if LCD_USE_MANUAL_CS
    MSS_GPIO_set_output(LCD_PIN_CS, 0);
#else
    MSS_SPI_set_slave_select(LCD_SPI_INSTANCE, LCD_SPI_SLAVE);
#endif
}

static inline void cs_high(void) {
#if LCD_USE_MANUAL_CS
    MSS_GPIO_set_output(LCD_PIN_CS, 1);
#else
    MSS_SPI_clear_slave_select(LCD_SPI_INSTANCE, LCD_SPI_SLAVE);
#endif
}

static void lcd_write_byte(uint8_t byte, uint8_t is_data) {
    MSS_GPIO_set_output(LCD_PIN_DC, is_data ? 1 : 0);
    cs_low();
    MSS_SPI_transfer_frame(LCD_SPI_INSTANCE, byte);
    cs_high();
}

static void lcd_write_register(uint8_t reg, uint8_t val) {
    lcd_write_byte(reg, LCD_CMD);
    lcd_write_byte(val, LCD_DATA);
}

void hx8347_hw_init(void) {
    /* 1. Initialize MSS GPIOs */
    MSS_GPIO_init();
    MSS_GPIO_config(LCD_PIN_DC,  MSS_GPIO_OUTPUT_MODE);
    MSS_GPIO_config(LCD_PIN_RST, MSS_GPIO_OUTPUT_MODE);
    MSS_GPIO_config(LCD_PIN_BKL, MSS_GPIO_OUTPUT_MODE);
#if LCD_USE_MANUAL_CS
    MSS_GPIO_config(LCD_PIN_CS,  MSS_GPIO_OUTPUT_MODE);
    MSS_GPIO_set_output(LCD_PIN_CS, 1);
#endif

    /* 2. Initialize MSS SPI in Master Mode (8-bit frames, Mode 0) */
    MSS_SPI_init(LCD_SPI_INSTANCE);
    MSS_SPI_configure_master_mode(
        LCD_SPI_INSTANCE,
        LCD_SPI_SLAVE,
        MSS_SPI_MODE0,
        LCD_SPI_CLK_DIV,
        8 /* 8-bit frame size */
    );

    /* 3. Hardware Reset */
    MSS_GPIO_set_output(LCD_PIN_RST, 1);
    delay_ms(10);
    MSS_GPIO_set_output(LCD_PIN_RST, 0);
    delay_ms(50);
    MSS_GPIO_set_output(LCD_PIN_RST, 1);
    delay_ms(100);

    /* Turn on Backlight */
    MSS_GPIO_set_output(LCD_PIN_BKL, 1);

    /* 4. Waveshare HX8347-D Register Initialization Sequence */
    lcd_write_register(0xEA, 0x00); // PTBA[15:8]
    lcd_write_register(0xEB, 0x20); // PTBA[7:0]
    lcd_write_register(0xEC, 0x0C); // STBA[15:8]
    lcd_write_register(0xED, 0xC4); // STBA[7:0]
    lcd_write_register(0xE8, 0x38); // OPON[7:0]
    lcd_write_register(0xE9, 0x10); // OPON1[7:0]
    lcd_write_register(0xF1, 0x01); // OTPS1B
    lcd_write_register(0xF2, 0x10); // GEN

    // Gamma 2.2 Setting
    lcd_write_register(0x40, 0x01);
    lcd_write_register(0x41, 0x00);
    lcd_write_register(0x42, 0x00);
    lcd_write_register(0x43, 0x10);
    lcd_write_register(0x44, 0x0E);
    lcd_write_register(0x45, 0x24);
    lcd_write_register(0x46, 0x04);
    lcd_write_register(0x47, 0x50);
    lcd_write_register(0x48, 0x02);
    lcd_write_register(0x49, 0x13);
    lcd_write_register(0x4A, 0x19);
    lcd_write_register(0x4B, 0x19);
    lcd_write_register(0x4C, 0x16);
    lcd_write_register(0x50, 0x1B);
    lcd_write_register(0x51, 0x31);
    lcd_write_register(0x52, 0x2F);
    lcd_write_register(0x53, 0x3F);
    lcd_write_register(0x54, 0x3F);
    lcd_write_register(0x55, 0x3E);
    lcd_write_register(0x56, 0x2F);
    lcd_write_register(0x57, 0x7B);
    lcd_write_register(0x58, 0x09);
    lcd_write_register(0x59, 0x06);
    lcd_write_register(0x5A, 0x06);
    lcd_write_register(0x5B, 0x0C);
    lcd_write_register(0x5C, 0x1D);
    lcd_write_register(0x5D, 0xCC);

    // Power Voltage Setting
    lcd_write_register(0x1B, 0x1B); // VRH=4.65V
    lcd_write_register(0x1A, 0x01); // BT
    lcd_write_register(0x24, 0x2F); // VMH
    lcd_write_register(0x25, 0x57); // VML
    lcd_write_register(0x23, 0x88); // VCOM offset

    // Power on Setting
    lcd_write_register(0x18, 0x34); // Normal mode 60Hz
    lcd_write_register(0x19, 0x01); // OSC_EN='1'
    lcd_write_register(0x01, 0x00); // Out deep sleep
    lcd_write_register(0x1F, 0x88);
    delay_ms(5);
    lcd_write_register(0x1F, 0x80);
    delay_ms(5);
    lcd_write_register(0x1F, 0x90);
    delay_ms(5);
    lcd_write_register(0x1F, 0xD0);
    delay_ms(5);

    // 16-bit RGB565 color selection
    lcd_write_register(0x17, 0x05);

    // Set Panel & Orientation (0x60 or 0xA0 rotates to 320x240 landscape; adjust if mirrored)
    lcd_write_register(0x36, 0x00);
    lcd_write_register(0x16, 0x68); // MV=1, MX=1, BGR=1 for 320x240 Landscape

    // Display ON
    lcd_write_register(0x28, 0x38);
    delay_ms(40);
    lcd_write_register(0x28, 0x3F);
}

void hx8347_lvgl_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
    uint32_t width  = lv_area_get_width(area);
    uint32_t height = lv_area_get_height(area);
    uint32_t byte_count = width * height * 2;

    /* 1. Set Column Start & End (X) */
    lcd_write_register(0x02, area->x1 >> 8);
    lcd_write_register(0x03, area->x1 & 0xFF);
    lcd_write_register(0x04, area->x2 >> 8);
    lcd_write_register(0x05, area->x2 & 0xFF);

    /* 2. Set Row Start & End (Y) */
    lcd_write_register(0x06, area->y1 >> 8);
    lcd_write_register(0x07, area->y1 & 0xFF);
    lcd_write_register(0x08, area->y2 >> 8);
    lcd_write_register(0x09, area->y2 & 0xFF);

    /* 3. Begin GRAM Write (0x22) */
    lcd_write_byte(0x22, LCD_CMD);

    /* 4. Swap RGB565 byte order (Little-Endian Cortex-M3 -> Big-Endian SPI) */
    lv_draw_sw_rgb565_swap(px_map, width * height);

    /* 5. Burst-transfer pixel block over MSS_SPI */
    MSS_GPIO_set_output(LCD_PIN_DC, LCD_DATA);
    cs_low();
    MSS_SPI_transfer_block(
        LCD_SPI_INSTANCE,
        px_map,
        byte_count,
        NULL,
        0
    );
    cs_high();

    /* 6. Notify LVGL that flushing is complete */
    lv_display_flush_ready(disp);
}
