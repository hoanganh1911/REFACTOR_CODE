/**
 * @file    bsp_led.h
 * @brief   Board Support Package - LED Driver
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * BSP LED driver cung cấp interface để điều khiển LED trên board.
 * Driver này phụ thuộc vào HAL GPIO layer.
 * 
 * BSP layer tách biệt cấu hình board-specific khỏi driver layer,
 * giúp dễ dàng chuyển đổi giữa các board khác nhau.
 */

#ifndef BSP_LED_H
#define BSP_LED_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>
#include <stdbool.h>

/*============================================================================*/
/* TYPES                                                                      */
/*============================================================================*/

/**
 * @brief LED identifiers
 */
typedef enum {
    BSP_LED_1 = 0,      /**< LED 1 (e.g., Green) */
    BSP_LED_2,          /**< LED 2 (e.g., Red) */
    BSP_LED_3,          /**< LED 3 (e.g., Blue) */
    BSP_LED_MAX
} BSP_LED_t;

/**
 * @brief LED state
 */
typedef enum {
    BSP_LED_OFF = 0,
    BSP_LED_ON
} BSP_LED_State_t;

/**
 * @brief BSP status codes
 */
typedef enum {
    BSP_LED_OK = 0,
    BSP_LED_ERROR,
    BSP_LED_INVALID_PARAM
} BSP_LED_Status_t;

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize all LEDs
 * @return BSP_LED_OK if successful
 */
BSP_LED_Status_t BSP_LED_Init(void);

/**
 * @brief Turn LED on
 * @param led LED identifier
 * @return BSP_LED_OK if successful
 */
BSP_LED_Status_t BSP_LED_On(BSP_LED_t led);

/**
 * @brief Turn LED off
 * @param led LED identifier
 * @return BSP_LED_OK if successful
 */
BSP_LED_Status_t BSP_LED_Off(BSP_LED_t led);

/**
 * @brief Toggle LED
 * @param led LED identifier
 * @return BSP_LED_OK if successful
 */
BSP_LED_Status_t BSP_LED_Toggle(BSP_LED_t led);

/**
 * @brief Set LED state
 * @param led LED identifier
 * @param state Desired state (ON or OFF)
 * @return BSP_LED_OK if successful
 */
BSP_LED_Status_t BSP_LED_SetState(BSP_LED_t led, BSP_LED_State_t state);

/**
 * @brief Get LED state
 * @param led LED identifier
 * @return Current LED state
 */
BSP_LED_State_t BSP_LED_GetState(BSP_LED_t led);

/**
 * @brief Turn all LEDs on
 * @return BSP_LED_OK if successful
 */
BSP_LED_Status_t BSP_LED_AllOn(void);

/**
 * @brief Turn all LEDs off
 * @return BSP_LED_OK if successful
 */
BSP_LED_Status_t BSP_LED_AllOff(void);

#ifdef __cplusplus
}
#endif

#endif /* BSP_LED_H */

