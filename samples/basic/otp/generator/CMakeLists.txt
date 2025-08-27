# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(otp_generator)

# Ensure the app dir is on the include path (for mbedtls_config.h)
zephyr_include_directories(.)

# Explicitly link against mbedTLS
zephyr_link_libraries(mbedTLS)

target_sources(app PRIVATE src/main.c)
