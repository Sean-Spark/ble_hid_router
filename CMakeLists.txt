cmake_minimum_required(VERSION 3.20.0)

# 預設使用 pyocd 搭配 RP2040 Debugprobe 進行燒錄與除錯
set(BOARD_FLASH_RUNNER pyocd)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(ble_hid_router)

target_sources(app PRIVATE src/main.c)

