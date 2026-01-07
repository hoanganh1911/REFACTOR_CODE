/**
 * @file    hal_gpio.h
 * @brief   Hardware Abstraction Layer for GPIO
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * GPIO HAL cung cấp interface trừu tượng để điều khiển GPIO pins
 * mà không phụ thuộc vào chi tiết phần cứng cụ thể của MCU.
 * 
 * Lợi ích:
 * - Portable: Dễ chuyển sang MCU khác
 * - Reusable: Có thể dùng lại cho nhiều dự án
 * - Abstracted: Ẩn chi tiết register-level
 */

#ifndef HAL_GPIO_H
#define HAL_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>
#include <stdbool.h>

/*============================================================================*/
/* DEFINES                                                                    */
/*============================================================================*/

/* Pin state constants */
#define HAL_GPIO_LOW        0
#define HAL_GPIO_HIGH       1

/* Maximum pin number (depends on MCU, typically 0-127) */
#define HAL_GPIO_PIN_MAX    127

/*============================================================================*/
/* TYPES                                                                      */
/*============================================================================*/

/**
 * @brief GPIO pin number type (Pure abstraction - just a number)
 * 
 * Pin numbers are simple integers: 0, 1, 2, 3, ...
 * No hardware-specific naming (no PA, PB, PC etc.)
 * 
 * Mapping from pin number to actual hardware pins is done
 * in the MCU/Board layer, not here in HAL.
 * 
 * Example usage:
 * @code
 * #define LED_PIN  13  // Board-specific definition
 * hal_gpio_pin_mode(LED_PIN, HAL_GPIO_MODE_OUTPUT);
 * @endcode
 */
typedef uint8_t hal_gpio_pin_t;

/**
 * @brief GPIO pin mode
 */
typedef enum {
    HAL_GPIO_MODE_INPUT = 0,        /**< Input mode */
    HAL_GPIO_MODE_OUTPUT,           /**< Output push-pull mode */
    HAL_GPIO_MODE_OUTPUT_OD,        /**< Output open-drain mode */
    HAL_GPIO_MODE_INPUT_PULLUP,     /**< Input with pull-up */
    HAL_GPIO_MODE_INPUT_PULLDOWN,   /**< Input with pull-down */
    HAL_GPIO_MODE_ALTERNATE,        /**< Alternate function mode */
    HAL_GPIO_MODE_ANALOG            /**< Analog mode */
} hal_gpio_mode_t;

/**
 * @brief GPIO pull-up/pull-down configuration
 */
typedef enum {
    HAL_GPIO_PULL_NONE = 0,
    HAL_GPIO_PULL_UP,
    HAL_GPIO_PULL_DOWN
} hal_gpio_pull_t;

/**
 * @brief GPIO output speed
 */
typedef enum {
    HAL_GPIO_SPEED_LOW = 0,
    HAL_GPIO_SPEED_MEDIUM,
    HAL_GPIO_SPEED_HIGH,
    HAL_GPIO_SPEED_VERY_HIGH
} hal_gpio_speed_t;

/**
 * @brief GPIO pin state
 */
typedef enum {
    HAL_GPIO_STATE_LOW = 0,     /**< Low level (0V) */
    HAL_GPIO_STATE_HIGH = 1     /**< High level (3.3V or 5V) */
} hal_gpio_state_t;

/**
 * @brief GPIO status codes
 */
typedef enum {
    HAL_GPIO_OK = 0,
    HAL_GPIO_ERROR,
    HAL_GPIO_INVALID_PARAM
} hal_gpio_status_t;

/**
 * @brief GPIO pin configuration structure
 */
typedef struct {
    hal_gpio_pin_t      pin;        /**< GPIO pin number */
    hal_gpio_mode_t     mode;       /**< GPIO mode */
    hal_gpio_speed_t    speed;      /**< Output speed (optional) */
} hal_gpio_config_t;

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES - Arduino-style API                            */
/*============================================================================*/

/**
 * @brief Configure GPIO pin mode (similar to Arduino pinMode)
 * @param pin GPIO pin number (0, 1, 2, 3, ...)
 * @param mode Pin mode (INPUT, OUTPUT, etc.)
 * @return HAL_GPIO_OK if successful
 * 
 * @example
 * #define LED_PIN 13
 * hal_gpio_pin_mode(LED_PIN, HAL_GPIO_MODE_OUTPUT);
 * hal_gpio_pin_mode(0, HAL_GPIO_MODE_INPUT_PULLUP);
 */
hal_gpio_status_t hal_gpio_pin_mode(hal_gpio_pin_t pin, hal_gpio_mode_t mode);

/**
 * @brief Write digital value to GPIO pin (similar to Arduino digitalWrite)
 * @param pin GPIO pin number (0, 1, 2, 3, ...)
 * @param state Pin state (HIGH or LOW)
 * @return HAL_GPIO_OK if successful
 * 
 * @example
 * hal_gpio_digital_write(13, HAL_GPIO_STATE_HIGH);
 * hal_gpio_digital_write(LED_PIN, HAL_GPIO_STATE_LOW);
 */
hal_gpio_status_t hal_gpio_digital_write(hal_gpio_pin_t pin, hal_gpio_state_t state);

/**
 * @brief Read digital value from GPIO pin (similar to Arduino digitalRead)
 * @param pin GPIO pin number (0, 1, 2, 3, ...)
 * @return Pin state (HIGH or LOW)
 * 
 * @example
 * if (hal_gpio_digital_read(BUTTON_PIN) == HAL_GPIO_STATE_HIGH) {
 *     // Button pressed
 * }
 */
hal_gpio_state_t hal_gpio_digital_read(hal_gpio_pin_t pin);

/**
 * @brief Toggle GPIO pin state
 * @param pin GPIO pin number (0, 1, 2, 3, ...)
 * @return HAL_GPIO_OK if successful
 * 
 * @example
 * hal_gpio_toggle(LED_PIN);  // Toggle LED
 */
hal_gpio_status_t hal_gpio_toggle(hal_gpio_pin_t pin);

/*============================================================================*/
/* ADVANCED FUNCTION PROTOTYPES                                               */
/*============================================================================*/

/**
 * @brief Configure GPIO pin with advanced options
 * @param config Pointer to configuration structure
 * @return HAL_GPIO_OK if successful
 */
hal_gpio_status_t hal_gpio_config(const hal_gpio_config_t* config);

#ifdef __cplusplus
}
#endif

#endif /* HAL_GPIO_H */

