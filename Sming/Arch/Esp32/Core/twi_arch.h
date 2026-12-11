/*
 * twi_arch.h - Platform-specific code
 *
 * See Sming/Core/si2c.cpp
 *
 */

#pragma once

#include <esp_idf_version.h>
#include <hal/gpio_types.h>
#define gpio_drive_cap_t uint32_t
#include <hal/gpio_ll.h>

/*
 * Use the ESP-IDF hardware I2C master driver when available.
 *
 * The software (bit-banged) implementation remains available by defining
 * ESP32_I2C_USE_HARDWARE=0 as a global flag, either in an application
 * component.mk:
 *
 *     GLOBAL_CFLAGS += -DESP32_I2C_USE_HARDWARE=0
 *
 * or on the command line:
 *
 *     make GLOBAL_CFLAGS=-DESP32_I2C_USE_HARDWARE=0
 */
#ifndef ESP32_I2C_USE_HARDWARE
#define ESP32_I2C_USE_HARDWARE 1
#endif

// The bus-device model API was introduced in IDF v5.2
#if ESP_IDF_VERSION < ESP_IDF_VERSION_VAL(5, 2, 0)
#undef ESP32_I2C_USE_HARDWARE
#define ESP32_I2C_USE_HARDWARE 0
#endif

#define WIRE_USE_HARDWARE ESP32_I2C_USE_HARDWARE

//Enable SDA (becomes output and since GPO is 0 for the pin, it will pull the line low)
#define SDA_LOW() gpio_ll_output_enable(&GPIO, gpio_num_t(twi_sda))
//Disable SDA (becomes input and since it has pullup it will go high)
#define SDA_HIGH() gpio_ll_output_disable(&GPIO, gpio_num_t(twi_sda))
#define SDA_READ() (gpio_ll_get_level(&GPIO, gpio_num_t(twi_sda)) != 0)
#define SCL_LOW() gpio_ll_output_enable(&GPIO, gpio_num_t(twi_scl))
#define SCL_HIGH() gpio_ll_output_disable(&GPIO, gpio_num_t(twi_scl))
#define SCL_READ() (gpio_ll_get_level(&GPIO, gpio_num_t(twi_scl)) != 0)

#define DEFAULT_SDA_PIN 21
#define DEFAULT_SCL_PIN 22
