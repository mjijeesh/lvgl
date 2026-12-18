#include "m2sxxx.h"
#include "system_m2sxxx.h"
#include "sys_config_mss_clocks.h"
#include "lvgl.h"
#include "hx8347_spi.h"

/* Partial draw buffer: 320 pixels wide x 24 rows x 2 bytes/pixel = 15,360 bytes */
#define DRAW_BUF_LINES 12
static uint8_t draw_buf[LCD_HOR_RES * DRAW_BUF_LINES * 2];

static volatile uint32_t g_sys_ticks_ms = 0;

/* Cortex-M3 SysTick Interrupt Handler (fires every 1 ms) */
void SysTick_Handler(void) {
    g_sys_ticks_ms++;
}

static uint32_t my_tick_get_cb(void) {
    return g_sys_ticks_ms;
}

static void btn_event_cb(lv_event_t *e) {
    static uint32_t count = 0;
    lv_obj_t *btn = lv_event_get_target(e);
    lv_obj_t *label = lv_obj_get_child(btn, 0);
    count++;
    lv_label_set_text_fmt(label, "Clicked: %lu", count);
}

static void create_demo_ui(void) {
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x0F172A), LV_PART_MAIN);

    /* Title Label */
    lv_obj_t *title = lv_label_create(scr);
    lv_label_set_text(title, "SmartFusion2 Cortex-M3 + LVGL");
    lv_obj_set_style_text_color(title, lv_color_hex(0x38BDF8), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 24);

    /* Interactive Button */
    lv_obj_t *btn = lv_button_create(scr);
    lv_obj_set_size(btn, 180, 50);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 10);
    lv_obj_add_event_cb(btn, btn_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "Press Me");
    lv_obj_center(btn_label);

    /* Status Bar */
    lv_obj_t *bar = lv_bar_create(scr);
    lv_obj_set_size(bar, 240, 16);
    lv_obj_align(bar, LV_ALIGN_BOTTOM_MID, 0, -28);
    lv_bar_set_value(bar, 75, LV_ANIM_ON);
}

int main(void) {
    /* Update SystemCoreClock global variable from Libero clock config */
    SystemCoreClockUpdate();

    /* Configure SysTick for 1 ms interrupts */
    SysTick_Config(SystemCoreClock / 1000u);

    /* Initialize HX8347-D SPI Display */
    hx8347_hw_init();

    /* Initialize LVGL Core & Tick Source */
    lv_init();
    lv_tick_set_cb(my_tick_get_cb);

    /* Register Display with LVGL */
    lv_display_t *disp = lv_display_create(LCD_HOR_RES, LCD_VER_RES);
    lv_display_set_flush_cb(disp, hx8347_lvgl_flush_cb);
    lv_display_set_buffers(disp, draw_buf, NULL, sizeof(draw_buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

    /* Build UI */
    create_demo_ui();

    /* Main Loop */
    while (1) {
        uint32_t time_till_next = lv_timer_handler();
        /* Optional: sleep or yield for time_till_next ms */
        (void)time_till_next;
    }

    return 0;
}
