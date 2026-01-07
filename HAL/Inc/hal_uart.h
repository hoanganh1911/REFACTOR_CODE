/**
 * @file    hal_uart.h
 * @brief   Hardware Abstraction Layer for UART
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * UART HAL cung cấp interface trừu tượng để giao tiếp UART/USART
 * mà không phụ thuộc vào chi tiết phần cứng cụ thể của MCU.
 */

#ifndef HAL_UART_H
#define HAL_UART_H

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
#define HAL_UART_TIMEOUT_DEFAULT    1000U   /* milliseconds */

/*============================================================================*/
/* TYPES                                                                      */
/*============================================================================*/

/**
 * @brief UART instance enumeration
 */
typedef enum {
    HAL_UART_1 = 0,
    HAL_UART_2,
    HAL_UART_3,
    HAL_UART_MAX
} hal_uart_instance_t;

/**
 * @brief UART baud rate
 */
typedef enum {
    HAL_UART_BAUD_9600 = 9600,
    HAL_UART_BAUD_19200 = 19200,
    HAL_UART_BAUD_38400 = 38400,
    HAL_UART_BAUD_57600 = 57600,
    HAL_UART_BAUD_115200 = 115200,
    HAL_UART_BAUD_230400 = 230400,
    HAL_UART_BAUD_460800 = 460800,
    HAL_UART_BAUD_921600 = 921600
} hal_uart_baudrate_t;

/**
 * @brief UART word length
 */
typedef enum {
    HAL_UART_WORDLENGTH_8B = 0,
    HAL_UART_WORDLENGTH_9B
} hal_uart_wordlength_t;

/**
 * @brief UART stop bits
 */
typedef enum {
    HAL_UART_STOPBITS_1 = 0,
    HAL_UART_STOPBITS_2
} hal_uart_stopbits_t;

/**
 * @brief UART parity
 */
typedef enum {
    HAL_UART_PARITY_NONE = 0,
    HAL_UART_PARITY_EVEN,
    HAL_UART_PARITY_ODD
} hal_uart_parity_t;

/**
 * @brief UART status codes
 */
typedef enum {
    HAL_UART_OK = 0,
    HAL_UART_ERROR,
    HAL_UART_BUSY,
    HAL_UART_TIMEOUT,
    HAL_UART_INVALID_PARAM
} hal_uart_status_t;

/**
 * @brief UART configuration structure
 */
typedef struct {
    hal_uart_baudrate_t     baudrate;
    hal_uart_wordlength_t   wordlength;
    hal_uart_stopbits_t     stopbits;
    hal_uart_parity_t       parity;
} hal_uart_config_t;

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize UART
 * @param instance UART instance
 * @param config Pointer to configuration structure
 * @return HAL_UART_OK if successful
 */
hal_uart_status_t hal_uart_init(hal_uart_instance_t instance, 
                                const hal_uart_config_t* config);

/**
 * @brief Transmit data via UART
 * @param instance UART instance
 * @param p_data Pointer to data buffer
 * @param size Number of bytes to transmit
 * @param timeout Timeout in milliseconds
 * @return HAL_UART_OK if successful
 */
hal_uart_status_t hal_uart_transmit(hal_uart_instance_t instance,
                                    const uint8_t* p_data,
                                    uint16_t size,
                                    uint32_t timeout);

/**
 * @brief Receive data via UART
 * @param instance UART instance
 * @param p_data Pointer to receive buffer
 * @param size Number of bytes to receive
 * @param timeout Timeout in milliseconds
 * @return HAL_UART_OK if successful
 */
hal_uart_status_t hal_uart_receive(hal_uart_instance_t instance,
                                   uint8_t* p_data,
                                   uint16_t size,
                                   uint32_t timeout);

/**
 * @brief Transmit string via UART
 * @param instance UART instance
 * @param p_string Pointer to null-terminated string
 * @return HAL_UART_OK if successful
 */
hal_uart_status_t hal_uart_transmit_string(hal_uart_instance_t instance,
                                           const char* p_string);

/**
 * @brief Check if UART is busy
 * @param instance UART instance
 * @return true if busy, false otherwise
 */
bool hal_uart_is_busy(hal_uart_instance_t instance);

/**
 * @brief De-initialize UART
 * @param instance UART instance
 * @return HAL_UART_OK if successful
 */
hal_uart_status_t hal_uart_deinit(hal_uart_instance_t instance);

#ifdef __cplusplus
}
#endif

#endif /* HAL_UART_H */

