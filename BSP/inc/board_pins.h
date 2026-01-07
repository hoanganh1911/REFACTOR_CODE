/**
 * @file    board_pins.h
 * @brief   Board-specific pin definitions
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * This file defines the pin numbers for your specific board.
 * Change these values when porting to a different board.
 * 
 * Pin numbers are simple integers that map to physical pins
 * through the MCU layer's pin mapping table.
 */

#ifndef BOARD_PINS_H
#define BOARD_PINS_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* BOARD SELECTION                                                            */
/*============================================================================*/

/* Uncomment your board */
#define BOARD_STM32_BLUEPILL
/* #define BOARD_ESP32_DEVKIT */
/* #define BOARD_CUSTOM */

/*============================================================================*/
/* PIN DEFINITIONS                                                            */
/*============================================================================*/

#if defined(BOARD_STM32_BLUEPILL)
/*
 * STM32 Blue Pill Board Pin Definitions
 * 
 * MCU Pin Mapping (from mcu_gpio.c):
 * - Pin 0-15:   PA0-PA15
 * - Pin 16-31:  PB0-PB15
 * - Pin 32-47:  PC0-PC15
 */

/* Built-in LED */
#define LED_BUILTIN         45      /* PC13 - Built-in LED on Blue Pill */

/* Digital Pins (Arduino-style numbering) */
#define D0                  0       /* PA0 */
#define D1                  1       /* PA1 */
#define D2                  2       /* PA2 */
#define D3                  3       /* PA3 */
#define D4                  4       /* PA4 */
#define D5                  5       /* PA5 */
#define D6                  6       /* PA6 */
#define D7                  7       /* PA7 */
#define D8                  16      /* PB0 */
#define D9                  17      /* PB1 */
#define D10                 18      /* PB2 */
#define D11                 19      /* PB3 */
#define D12                 20      /* PB4 */
#define D13                 45      /* PC13 (same as LED_BUILTIN) */

/* Analog Pins */
#define A0                  0       /* PA0 (ADC1_IN0) */
#define A1                  1       /* PA1 (ADC1_IN1) */
#define A2                  2       /* PA2 (ADC1_IN2) */
#define A3                  3       /* PA3 (ADC1_IN3) */
#define A4                  4       /* PA4 (ADC1_IN4) */
#define A5                  5       /* PA5 (ADC1_IN5) */

/* UART Pins */
#define UART1_TX            9       /* PA9  (USART1_TX) */
#define UART1_RX            10      /* PA10 (USART1_RX) */
#define UART2_TX            2       /* PA2  (USART2_TX) */
#define UART2_RX            3       /* PA3  (USART2_RX) */

/* SPI Pins */
#define SPI1_SCK            5       /* PA5 (SPI1_SCK) */
#define SPI1_MISO           6       /* PA6 (SPI1_MISO) */
#define SPI1_MOSI           7       /* PA7 (SPI1_MOSI) */
#define SPI1_CS             4       /* PA4 (SPI1_NSS) */

/* I2C Pins */
#define I2C1_SCL            22      /* PB6 (I2C1_SCL) */
#define I2C1_SDA            23      /* PB7 (I2C1_SDA) */

#elif defined(BOARD_ESP32_DEVKIT)
/*
 * ESP32 DevKit Board Pin Definitions
 * 
 * For ESP32, pin numbers map directly to GPIO numbers
 */

/* Built-in LED */
#define LED_BUILTIN         2       /* GPIO2 - Built-in LED */

/* Digital Pins */
#define D0                  0       /* GPIO0 */
#define D1                  1       /* GPIO1 */
#define D2                  2       /* GPIO2 */
#define D4                  4       /* GPIO4 */
#define D5                  5       /* GPIO5 */
#define D12                 12      /* GPIO12 */
#define D13                 13      /* GPIO13 */
#define D14                 14      /* GPIO14 */
#define D15                 15      /* GPIO15 */
#define D16                 16      /* GPIO16 */
#define D17                 17      /* GPIO17 */
#define D18                 18      /* GPIO18 */
#define D19                 19      /* GPIO19 */
#define D21                 21      /* GPIO21 */
#define D22                 22      /* GPIO22 */
#define D23                 23      /* GPIO23 */

/* I2C Pins (default) */
#define I2C_SDA             21      /* GPIO21 */
#define I2C_SCL             22      /* GPIO22 */

/* SPI Pins (default) */
#define SPI_SCK             18      /* GPIO18 */
#define SPI_MISO            19      /* GPIO19 */
#define SPI_MOSI            23      /* GPIO23 */
#define SPI_CS              5       /* GPIO5 */

#else
/*
 * Custom Board - Define your own pins here
 */
#define LED_BUILTIN         13
#define D0                  0
#define D1                  1
/* Add your board's pin definitions */

#endif

#ifdef __cplusplus
}
#endif

#endif /* BOARD_PINS_H */

