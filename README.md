# SmartFusion2 Cortex-M3 + LVGL v9 (Waveshare HX8347-D SPI Display)

A bare-metal CMake + Ninja firmware project running **LVGL v9** on the hardened **Arm Cortex-M3** processor inside a **Microchip SmartFusion2 SoC FPGA**, driving a **Waveshare 2.8" 320×240 TFT LCD (Himax HX8347-D)** over 4-wire SPI.

---

## 1. Hardware & Architecture Overview

* **Target MCU/SoC:** Microchip SmartFusion2 (Hardened Arm Cortex-M3 MSS)
* **Display:** Waveshare 2.8" TFT Touch Shield (320×240 resolution, 16-bit RGB565)
* **Display Controller:** Himax **HX8347-D** (uses Himax register map `0x02`–`0x09` for GRAM windowing and `0x22` for memory write)
* **Graphics Library:** LVGL v9.6+ (Software renderer with 12-line RGB565 partial draw buffer)
* **Memory Footprint:**
  * **Flash (eNVM):** ~255.5 KB (`0x60000000` LMA, mirrored to `0x00000000` VMA)
  * **RAM (eSRAM):** ~24.6 KB static `.data` + `.bss` (16 KB LVGL heap + 7.5 KB partial draw buffer + driver globals), leaving ~39.4 KB free in a 64 KB eSRAM region for stack/heap headroom.

### Default Pin Mapping (`src/hx8347_spi.h`)
Match these defines to your Libero SoC MSS peripheral and GPIO assignments:

| Signal | SmartFusion2 MSS Pin / Peripheral | Description |
| :--- | :--- | :--- |
| **SCK / MOSI / MISO** | `MSS_SPI_0` (`g_mss_spi0`) | 8-bit SPI Master Mode 0 (`APB0 / 4` clock divider) |
| **CS** | `MSS_GPIO_3` (`LCD_PIN_CS`) | Manual GPIO Chip Select (Active Low) |
| **DC (RS)** | `MSS_GPIO_0` (`LCD_PIN_DC`) | Data (`1`) / Command (`0`) Select |
| **RST** | `MSS_GPIO_1` (`LCD_PIN_RST`) | Hardware Reset (Active Low) |
| **BKL** | `MSS_GPIO_2` (`LCD_PIN_BKL`) | Backlight Enable (Active High) |

---

## 2. Prerequisites (Windows)

Because Microchip SoftConsole v2022.2+ ships only with RISC-V GCC, this project uses the standalone **xPack GNU Arm Embedded GCC** toolchain alongside SoftConsole's bundled **OpenOCD**:

1. **xPack GNU Arm Embedded GCC (`v15.2.1-1.1`):**
   * Extracted to `C:\Tools\xpack-arm-none-eabi-gcc-15.2.1-1.1\`
   * Download from: [xPack Arm GCC Releases](https://github.com)
2. **CMake (3.16+) & Ninja:**
   ```cmd
   winget install --id Kitware.CMake --source winget
   winget install --id Ninja-build.Ninja --source winget
   setx CMAKE_GENERATOR Ninja
