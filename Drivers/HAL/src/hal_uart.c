/**
 * @file    hal_uart.c
 * @brief   Hardware Abstraction Layer for UART - Implementation
 * @author  DevbriX
 * @date    2026-01-07
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "hal_uart.h"
#include "mcu_uart.h"   /* MCU-specific UART driver */
#include <string.h>

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static bool s_uart_initialized[HAL_UART_MAX] = {false};

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

HAL_UART_Status_t HAL_UART_Init(HAL_UART_Instance_t instance, 
                                const HAL_UART_Config_t* config)
{
    /* Validate parameters */
    if (instance >= HAL_UART_MAX || config == NULL) {
        return HAL_UART_INVALID_PARAM;
    }
    
    /* Initialize UART using MCU-specific driver */
    if (MCU_UART_Init(instance, config->BaudRate, config->WordLength,
                      config->StopBits, config->Parity) != 0) {
        return HAL_UART_ERROR;
    }
    
    s_uart_initialized[instance] = true;
    
    return HAL_UART_OK;
}

HAL_UART_Status_t HAL_UART_Transmit(HAL_UART_Instance_t instance,
                                    const uint8_t* pData,
                                    uint16_t size,
                                    uint32_t timeout)
{
    /* Validate parameters */
    if (instance >= HAL_UART_MAX || pData == NULL || size == 0) {
        return HAL_UART_INVALID_PARAM;
    }
    
    if (!s_uart_initialized[instance]) {
        return HAL_UART_ERROR;
    }
    
    /* Transmit data using MCU-specific driver */
    int result = MCU_UART_Transmit(instance, pData, size, timeout);
    
    if (result < 0) {
        return HAL_UART_ERROR;
    } else if (result == 0) {
        return HAL_UART_TIMEOUT;
    }
    
    return HAL_UART_OK;
}

HAL_UART_Status_t HAL_UART_Receive(HAL_UART_Instance_t instance,
                                   uint8_t* pData,
                                   uint16_t size,
                                   uint32_t timeout)
{
    /* Validate parameters */
    if (instance >= HAL_UART_MAX || pData == NULL || size == 0) {
        return HAL_UART_INVALID_PARAM;
    }
    
    if (!s_uart_initialized[instance]) {
        return HAL_UART_ERROR;
    }
    
    /* Receive data using MCU-specific driver */
    int result = MCU_UART_Receive(instance, pData, size, timeout);
    
    if (result < 0) {
        return HAL_UART_ERROR;
    } else if (result == 0) {
        return HAL_UART_TIMEOUT;
    }
    
    return HAL_UART_OK;
}

HAL_UART_Status_t HAL_UART_TransmitString(HAL_UART_Instance_t instance,
                                          const char* pString)
{
    /* Validate parameters */
    if (instance >= HAL_UART_MAX || pString == NULL) {
        return HAL_UART_INVALID_PARAM;
    }
    
    uint16_t length = strlen(pString);
    
    return HAL_UART_Transmit(instance, (const uint8_t*)pString, 
                            length, HAL_UART_TIMEOUT_DEFAULT);
}

bool HAL_UART_IsBusy(HAL_UART_Instance_t instance)
{
    if (instance >= HAL_UART_MAX || !s_uart_initialized[instance]) {
        return false;
    }
    
    return MCU_UART_IsBusy(instance);
}

HAL_UART_Status_t HAL_UART_DeInit(HAL_UART_Instance_t instance)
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

