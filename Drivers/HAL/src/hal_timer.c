/**
 * @file    hal_timer.c
 * @brief   Hardware Abstraction Layer for Timer - Implementation
 * @author  DevbriX
 * @date    2026-01-07
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "hal_timer.h"
#include "mcu_timer.h"   /* MCU-specific Timer driver */

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static bool s_timer_initialized[HAL_TIMER_MAX] = {false};
static HAL_TIMER_Callback_t s_timer_callbacks[HAL_TIMER_MAX] = {NULL};

/*============================================================================*/
/* PRIVATE FUNCTION PROTOTYPES                                                */
/*============================================================================*/
static void HAL_TIMER_IRQHandler(HAL_TIMER_Instance_t instance);

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

HAL_TIMER_Status_t HAL_TIMER_Init(HAL_TIMER_Instance_t instance,
                                  const HAL_TIMER_Config_t* config)
{
    /* Validate parameters */
    if (instance >= HAL_TIMER_MAX || config == NULL) {
        return HAL_TIMER_INVALID_PARAM;
    }
    
    /* Save callback */
    s_timer_callbacks[instance] = config->Callback;
    
    /* Initialize timer using MCU-specific driver */
    if (MCU_TIMER_Init(instance, config->Period, config->Mode) != 0) {
        return HAL_TIMER_ERROR;
    }
    
    /* Register interrupt handler if in interrupt mode */
    if (config->Mode == HAL_TIMER_MODE_INTERRUPT && config->Callback != NULL) {
        MCU_TIMER_RegisterCallback(instance, HAL_TIMER_IRQHandler);
    }
    
    s_timer_initialized[instance] = true;
    
    return HAL_TIMER_OK;
}

HAL_TIMER_Status_t HAL_TIMER_Start(HAL_TIMER_Instance_t instance)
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

HAL_TIMER_Status_t HAL_TIMER_Stop(HAL_TIMER_Instance_t instance)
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

uint32_t HAL_TIMER_GetCount(HAL_TIMER_Instance_t instance)
{
    if (instance >= HAL_TIMER_MAX || !s_timer_initialized[instance]) {
        return 0;
    }
    
    return MCU_TIMER_GetCount(instance);
}

HAL_TIMER_Status_t HAL_TIMER_Reset(HAL_TIMER_Instance_t instance)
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

HAL_TIMER_Status_t HAL_TIMER_DeInit(HAL_TIMER_Instance_t instance)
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

void HAL_TIMER_DelayMs(uint32_t ms)
{
    MCU_TIMER_DelayMs(ms);
}

void HAL_TIMER_DelayUs(uint32_t us)
{
    MCU_TIMER_DelayUs(us);
}

/*============================================================================*/
/* PRIVATE FUNCTIONS                                                          */
/*============================================================================*/

static void HAL_TIMER_IRQHandler(HAL_TIMER_Instance_t instance)
{
    if (instance < HAL_TIMER_MAX && s_timer_callbacks[instance] != NULL) {
        s_timer_callbacks[instance]();
    }
}

