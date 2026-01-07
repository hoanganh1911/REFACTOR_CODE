/**
 * @file    hal_gpio.c
 * @brief   Hardware Abstraction Layer for GPIO - Implementation
 * @author  DevbriX
 * @date    2026-01-07
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "hal_gpio.h"
#include "mcu_gpio.h"   /* MCU-specific GPIO driver */

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static bool s_gpio_initialized[HAL_GPIO_PORT_MAX] = {false};

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

HAL_GPIO_Status_t HAL_GPIO_Init(HAL_GPIO_Port_t port)
{
    /* Validate parameter */
    if (port >= HAL_GPIO_PORT_MAX) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    /* Initialize GPIO port clock (MCU-specific) */
    MCU_GPIO_EnableClock(port);
    
    s_gpio_initialized[port] = true;
    
    return HAL_GPIO_OK;
}

HAL_GPIO_Status_t HAL_GPIO_ConfigPin(HAL_GPIO_Port_t port, 
                                     const HAL_GPIO_Config_t* config)
{
    /* Validate parameters */
    if (port >= HAL_GPIO_PORT_MAX || config == NULL) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    if (!s_gpio_initialized[port]) {
        return HAL_GPIO_ERROR;
    }
    
    /* Configure pin using MCU-specific driver */
    MCU_GPIO_ConfigPin(port, config->Pin, config->Mode, 
                       config->Pull, config->Speed);
    
    return HAL_GPIO_OK;
}

HAL_GPIO_Status_t HAL_GPIO_WritePin(HAL_GPIO_Port_t port, 
                                    uint16_t pin, 
                                    HAL_GPIO_PinState_t state)
{
    /* Validate parameters */
    if (port >= HAL_GPIO_PORT_MAX) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    if (!s_gpio_initialized[port]) {
        return HAL_GPIO_ERROR;
    }
    
    /* Write to pin using MCU-specific driver */
    if (state == HAL_GPIO_PIN_SET) {
        MCU_GPIO_SetPin(port, pin);
    } else {
        MCU_GPIO_ResetPin(port, pin);
    }
    
    return HAL_GPIO_OK;
}

HAL_GPIO_PinState_t HAL_GPIO_ReadPin(HAL_GPIO_Port_t port, uint16_t pin)
{
    /* Validate parameters */
    if (port >= HAL_GPIO_PORT_MAX || !s_gpio_initialized[port]) {
        return HAL_GPIO_PIN_RESET;
    }
    
    /* Read pin using MCU-specific driver */
    return (HAL_GPIO_PinState_t)MCU_GPIO_ReadPin(port, pin);
}

HAL_GPIO_Status_t HAL_GPIO_TogglePin(HAL_GPIO_Port_t port, uint16_t pin)
{
    /* Validate parameters */
    if (port >= HAL_GPIO_PORT_MAX) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    if (!s_gpio_initialized[port]) {
        return HAL_GPIO_ERROR;
    }
    
    /* Toggle pin using MCU-specific driver */
    MCU_GPIO_TogglePin(port, pin);
    
    return HAL_GPIO_OK;
}

HAL_GPIO_Status_t HAL_GPIO_DeInit(HAL_GPIO_Port_t port)
{
    /* Validate parameter */
    if (port >= HAL_GPIO_PORT_MAX) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    /* De-initialize GPIO port (MCU-specific) */
    MCU_GPIO_DisableClock(port);
    
    s_gpio_initialized[port] = false;
    
    return HAL_GPIO_OK;
}

