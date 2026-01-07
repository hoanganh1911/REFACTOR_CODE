/**
 * @file    mcu_timer.h
 * @brief   MCU-specific Timer driver (low-level)
 * @author  DevbriX
 * @date    2026-01-07
 */

#ifndef MCU_TIMER_H
#define MCU_TIMER_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>
#include "hal_timer.h"

/*============================================================================*/
/* TYPES                                                                      */
/*============================================================================*/
typedef void (*MCU_TIMER_IRQCallback_t)(HAL_TIMER_Instance_t instance);

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize Timer peripheral (register-level)
 * @return 0 if successful, -1 on error
 */
int MCU_TIMER_Init(HAL_TIMER_Instance_t instance, 
                   uint32_t period,
                   HAL_TIMER_Mode_t mode);

/**
 * @brief Start timer (register-level)
 */
void MCU_TIMER_Start(HAL_TIMER_Instance_t instance);

/**
 * @brief Stop timer (register-level)
 */
void MCU_TIMER_Stop(HAL_TIMER_Instance_t instance);

/**
 * @brief Get timer counter value (register-level)
 */
uint32_t MCU_TIMER_GetCount(HAL_TIMER_Instance_t instance);

/**
 * @brief Reset timer counter (register-level)
 */
void MCU_TIMER_Reset(HAL_TIMER_Instance_t instance);

/**
 * @brief Register callback for timer interrupt
 */
void MCU_TIMER_RegisterCallback(HAL_TIMER_Instance_t instance,
                                MCU_TIMER_IRQCallback_t callback);

/**
 * @brief De-initialize timer (register-level)
 */
void MCU_TIMER_DeInit(HAL_TIMER_Instance_t instance);

/**
 * @brief Blocking delay in milliseconds
 */
void MCU_TIMER_DelayMs(uint32_t ms);

/**
 * @brief Blocking delay in microseconds
 */
void MCU_TIMER_DelayUs(uint32_t us);

#ifdef __cplusplus
}
#endif

#endif /* MCU_TIMER_H */

