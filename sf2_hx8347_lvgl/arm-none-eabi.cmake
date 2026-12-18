set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(TOOLCHAIN_PREFIX "C:/Tools/xpack-arm-none-eabi-gcc-15.2.1-1.1/bin/arm-none-eabi-")

set(CMAKE_C_COMPILER   "${TOOLCHAIN_PREFIX}gcc.exe")
set(CMAKE_ASM_COMPILER "${TOOLCHAIN_PREFIX}gcc.exe")
set(CMAKE_OBJCOPY      "${TOOLCHAIN_PREFIX}objcopy.exe")
set(CMAKE_SIZE         "${TOOLCHAIN_PREFIX}size.exe")

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(MCU_FLAGS "-mcpu=cortex-m3 -mthumb -mfloat-abi=soft")
#set(CMAKE_C_FLAGS_INIT   "${MCU_FLAGS} -O2 -ffunction-sections -fdata-sections -Wall")
#set(CMAKE_C_FLAGS_INIT   "${MCU_FLAGS} -Os -ffunction-sections -fdata-sections -Wall")
set(CMAKE_C_FLAGS_INIT   "${MCU_FLAGS} -Os -g3 -ffunction-sections -fdata-sections -Wall")

set(CMAKE_ASM_FLAGS_INIT "${MCU_FLAGS} -x assembler-with-cpp")
