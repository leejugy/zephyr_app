# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.28.0)

set(BOARD_DIRECTORIES ${CMAKE_CURRENT_LIST_DIR}/../../zephyr_board/stm32_h743xih6_custom_boot)
set(BOARD_DIRECTORIES ${CMAKE_CURRENT_LIST_DIR}/../../zephyr_board/your_board_name)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(bootloader)

target_sources(app PRIVATE 
    # source
    src/main.c
    src/app_boot.c
    # api
    api/api_i2c.c
    api/api_uart.c
    api/api_sd.c
    api/api_ymodem.c
    api/api_start.c
    api/api_shell.c
)

target_include_directories(app PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/api
)
