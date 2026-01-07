/**
 * @file    hal_timer.c
 * @brief   Hardware Abstraction Layer for Timer - Implementation
 * @author  DevbriX
 * @date    2026-01-07
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "../Inc/hal_timer.h"
/* TODO: Update to use platform-specific timer drivers */
/* For now, keep compatibility with old structure */
#include "../../Drivers/STM32/Inc/stm32_timer.h"

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static bool s_timer_initialized[HAL_TIMER_MAX] = {false};
static hal_timer_callback_t s_timer_callbacks[HAL_TIMER_MAX] = {NULL};

/*============================================================================*/
/* PRIVATE FUNCTION PROTOTYPES                                                */
/*============================================================================*/
static void hal_timer_irq_handler(hal_timer_instance_t instance);

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

hal_timer_status_t hal_timer_init(hal_timer_instance_t instance,
                                  const hal_timer_config_t* config)
{
    /* Validate parameters */
    if (instance >= HAL_TIMER_MAX || config == NULL) {
        return HAL_TIMER_INVALID_PARAM;
    }
    
    /* Save callback */
    s_timer_callbacks[instance] = config->callback;
    
    /* Initialize timer using MCU-specific driver */
    if (MCU_TIMER_Init(instance, config->period, config->mode) != 0) {
        return HAL_TIMER_ERROR;
    }
    
    /* Register interrupt handler if in interrupt mode */
    if (config->mode == HAL_TIMER_MODE_INTERRUPT && config->callback != NULL) {
        MCU_TIMER_RegisterCallback(instance, hal_timer_irq_handler);
    }
    
    s_timer_initialized[instance] = true;
    
    return HAL_TIMER_OK;
}

hal_timer_status_t hal_timer_start(hal_timer_instance_t instance)
{
    /* Validate parameters */
    if (instance >= HAL_TIMER_MAX) {
        return HAL_TIMER_INVALID_PARAM;
    }
    
    if (!s_timer_initialized[instance]) {
        return HAL_TIMER_ERROR;
    }
    
    /* Start timer using MCU-specific driver */
    MCU_TIMER_Start(instance);
    
    return HAL_TIMER_OK;
}

hal_timer_status_t hal_timer_stop(hal_timer_instance_t instance)
{
    /* Validate parameters */
    if (instance >= HAL_TIMER_MAX) {
        return HAL_TIMER_INVALID_PARAM;
    }
    
    if (!s_timer_initialized[instance]) {
        return HAL_TIMER_ERROR;
    }
    
    /* Stop timer using MCU-specific driver */
    MCU_TIMER_Stop(instance);
    
    return HAL_TIMER_OK;
}

uint32_t hal_timer_get_count(hal_timer_instance_t instance)
{
    if (instance >= HAL_TIMER_MAX || !s_timer_initialized[instance]) {
        return 0;
    }
    
    return MCU_TIMER_GetCount(instance);
}

hal_timer_status_t hal_timer_reset(hal_timer_instance_t instance)
{
    /* Validate parameters */
    if (instance >= HAL_TIMER_MAX) {
        return HAL_TIMER_INVALID_PARAM;
    }
    
    if (!s_timer_initialized[instance]) {
        return HAL_TIMER_ERROR;
    }
    
    /* Reset timer using MCU-specific driver */
    MCU_TIMER_Reset(instance);
    
    return HAL_TIMER_OK;
}

hal_timer_status_t hal_timer_deinit(hal_timer_instance_t instance)
{
    /* Validate parameter */
    if (instance >= HAL_TIMER_MAX) {
        return HAL_TIMER_INVALID_PARAM;
    }
    
    /* De-initialize timer using MCU-specific driver */
    MCU_TIMER_DeInit(instance);
    
    s_timer_initialized[instance] = false;
    s_timer_callbacks[instance] = NULL;
    
    return HAL_TIMER_OK;
}

void hal_timer_delay_ms(uint32_t ms)
{
    MCU_TIMER_DelayMs(ms);
}

void hal_timer_delay_us(uint32_t us)
{
    MCU_TIMER_DelayUs(us);
}

/*============================================================================*/
/* PRIVATE FUNCTIONS                                                          */
/*============================================================================*/

static void hal_timer_irq_handler(hal_timer_instance_t instance)
{
    if (instance < HAL_TIMER_MAX && s_timer_callbacks[instance] != NULL) {
        s_timer_callbacks[instance]();
    }
}

