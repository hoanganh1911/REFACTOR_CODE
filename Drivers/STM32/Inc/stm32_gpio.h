/**
 * @file    stm32_gpio.h
 * @brief   STM32-specific GPIO driver (low-level)
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * STM32-specific GPIO implementation.
 * This layer handles the mapping from abstract pin numbers (0, 1, 2...)
 * to actual hardware pins (PA0, PB5, PC13, etc.).
 * 
 * Direct register access for STM32F4/H7 series.
 */

#ifndef STM32_GPIO_H
#define STM32_GPIO_H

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
void stm32_gpio_config_pin(uint8_t pin, hal_gpio_mode_t mode, 
                           hal_gpio_pull_t pull, hal_gpio_speed_t speed);

/**
 * @brief Set GPIO pin to HIGH
 * @param pin Abstract pin number
 */
void stm32_gpio_set_pin(uint8_t pin);

/**
 * @brief Set GPIO pin to LOW
 * @param pin Abstract pin number
 */
void stm32_gpio_reset_pin(uint8_t pin);

/**
 * @brief Read GPIO pin state
 * @param pin Abstract pin number
 * @return Pin state (0 or 1)
 */
uint8_t stm32_gpio_read_pin(uint8_t pin);

/**
 * @brief Toggle GPIO pin
 * @param pin Abstract pin number
 */
void stm32_gpio_toggle_pin(uint8_t pin);

#ifdef __cplusplus
}
#endif

#endif /* STM32_GPIO_H */
