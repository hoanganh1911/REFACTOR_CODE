/**
 * @file    bsp_config.h
 * @brief   Board Support Package Configuration
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * BSP configuration using board-specific pin numbers.
 * Pin numbers are defined in board_pins.h for portability.
 */

#ifndef BSP_CONFIG_H
#define BSP_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "../../HAL/Inc/hal_gpio.h"
#include "board_pins.h"

/*============================================================================*/
/* LED CONFIGURATION                                                          */
/*============================================================================*/

/* LED 1 Configuration (Built-in LED) */
#define BSP_LED1_PIN        LED_BUILTIN

/* LED 2 Configuration (External LED on D8) */
#define BSP_LED2_PIN        D8

/* LED 3 Configuration (External LED on D9) */
#define BSP_LED3_PIN        D9

/* LED Active State (0 = Active Low, 1 = Active High) */
#define BSP_LED_ACTIVE_STATE    1

/*============================================================================*/
/* BUTTON CONFIGURATION                                                       */
/*============================================================================*/

/* Button 1 Configuration (on D2) */
#define BSP_BUTTON1_PIN     D2

/* Button 2 Configuration (on D3) */
#define BSP_BUTTON2_PIN     D3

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

/* UART TX/RX Pins */
#define BSP_UART1_TX_PIN    UART1_TX
#define BSP_UART1_RX_PIN    UART1_RX

/*============================================================================*/
/* BOARD INFORMATION                                                          */
/*============================================================================*/

#define BSP_BOARD_NAME          "Custom Development Board"
#define BSP_BOARD_VERSION       "v2.0"

/*============================================================================*/
/* EXAMPLE PIN DEFINITIONS FOR PERIPHERALS                                   */
/*============================================================================*/

/* SPI Pins */
#define BSP_SPI1_SCK_PIN    SPI1_SCK
#define BSP_SPI1_MISO_PIN   SPI1_MISO
#define BSP_SPI1_MOSI_PIN   SPI1_MOSI
#define BSP_SPI1_CS_PIN     SPI1_CS

/* I2C Pins */
#define BSP_I2C1_SCL_PIN    I2C1_SCL
#define BSP_I2C1_SDA_PIN    I2C1_SDA

/* ADC Pins */
#define BSP_ADC1_PIN        A0
#define BSP_ADC2_PIN        A1

#ifdef __cplusplus
}
#endif

#endif /* BSP_CONFIG_H */
