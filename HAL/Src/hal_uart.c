/**
 * @file    hal_uart.c
 * @brief   Hardware Abstraction Layer for UART - Implementation
 * @author  DevbriX
 * @date    2026-01-07
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "../Inc/hal_uart.h"
/* TODO: Update to use platform-specific UART drivers */
/* For now, keep compatibility with old structure */
#include "../../Drivers/STM32/Inc/stm32_uart.h"
#include <string.h>

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static bool s_uart_initialized[HAL_UART_MAX] = {false};

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

hal_uart_status_t hal_uart_init(hal_uart_instance_t instance, 
                                const hal_uart_config_t* config)
{
    /* Validate parameters */
    if (instance >= HAL_UART_MAX || config == NULL) {
        return HAL_UART_INVALID_PARAM;
    }
    
    /* Initialize UART using MCU-specific driver */
    if (MCU_UART_Init(instance, config->baudrate, config->wordlength,
                      config->stopbits, config->parity) != 0) {
        return HAL_UART_ERROR;
    }
    
    s_uart_initialized[instance] = true;
    
    return HAL_UART_OK;
}

hal_uart_status_t hal_uart_transmit(hal_uart_instance_t instance,
                                    const uint8_t* p_data,
                                    uint16_t size,
                                    uint32_t timeout)
{
    /* Validate parameters */
    if (instance >= HAL_UART_MAX || p_data == NULL || size == 0) {
        return HAL_UART_INVALID_PARAM;
    }
    
    if (!s_uart_initialized[instance]) {
        return HAL_UART_ERROR;
    }
    
    /* Transmit data using MCU-specific driver */
    int result = MCU_UART_Transmit(instance, p_data, size, timeout);
    
    if (result < 0) {
        return HAL_UART_ERROR;
    } else if (result == 0) {
        return HAL_UART_TIMEOUT;
    }
    
    return HAL_UART_OK;
}

hal_uart_status_t hal_uart_receive(hal_uart_instance_t instance,
                                   uint8_t* p_data,
                                   uint16_t size,
                                   uint32_t timeout)
{
    /* Validate parameters */
    if (instance >= HAL_UART_MAX || p_data == NULL || size == 0) {
        return HAL_UART_INVALID_PARAM;
    }
    
    if (!s_uart_initialized[instance]) {
        return HAL_UART_ERROR;
    }
    
    /* Receive data using MCU-specific driver */
    int result = MCU_UART_Receive(instance, p_data, size, timeout);
    
    if (result < 0) {
        return HAL_UART_ERROR;
    } else if (result == 0) {
        return HAL_UART_TIMEOUT;
    }
    
    return HAL_UART_OK;
}

hal_uart_status_t hal_uart_transmit_string(hal_uart_instance_t instance,
                                           const char* p_string)
{
    /* Validate parameters */
    if (instance >= HAL_UART_MAX || p_string == NULL) {
        return HAL_UART_INVALID_PARAM;
    }
    
    uint16_t length = strlen(p_string);
    
    return hal_uart_transmit(instance, (const uint8_t*)p_string, 
                            length, HAL_UART_TIMEOUT_DEFAULT);
}

bool hal_uart_is_busy(hal_uart_instance_t instance)
{
    if (instance >= HAL_UART_MAX || !s_uart_initialized[instance]) {
        return false;
    }
    
    return MCU_UART_IsBusy(instance);
}

hal_uart_status_t hal_uart_deinit(hal_uart_instance_t instance)
{
    /* Validate parameter */
    if (instance >= HAL_UART_MAX) {
        return HAL_UART_INVALID_PARAM;
    }
    
    /* De-initialize UART using MCU-specific driver */
    MCU_UART_DeInit(instance);
    
    s_uart_initialized[instance] = false;
    
    return HAL_UART_OK;
}

