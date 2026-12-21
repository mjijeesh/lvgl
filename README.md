# SmartFusion2 Cortex-M3 + LVGL v9 (Waveshare HX8347-D SPI Display)

A bare-metal CMake + Ninja firmware project running **LVGL v9** on the hardened **Arm Cortex-M3** processor inside a **Microchip SmartFusion2 SoC FPGA**, driving a **Waveshare 2.8" 320×240 TFT LCD (Himax HX8347-D)** over 4-wire SPI.

---

## 1. Hardware & Architecture Overview

* **Target MCU/SoC:** Microchip SmartFusion2 (Hardened Arm Cortex-M3 MSS)
* **Display:** Waveshare 2.8" TFT Touch Shield (320×240 resolution, 16-bit RGB565)
* **Display Controller:** Himax **HX8347-D** (uses Himax register map `0x02`–`0x09` for GRAM windowing and `0x22` for memory write)
* **Graphics Library:** LVGL v9.6+ (included as a Git submodule; software renderer with 12-line RGB565 partial draw buffer)
* **Memory Footprint:**
  * **Flash (eNVM):** ~255.5 KB (`0x60000000` LMA, mirrored to `0x00000000` VMA)
  * **RAM (eSRAM):** ~24.6 KB static `.data` + `.bss` (16 KB LVGL heap + 7.5 KB partial draw buffer + driver globals), leaving ~39.4 KB free in a 64 KB eSRAM region for stack/heap headroom.

### Default Pin Mapping (`src/hx8347_spi.h`)
Match these defines to your Libero SoC MSS peripheral and GPIO assignments:

| Signal | SmartFusion2 MSS Pin / Peripheral | Description |
| :--- | :--- | :--- |
| **SCK / MOSI / MISO** | `MSS_SPI_0` (`&g_mss_spi0`) | 8-bit SPI Master Mode 0 (`APB0 / 4` clock divider) |
| **CS** | `MSS_GPIO_3` (`LCD_PIN_CS`) | Manual GPIO Chip Select (Active Low) |
| **DC (RS)** | `MSS_GPIO_0` (`LCD_PIN_DC`) | Data (`1`) / Command (`0`) Select |
| **RST** | `MSS_GPIO_1` (`LCD_PIN_RST`) | Hardware Reset (Active Low) |
| **BKL** | `MSS_GPIO_2` (`LCD_PIN_BKL`) | Backlight Enable (Active High) |

---

## 2. Prerequisites (Windows)

Because Microchip SoftConsole v2022.2+ ships exclusively with RISC-V GCC, this project uses the standalone **xPack GNU Arm Embedded GCC** toolchain alongside SoftConsole's bundled **OpenOCD**:

1. **xPack GNU Arm Embedded GCC (`v15.2.1-1.1`):**
   * Extracted to `C:\Tools\xpack-arm-none-eabi-gcc-15.2.1-1.1\`
   * Download from: [xPack Arm GCC Releases](https://github.com)
2. **CMake (3.16+) & Ninja:**
   ```cmd
   winget install --id Kitware.CMake --source winget
   winget install --id Ninja-build.Ninja --source winget
   setx CMAKE_GENERATOR Ninja

3. Microchip Libero SoC & SoftConsole v2022.2:
	* Used to export the SmartFusion2 firmware/ MSS drivers/CMSIS files and provide openocd.exe for JTAG flashing/debugging via FlashPro4/5/6.
4. VS Code Extensions (Optional for IDE Build & Debug):
	*  CMake Tools (ms-vscode.cmake-tools)
	* Cortex-Debug (marus25.cortex-debug)

## 3. Repository Structure

```
lvgl/
├── .gitmodules                # Submodule mapping for LVGL v9.6
├── .gitignore                 # Excludes build/ artifacts
├── README.md                  # Project documentation
└── sf2_hx8347_lvgl/
    ├── .vscode/
    │   ├── launch.json        # Cortex-Debug + OpenOCD eNVM flash & debug config
    │   └── tasks.json         # VS Code Ctrl+Shift+B build task
    ├── firmware/              # Exported from Microchip Libero SoC ("Export Firmware")
    │   ├── CMSIS/             # Includes startup_gcc/*.ld & Arm CMSIS_5 Core headers
    │   ├── drivers/           # mss_spi, mss_gpio, mss_pdma, mss_sys_services, etc.
    │   ├── drivers_config/    # Libero-generated clock & peripheral configs
    │   └── hal/               # SmartFusion2 Hardware Abstraction Layer
    ├── lvgl/                  # LVGL v9.6 Git submodule
    ├── src/
    │   ├── main.c             # SysTick 1 ms timer, LVGL init, and demo UI
    │   ├── hx8347_spi.h       # SPI/GPIO pinout and display resolution defines
    │   └── hx8347_spi.c       # HX8347-D register init & LVGL v9 flush callback
    ├── arm-none-eabi.cmake    # Cross-compiler toolchain configuration
    ├── CMakeLists.txt         # Top-level CMake build configuration
    └── lv_conf.h              # Memory-tuned LVGL configuration for SmartFusion2
```


