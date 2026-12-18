#ifndef HX8347_SPI_H
#define HX8347_SPI_H

#include <stdint.h>
#include "lvgl.h"
#include "mss_spi.h"
#include "mss_gpio.h"

/* --- Hardware Pin & Peripheral Mapping (Match to your Libero MSS design) --- */
#define LCD_SPI_INSTANCE    (&g_mss_spi0)
#define LCD_SPI_SLAVE       MSS_SPI_SLAVE_0
#define LCD_SPI_CLK_DIV     4u              /* APB0 / 4 (e.g., 100MHz / 4 = 25MHz SPI) */

#define LCD_PIN_DC          MSS_GPIO_0
#define LCD_PIN_RST         MSS_GPIO_1
#define LCD_PIN_BKL         MSS_GPIO_2
/* Note: Hardware SPI_0_SS0 controls CS automatically if configured in Libero,
 * or define LCD_PIN_CS below if using manual GPIO chip-select. */
#define LCD_USE_MANUAL_CS   1
#define LCD_PIN_CS          MSS_GPIO_3

/* Display Dimensions (Landscape 320x240) */
#define LCD_HOR_RES         320
#define LCD_VER_RES         240

void hx8347_hw_init(void);
void hx8347_lvgl_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map);

#endif /* HX8347_SPI_H */
