cmake_minimum_required(VERSION 3.24)

project(AutoCoolerSTM32F401 C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(MCU_FLAGS
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
)

add_executable(auto_cooler.elf
    src/main.c
    src/startup_stm32f401xe.c
    src/system_stm32f401.c
    src/mcal/mcal_adc.c
    src/mcal/mcal_dma.c
    src/mcal/mcal_gpio.c
    src/mcal/mcal_nvic.c
    src/mcal/mcal_rcc.c
    src/mcal/mcal_systick.c
    src/mcal/mcal_tim_pwm.c
    src/hal/alarm_led.c
    src/hal/dc_fan.c
    src/hal/lcd1602.c
    src/hal/lm35.c
    src/app/application.c
    src/app/cooling_state_machine.c
)

target_include_directories(auto_cooler.elf PRIVATE
    include
    include/app
    include/hal
    include/mcal
)

target_compile_options(auto_cooler.elf PRIVATE
    ${MCU_FLAGS}
    -Wall
    -Wextra
    -Werror
    -ffunction-sections
    -fdata-sections
    -fno-common
)

target_link_options(auto_cooler.elf PRIVATE
    ${MCU_FLAGS}
    -T${CMAKE_SOURCE_DIR}/cmake/linker/STM32F401xE.ld
    -Wl,-Map=${CMAKE_BINARY_DIR}/auto_cooler.map
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    -nostartfiles
)

add_custom_command(TARGET auto_cooler.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:auto_cooler.elf> ${CMAKE_BINARY_DIR}/auto_cooler.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:auto_cooler.elf> ${CMAKE_BINARY_DIR}/auto_cooler.bin
    COMMENT "Generating HEX and BIN images"
)
