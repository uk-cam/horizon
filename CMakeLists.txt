cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD waveshare_rp2040_lcd_0.96)

include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(artificial_horizon C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

file(GLOB SOURCES "src/*.c")

add_executable(horizon ${SOURCES})

# Exclude test.c
list(FILTER SOURCES EXCLUDE REGEX ".*test\\.c$")

target_link_libraries(horizon
    pico_stdlib
    hardware_i2c
    hardware_spi
    hardware_pwm
    hardware_adc
    hardware_dma
    hardware_clocks
)

target_include_directories(horizon PRIVATE src)

pico_add_extra_outputs(horizon)
pico_enable_stdio_usb(horizon 1)
pico_enable_stdio_uart(horizon 0)
