/**
 * @file    mcu_timer.h
 * @brief   MCU-specific Timer driver (low-level)
 * @author  DevbriX
 * @date    2026-01-07
 */

#ifndef STM32_TIMER_H
#define STM32_TIMER_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>
#include "../../HAL/Inc/hal_timer.h"

/*============================================================================*/
/* TYPES                                                                      */
/*============================================================================*/
typedef void (*MCU_TIMER_IRQCallback_t)(hal_timer_instance_t instance);

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize Timer peripheral (register-level)
 * @return 0 if successful, -1 on error
 */
int MCU_TIMER_Init(hal_timer_instance_t instance, 
                   uint32_t period,
                   hal_timer_mode_t mode);

/**
 * @brief Start timer (register-level)
 */
void MCU_TIMER_Start(hal_timer_instance_t instance);

/**
 * @brief Stop timer (register-level)
 */
void MCU_TIMER_Stop(hal_timer_instance_t instance);

/**
 * @brief Get timer counter value (register-level)
 */
uint32_t MCU_TIMER_GetCount(hal_timer_instance_t instance);

/**
 * @brief Reset timer counter (register-level)
 */
void MCU_TIMER_Reset(hal_timer_instance_t instance);

/**
 * @brief Register callback for timer interrupt
 */
void MCU_TIMER_RegisterCallback(hal_timer_instance_t instance,
                                MCU_TIMER_IRQCallback_t callback);

/**
 * @brief De-initialize timer (register-level)
 */
void MCU_TIMER_DeInit(hal_timer_instance_t instance);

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

#endif /* STM32_TIMER_H */

