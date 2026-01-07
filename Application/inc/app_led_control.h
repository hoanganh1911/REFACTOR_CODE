/**
 * @file    app_led_control.h
 * @brief   Application - LED Control Module
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * Module điều khiển LED ở application level.
 * Sử dụng BSP LED driver.
 */

#ifndef APP_LED_CONTROL_H
#define APP_LED_CONTROL_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>

/*============================================================================*/
/* TYPES                                                                      */
/*============================================================================*/

/**
 * @brief LED blink pattern
 */
typedef enum {
    APP_LED_PATTERN_OFF = 0,        /**< LED off */
    APP_LED_PATTERN_ON,             /**< LED on */
    APP_LED_PATTERN_BLINK_SLOW,     /**< Slow blink (1Hz) */
    APP_LED_PATTERN_BLINK_FAST,     /**< Fast blink (5Hz) */
    APP_LED_PATTERN_HEARTBEAT       /**< Heartbeat pattern */
} App_LED_Pattern_t;

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize LED control module
 */
void App_LED_Init(void);

/**
 * @brief Set LED pattern
 * @param pattern Desired pattern
 */
void App_LED_SetPattern(App_LED_Pattern_t pattern);

/**
 * @brief Process LED patterns (call periodically)
 */
void App_LED_Process(void);

/**
 * @brief Run LED startup sequence
 */
void App_LED_StartupSequence(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_LED_CONTROL_H */

