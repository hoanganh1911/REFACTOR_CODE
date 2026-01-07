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
#define HAL_GPIO_PIN_0      (0x0001U)
#define HAL_GPIO_PIN_1      (0x0002U)
#define HAL_GPIO_PIN_2      (0x0004U)
#define HAL_GPIO_PIN_3      (0x0008U)
#define HAL_GPIO_PIN_4      (0x0010U)
#define HAL_GPIO_PIN_5      (0x0020U)
#define HAL_GPIO_PIN_6      (0x0040U)
#define HAL_GPIO_PIN_7      (0x0080U)
#define HAL_GPIO_PIN_8      (0x0100U)
#define HAL_GPIO_PIN_9      (0x0200U)
#define HAL_GPIO_PIN_10     (0x0400U)
#define HAL_GPIO_PIN_11     (0x0800U)
#define HAL_GPIO_PIN_12     (0x1000U)
#define HAL_GPIO_PIN_13     (0x2000U)
#define HAL_GPIO_PIN_14     (0x4000U)
#define HAL_GPIO_PIN_15     (0x8000U)
#define HAL_GPIO_PIN_ALL    (0xFFFFU)

/*============================================================================*/
/* TYPES                                                                      */
/*============================================================================*/

/**
 * @brief GPIO port enumeration
 */
typedef enum {
    HAL_GPIO_PORT_A = 0,
    HAL_GPIO_PORT_B,
    HAL_GPIO_PORT_C,
    HAL_GPIO_PORT_D,
    HAL_GPIO_PORT_E,
    HAL_GPIO_PORT_MAX
} HAL_GPIO_Port_t;

/**
 * @brief GPIO pin mode
 */
typedef enum {
    HAL_GPIO_MODE_INPUT = 0,
    HAL_GPIO_MODE_OUTPUT,
    HAL_GPIO_MODE_ALTERNATE,
    HAL_GPIO_MODE_ANALOG
} HAL_GPIO_Mode_t;

/**
 * @brief GPIO pull-up/pull-down configuration
 */
typedef enum {
    HAL_GPIO_PULL_NONE = 0,
    HAL_GPIO_PULL_UP,
    HAL_GPIO_PULL_DOWN
} HAL_GPIO_Pull_t;

/**
 * @brief GPIO output speed
 */
typedef enum {
    HAL_GPIO_SPEED_LOW = 0,
    HAL_GPIO_SPEED_MEDIUM,
    HAL_GPIO_SPEED_HIGH,
    HAL_GPIO_SPEED_VERY_HIGH
} HAL_GPIO_Speed_t;

/**
 * @brief GPIO pin state
 */
typedef enum {
    HAL_GPIO_PIN_RESET = 0,
    HAL_GPIO_PIN_SET
} HAL_GPIO_PinState_t;

/**
 * @brief GPIO status codes
 */
typedef enum {
    HAL_GPIO_OK = 0,
    HAL_GPIO_ERROR,
    HAL_GPIO_INVALID_PARAM
} HAL_GPIO_Status_t;

/**
 * @brief GPIO pin configuration structure
 */
typedef struct {
    uint16_t            Pin;        /**< GPIO pin number(s) */
    HAL_GPIO_Mode_t     Mode;       /**< GPIO mode */
    HAL_GPIO_Pull_t     Pull;       /**< Pull-up or pull-down */
    HAL_GPIO_Speed_t    Speed;      /**< Output speed */
} HAL_GPIO_Config_t;

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize GPIO port
 * @param port GPIO port to initialize
 * @return HAL_GPIO_OK if successful
 */
HAL_GPIO_Status_t HAL_GPIO_Init(HAL_GPIO_Port_t port);

/**
 * @brief Configure GPIO pin
 * @param port GPIO port
 * @param config Pointer to configuration structure
 * @return HAL_GPIO_OK if successful
 */
HAL_GPIO_Status_t HAL_GPIO_ConfigPin(HAL_GPIO_Port_t port, 
                                     const HAL_GPIO_Config_t* config);

/**
 * @brief Write to GPIO pin
 * @param port GPIO port
 * @param pin GPIO pin number
 * @param state Pin state (SET or RESET)
 * @return HAL_GPIO_OK if successful
 */
HAL_GPIO_Status_t HAL_GPIO_WritePin(HAL_GPIO_Port_t port, 
                                    uint16_t pin, 
                                    HAL_GPIO_PinState_t state);

/**
 * @brief Read GPIO pin state
 * @param port GPIO port
 * @param pin GPIO pin number
 * @return Pin state (SET or RESET)
 */
HAL_GPIO_PinState_t HAL_GPIO_ReadPin(HAL_GPIO_Port_t port, uint16_t pin);

/**
 * @brief Toggle GPIO pin
 * @param port GPIO port
 * @param pin GPIO pin number
 * @return HAL_GPIO_OK if successful
 */
HAL_GPIO_Status_t HAL_GPIO_TogglePin(HAL_GPIO_Port_t port, uint16_t pin);

/**
 * @brief De-initialize GPIO port
 * @param port GPIO port
 * @return HAL_GPIO_OK if successful
 */
HAL_GPIO_Status_t HAL_GPIO_DeInit(HAL_GPIO_Port_t port);

#ifdef __cplusplus
}
#endif

#endif /* HAL_GPIO_H */

