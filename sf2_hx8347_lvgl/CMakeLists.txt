cmake_minimum_required(VERSION 3.16)

# Automatically load the Arm GCC toolchain every time without needing -D
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/arm-none-eabi.cmake" CACHE FILEPATH "" FORCE)

project(sf2_hx8347_lvgl C ASM)

# 1. Configure LVGL v9
set(LV_CONF_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lv_conf.h" CACHE STRING "" FORCE)
set(LV_CONF_BUILD_DISABLE_EXAMPLES ON CACHE BOOL "" FORCE)
set(LV_CONF_BUILD_DISABLE_DEMOS ON CACHE BOOL "" FORCE)
add_subdirectory(lvgl)

# 2. Gather Libero-exported SmartFusion2 Firmware files
file(GLOB_RECURSE SF2_SOURCES
    "firmware/CMSIS/*.c"
    "firmware/CMSIS/startup_gcc/*.S"
    "firmware/drivers/*.c"
    "firmware/drivers_config/*.c"
    "firmware/hal/*.c"
)

# 3. Create Firmware Executable
add_executable(${PROJECT_NAME}.elf
    src/main.c
    src/hx8347_spi.c
    ${SF2_SOURCES}
)

target_include_directories(${PROJECT_NAME}.elf PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    src
    firmware/CMSIS
    firmware/drivers/mss_spi
    firmware/drivers/mss_gpio
    firmware/drivers_config/sys_config
    firmware/hal
)

# 4. Linker Script (Verify exact filename in firmware/CMSIS/startup_gcc/)
# Use 'production-execute-in-place.ld' for eNVM flash or 'debug-in-microsemi-smartfusion2-esram.ld' for RAM debugging
set(LINKER_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/firmware/CMSIS/startup_gcc/debug-in-microsemi-smartfusion2-envm.ld")

target_link_options(${PROJECT_NAME}.elf PRIVATE
    -T${LINKER_SCRIPT}
    -Wl,--gc-sections
    -Wl,--no-warn-rwx-segments
    -Wl,-Map=${PROJECT_NAME}.map
    --specs=nosys.specs
    --specs=nano.specs
)

target_link_libraries(${PROJECT_NAME}.elf PRIVATE lvgl)

# 5. Output HEX file and print RAM/Flash usage
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex ${PROJECT_NAME}.elf ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_SIZE} ${PROJECT_NAME}.elf
)
