/**
 * @file    mcu_gpio.h
 * @brief   MCU-specific GPIO driver (low-level)
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * File này chứa driver cấp thấp điều khiển trực tiếp registers của MCU.
 * Đây là layer thấp nhất, phụ thuộc hoàn toàn vào MCU được chọn.
 * 
 * NOTE: File này sẽ khác nhau cho mỗi MCU family.
 */

#ifndef MCU_GPIO_H
#define MCU_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>
#include "hal_gpio.h"

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Enable GPIO port clock
 * @param port GPIO port
 */
void MCU_GPIO_EnableClock(HAL_GPIO_Port_t port);

/**
 * @brief Disable GPIO port clock
 * @param port GPIO port
 */
void MCU_GPIO_DisableClock(HAL_GPIO_Port_t port);

/**
 * @brief Configure GPIO pin (register-level)
 * @param port GPIO port
 * @param pin GPIO pin
 * @param mode Pin mode
 * @param pull Pull-up/pull-down configuration
 * @param speed Output speed
 */
void MCU_GPIO_ConfigPin(HAL_GPIO_Port_t port, uint16_t pin,
                        HAL_GPIO_Mode_t mode, HAL_GPIO_Pull_t pull,
                        HAL_GPIO_Speed_t speed);

/**
 * @brief Set GPIO pin (register-level)
 * @param port GPIO port
 * @param pin GPIO pin
 */
void MCU_GPIO_SetPin(HAL_GPIO_Port_t port, uint16_t pin);

/**
 * @brief Reset GPIO pin (register-level)
 * @param port GPIO port
 * @param pin GPIO pin
 */
void MCU_GPIO_ResetPin(HAL_GPIO_Port_t port, uint16_t pin);

/**
 * @brief Read GPIO pin (register-level)
 * @param port GPIO port
 * @param pin GPIO pin
 * @return Pin state
 */
uint8_t MCU_GPIO_ReadPin(HAL_GPIO_Port_t port, uint16_t pin);

/**
 * @brief Toggle GPIO pin (register-level)
 * @param port GPIO port
 * @param pin GPIO pin
 */
void MCU_GPIO_TogglePin(HAL_GPIO_Port_t port, uint16_t pin);

#ifdef __cplusplus
}
#endif

#endif /* MCU_GPIO_H */

