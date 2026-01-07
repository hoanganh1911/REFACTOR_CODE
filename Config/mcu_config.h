/**
 * @file    mcu_config.h
 * @brief   MCU Configuration File
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * File này chứa cấu hình cho MCU cụ thể.
 * Khi chuyển sang MCU khác, chỉ cần thay đổi file này.
 */

#ifndef MCU_CONFIG_H
#define MCU_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* MCU SELECTION                                                              */
/*============================================================================*/

/* Uncomment the MCU family you are using */
/* #define MCU_STM32F4 */
/* #define MCU_STM32F7 */
/* #define MCU_STM32H7 */
/* #define MCU_STM32L4 */
/* #define MCU_AVR_ATMEGA */
/* #define MCU_ESP32 */
/* #define MCU_NRF52 */
#define MCU_GENERIC         /* Generic/Mock implementation */

/*============================================================================*/
/* CLOCK CONFIGURATION                                                        */
/*============================================================================*/

#define MCU_SYSTEM_CLOCK_HZ     72000000UL  /* 72 MHz */
#define MCU_AHB_CLOCK_HZ        72000000UL
#define MCU_APB1_CLOCK_HZ       36000000UL
#define MCU_APB2_CLOCK_HZ       72000000UL

/*============================================================================*/
/* PERIPHERAL CONFIGURATION                                                   */
/*============================================================================*/

/* GPIO Configuration */
#define MCU_GPIO_PORTS_COUNT    5   /* PORTA to PORTE */

/* UART Configuration */
#define MCU_UART_COUNT          3   /* UART1, UART2, UART3 */

/* Timer Configuration */
#define MCU_TIMER_COUNT         3   /* TIM1, TIM2, TIM3 */

/*============================================================================*/
/* MEMORY CONFIGURATION                                                       */
/*============================================================================*/

#define MCU_FLASH_SIZE          (256 * 1024)    /* 256 KB */
#define MCU_RAM_SIZE            (64 * 1024)     /* 64 KB */
#define MCU_EEPROM_SIZE         (4 * 1024)      /* 4 KB */

/*============================================================================*/
/* INTERRUPT PRIORITIES                                                       */
/*============================================================================*/

#define MCU_IRQ_PRIORITY_SYSTICK    0
#define MCU_IRQ_PRIORITY_UART       1
#define MCU_IRQ_PRIORITY_TIMER      2
#define MCU_IRQ_PRIORITY_GPIO       3

/*============================================================================*/
/* FEATURE ENABLES                                                            */
/*============================================================================*/

#define MCU_ENABLE_DMA          1
#define MCU_ENABLE_RTC          1
#define MCU_ENABLE_WATCHDOG     0
#define MCU_ENABLE_CRC          0

/*============================================================================*/
/* DEBUG CONFIGURATION                                                        */
/*============================================================================*/

#define MCU_DEBUG_ENABLE        1
#define MCU_DEBUG_UART          HAL_UART_1

#ifdef __cplusplus
}
#endif

#endif /* MCU_CONFIG_H */

