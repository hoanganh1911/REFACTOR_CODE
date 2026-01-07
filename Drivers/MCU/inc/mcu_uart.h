/**
 * @file    mcu_uart.h
 * @brief   MCU-specific UART driver (low-level)
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * File này chứa driver cấp thấp điều khiển trực tiếp UART registers của MCU.
 */

#ifndef MCU_UART_H
#define MCU_UART_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>
#include <stdbool.h>
#include "hal_uart.h"

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize UART peripheral (register-level)
 * @return 0 if successful, -1 on error
 */
int MCU_UART_Init(HAL_UART_Instance_t instance, 
                  HAL_UART_BaudRate_t baudrate,
                  HAL_UART_WordLength_t wordlength,
                  HAL_UART_StopBits_t stopbits,
                  HAL_UART_Parity_t parity);

/**
 * @brief Transmit data via UART (register-level)
 * @return Number of bytes transmitted, 0 on timeout, -1 on error
 */
int MCU_UART_Transmit(HAL_UART_Instance_t instance,
                      const uint8_t* pData,
                      uint16_t size,
                      uint32_t timeout);

/**
 * @brief Receive data via UART (register-level)
 * @return Number of bytes received, 0 on timeout, -1 on error
 */
int MCU_UART_Receive(HAL_UART_Instance_t instance,
                     uint8_t* pData,
                     uint16_t size,
                     uint32_t timeout);

/**
 * @brief Check if UART is busy (register-level)
 * @return true if busy
 */
bool MCU_UART_IsBusy(HAL_UART_Instance_t instance);

/**
 * @brief De-initialize UART peripheral (register-level)
 */
void MCU_UART_DeInit(HAL_UART_Instance_t instance);

#ifdef __cplusplus
}
#endif

#endif /* MCU_UART_H */

