/**
 * @file    bsp_config.h
 * @brief   Board Support Package Configuration
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * File này chứa cấu hình board-specific cho các thành phần BSP.
 * Khi chuyển sang board khác, chỉ cần thay đổi file này.
 */

#ifndef BSP_CONFIG_H
#define BSP_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "hal_gpio.h"

/*============================================================================*/
/* LED CONFIGURATION                                                          */
/*============================================================================*/

/* LED 1 Configuration (e.g., Green LED) */
#define BSP_LED1_PORT       HAL_GPIO_PORT_A
#define BSP_LED1_PIN        HAL_GPIO_PIN_5

/* LED 2 Configuration (e.g., Red LED) */
#define BSP_LED2_PORT       HAL_GPIO_PORT_B
#define BSP_LED2_PIN        HAL_GPIO_PIN_0

/* LED 3 Configuration (e.g., Blue LED) */
#define BSP_LED3_PORT       HAL_GPIO_PORT_B
#define BSP_LED3_PIN        HAL_GPIO_PIN_1

/* LED Active State (0 = Active Low, 1 = Active High) */
#define BSP_LED_ACTIVE_STATE    1

/*============================================================================*/
/* BUTTON CONFIGURATION                                                       */
/*============================================================================*/

/* Button 1 Configuration (e.g., User Button) */
#define BSP_BUTTON1_PORT    HAL_GPIO_PORT_C
#define BSP_BUTTON1_PIN     HAL_GPIO_PIN_13

/* Button 2 Configuration */
#define BSP_BUTTON2_PORT    HAL_GPIO_PORT_C
#define BSP_BUTTON2_PIN     HAL_GPIO_PIN_14

/* Button Pressed State (0 = Active Low, 1 = Active High) */
#define BSP_BUTTON_PRESSED_STATE    0

/* Button Debounce Time (milliseconds) */
#define BSP_BUTTON_DEBOUNCE_TIME    50

/*============================================================================*/
/* UART CONFIGURATION                                                         */
/*============================================================================*/

/* Debug UART Configuration */
#define BSP_DEBUG_UART          HAL_UART_1
#define BSP_DEBUG_UART_BAUD     HAL_UART_BAUD_115200

/*============================================================================*/
/* BOARD INFORMATION                                                          */
/*============================================================================*/

#define BSP_BOARD_NAME          "Custom Development Board"
#define BSP_BOARD_VERSION       "v1.0"

#ifdef __cplusplus
}
#endif

#endif /* BSP_CONFIG_H */

