/**
 * @file    esp32_gpio.h
 * @brief   ESP32-specific GPIO driver (low-level)
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * ESP32-specific GPIO implementation.
 * This layer handles GPIO operations using ESP-IDF APIs.
 * ESP32 has pin-based GPIO architecture (GPIO0-GPIO39).
 */

#ifndef ESP32_GPIO_H
#define ESP32_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>
#include "../../HAL/Inc/hal_gpio.h"

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Configure GPIO pin
 * 
 * @param pin Abstract pin number (0, 1, 2, 3...)
 * @param mode Pin mode
 * @param pull Pull-up/pull-down configuration
 * @param speed Output speed
 * 
 * @note MCU layer is responsible for:
 *       - Enabling clock for the GPIO port
 *       - Mapping pin number to actual hardware pin
 *       - Configuring hardware registers
 */
void esp32_gpio_config_pin(uint8_t pin, hal_gpio_mode_t mode, 
                           hal_gpio_pull_t pull, hal_gpio_speed_t speed);

/**
 * @brief Set GPIO pin to HIGH
 * @param pin GPIO pin number (0-39)
 */
void esp32_gpio_set_pin(uint8_t pin);

/**
 * @brief Set GPIO pin to LOW
 * @param pin GPIO pin number (0-39)
 */
void esp32_gpio_reset_pin(uint8_t pin);

/**
 * @brief Read GPIO pin state
 * @param pin GPIO pin number (0-39)
 * @return Pin state (0 or 1)
 */
uint8_t esp32_gpio_read_pin(uint8_t pin);

/**
 * @brief Toggle GPIO pin
 * @param pin GPIO pin number (0-39)
 */
void esp32_gpio_toggle_pin(uint8_t pin);

#ifdef __cplusplus
}
#endif

#endif /* ESP32_GPIO_H */
