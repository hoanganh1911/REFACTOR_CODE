/**
 * @file    mcu_uart.h
 * @brief   MCU-specific UART driver (low-level)
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * File này chứa driver cấp thấp điều khiển trực tiếp UART registers của MCU.
 */

#ifndef STM32_UART_H
#define STM32_UART_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>
#include <stdbool.h>
#include "../../HAL/Inc/hal_uart.h"

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize UART peripheral (register-level)
 * @return 0 if successful, -1 on error
 */
int MCU_UART_Init(hal_uart_instance_t instance, 
                  hal_uart_baudrate_t baudrate,
                  hal_uart_wordlength_t wordlength,
                  hal_uart_stopbits_t stopbits,
                  hal_uart_parity_t parity);

/**
 * @brief Transmit data via UART (register-level)
 * @return Number of bytes transmitted, 0 on timeout, -1 on error
 */
int MCU_UART_Transmit(hal_uart_instance_t instance,
                      const uint8_t* p_data,
                      uint16_t size,
                      uint32_t timeout);

/**
 * @brief Receive data via UART (register-level)
 * @return Number of bytes received, 0 on timeout, -1 on error
 */
int MCU_UART_Receive(hal_uart_instance_t instance,
                     uint8_t* p_data,
                     uint16_t size,
                     uint32_t timeout);

/**
 * @brief Check if UART is busy (register-level)
 * @return true if busy
 */
bool MCU_UART_IsBusy(hal_uart_instance_t instance);

/**
 * @brief De-initialize UART peripheral (register-level)
 */
void MCU_UART_DeInit(hal_uart_instance_t instance);

#ifdef __cplusplus
}
#endif

#endif /* STM32_UART_H */