## 4. Cloning & Setup Instructions

1. Clone this repository recursively (pulls the LVGL submodule automatically):cmd
```
git clone --recurse-submodules https://github.com
cd lvgl\sf2_hx8347_lvgl

```
(If you already cloned the repository without --recurse-submodules, initialize and fetch the LVGL submodule inside the repo root with:)
`git submodule update --init --recursive`

2. Verify CMSIS Core Headers:
Ensure core_cm3.h, cmsis_gcc.h, cmsis_compiler.h, cmsis_version.h, and mpu_armv7.h (from ARM-software/CMSIS_5) exist inside firmware/CMSIS/.
3. Verify Toolchain Path:
Check `TOOLCHAIN_PREFIX` in `arm-none-eabi.cmake` matches your local xPack Arm GCC installation path.

## 5. Building the Firmware


### Command Line (Ninja)

Because CMAKE_TOOLCHAIN_FILE is set inside CMakeLists.txt and CMAKE_GENERATOR=Ninja is set in Windows environment variables, no -D or -G flags are needed:

```
cmd
cmake -B build
cmake --build build
Use code with caution.
```

For a full clean rebuild:
```
cmd
cmake --build build --clean-first
```

Outputs generated in build/:
* sf2_hx8347_lvgl.elf — Executable ELF image with debug symbols (for OpenOCD / GDB)
* sf2_hx8347_lvgl.hex — Intel HEX firmware image for Microchip FlashPro Express eNVM programming
* sf2_hx8347_lvgl.map — Linker memory map showing exact section sizes

### VS Code Shortcut

* Press Ctrl + Shift + B to run the default CMake Build task.

## 6. Flashing & Debugging on SmartFusion2


### Option A: One-Click Flash & Debug in VS Code (F5)

1. Open .vscode/launch.json and update "set DEVICE M2S010" to match your exact SmartFusion2 part number (e.g., M2S010, M2S025, M2S050, M2S060).
2. Connect your FlashPro4/5/6 programmer and power on the target board.
3. Press F5 in VS Code. Cortex-Debug automatically builds the project, launches SoftConsole's OpenOCD with the built-in microsemi-smartfusion2-envm flash driver, programs 0x60000000 (eNVM), resets the board, and halts at main().

### Option B: Command-Line Flashing via OpenOCD

```
"C:\Microchip\SoftConsole-v2022.2-RISC-V\openocd\bin\openocd.exe" ^
  --search "C:\Microchip\SoftConsole-v2022.2-RISC-V\openocd\share\openocd\scripts" ^
  --command "set DEVICE M2S010" ^
  -f board/microsemi-cortex-m3.cfg ^
  -c "program build/sf2_hx8347_lvgl.elf verify reset exit"
```

## 7. Key Configuration & Tuning Notes

* Endianness Byte-Swapping: SmartFusion2 MSS_SPI operates in 8-bit frame mode, while LVGL renders 16-bit RGB565 pixels in little-endian (LSB first). hx8347_lvgl_flush_cb() calls lv_draw_sw_rgb565_swap() before streaming the buffer so pixels arrive at the HX8347-D in big-endian (MSB first) order.
* Screen Orientation & Color Order (Register 0x16): Initialized to 0x68 for 320×240 Landscape, BGR order. If the image appears mirrored or upside down on your panel revision, adjust register 0x16 in hx8347_hw_init() (common values: 0x68, 0xA8, 0x28, or 0xE8).
* eNVM Flash Size (debug-in-microsemi-smartfusion2-envm.ld): Configured for 256 KB (0x00040000). If adding extra fonts or widgets in lv_conf.h, monitor the text output from arm-none-eabi-size so it stays within your device's eNVM capacity.

### Commit & Push to GitHub
```cmd
git add README.md
git commit -m "Update README with recursive submodule clone instructions"
git push
Once you push README.md and test on your SmartFusion2 hardware, let me know if you'd like to add the XPT2046 resistive touch driver or PDMA non-blocking SPI transfers next!

