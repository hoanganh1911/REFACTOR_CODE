/**
 * @file    esp32_gpio.c
 * @brief   ESP32-specific GPIO driver implementation
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * GPIO driver for ESP32 microcontrollers using ESP-IDF.
 * Uses ESP-IDF GPIO driver API for GPIO control.
 * 
 * Supported platforms:
 * - ESP32
 * - ESP32-S2
 * - ESP32-S3
 * - ESP32-C3
 * 
 * This file should only be compiled when MCU_ESP32 is defined.
 * 
 * @note Requires ESP-IDF framework to be installed and configured.
 */

#include "../Inc/esp32_gpio.h"
#include "../../Config/mcu_config.h"

#if defined(MCU_ESP32)

#include "driver/gpio.h"

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

void esp32_gpio_config_pin(uint8_t pin, hal_gpio_mode_t mode,
                           hal_gpio_pull_t pull, hal_gpio_speed_t speed)
{
    (void)speed;  /* ESP32 doesn't have configurable GPIO speed */
    
    gpio_config_t io_conf = {0};
    io_conf.pin_bit_mask = (1ULL << pin);
    
    /* Configure mode */
    switch (mode) {
        case HAL_GPIO_MODE_INPUT:
        case HAL_GPIO_MODE_INPUT_PULLUP:
        case HAL_GPIO_MODE_INPUT_PULLDOWN:
            io_conf.mode = GPIO_MODE_INPUT;
            break;
            
        case HAL_GPIO_MODE_OUTPUT:
            io_conf.mode = GPIO_MODE_OUTPUT;
            break;
            
        case HAL_GPIO_MODE_OUTPUT_OD:
            io_conf.mode = GPIO_MODE_OUTPUT_OD;
            break;
            
        case HAL_GPIO_MODE_ALTERNATE:
            /* ESP32 alternate functions are handled differently */
            io_conf.mode = GPIO_MODE_INPUT_OUTPUT;
            break;
            
        case HAL_GPIO_MODE_ANALOG:
            /* For analog, typically no GPIO config needed */
            return;
            
        default:
            return;
    }
    
    /* Configure pull-up/pull-down */
    switch (pull) {
        case HAL_GPIO_PULL_UP:
            io_conf.pull_up_en = GPIO_PULLUP_ENABLE;
            io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
            break;
            
        case HAL_GPIO_PULL_DOWN:
            io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
            io_conf.pull_down_en = GPIO_PULLDOWN_ENABLE;
            break;
            
        case HAL_GPIO_PULL_NONE:
        default:
            io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
            io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
            break;
    }
    
    /* No interrupt by default */
    io_conf.intr_type = GPIO_INTR_DISABLE;
    
    /* Configure GPIO */
    gpio_config(&io_conf);
}

void esp32_gpio_set_pin(uint8_t pin)
{
    gpio_set_level((gpio_num_t)pin, 1);
}

void esp32_gpio_reset_pin(uint8_t pin)
{
    gpio_set_level((gpio_num_t)pin, 0);
}

uint8_t esp32_gpio_read_pin(uint8_t pin)
{
    return (uint8_t)gpio_get_level((gpio_num_t)pin);
}

void esp32_gpio_toggle_pin(uint8_t pin)
{
    /* Read current state and toggle */
    uint8_t current_state = gpio_get_level((gpio_num_t)pin);
    gpio_set_level((gpio_num_t)pin, !current_state);
}

#endif /* MCU_ESP32 */
