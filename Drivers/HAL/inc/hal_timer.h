/**
 * @file    hal_timer.h
 * @brief   Hardware Abstraction Layer for Timer/Counter
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * Timer HAL cung cấp interface trừu tượng để điều khiển timer/counter.
 */

#ifndef HAL_TIMER_H
#define HAL_TIMER_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>
#include <stdbool.h>

/*============================================================================*/
/* TYPES                                                                      */
/*============================================================================*/

/**
 * @brief Timer instance enumeration
 */
typedef enum {
    HAL_TIMER_1 = 0,
    HAL_TIMER_2,
    HAL_TIMER_3,
    HAL_TIMER_MAX
} HAL_TIMER_Instance_t;

/**
 * @brief Timer mode
 */
typedef enum {
    HAL_TIMER_MODE_POLLING = 0,
    HAL_TIMER_MODE_INTERRUPT
} HAL_TIMER_Mode_t;

/**
 * @brief Timer status codes
 */
typedef enum {
    HAL_TIMER_OK = 0,
    HAL_TIMER_ERROR,
    HAL_TIMER_INVALID_PARAM
} HAL_TIMER_Status_t;

/**
 * @brief Timer callback function type
 */
typedef void (*HAL_TIMER_Callback_t)(void);

/**
 * @brief Timer configuration structure
 */
typedef struct {
    uint32_t                Period;         /**< Timer period in microseconds */
    HAL_TIMER_Mode_t        Mode;           /**< Operating mode */
    HAL_TIMER_Callback_t    Callback;       /**< Callback for interrupt mode */
} HAL_TIMER_Config_t;

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize timer
 * @param instance Timer instance
 * @param config Pointer to configuration structure
 * @return HAL_TIMER_OK if successful
 */
HAL_TIMER_Status_t HAL_TIMER_Init(HAL_TIMER_Instance_t instance,
                                  const HAL_TIMER_Config_t* config);

/**
 * @brief Start timer
 * @param instance Timer instance
 * @return HAL_TIMER_OK if successful
 */
HAL_TIMER_Status_t HAL_TIMER_Start(HAL_TIMER_Instance_t instance);

/**
 * @brief Stop timer
 * @param instance Timer instance
 * @return HAL_TIMER_OK if successful
 */
HAL_TIMER_Status_t HAL_TIMER_Stop(HAL_TIMER_Instance_t instance);

/**
 * @brief Get timer counter value
 * @param instance Timer instance
 * @return Current counter value
 */
uint32_t HAL_TIMER_GetCount(HAL_TIMER_Instance_t instance);

/**
 * @brief Reset timer counter
 * @param instance Timer instance
 * @return HAL_TIMER_OK if successful
 */
HAL_TIMER_Status_t HAL_TIMER_Reset(HAL_TIMER_Instance_t instance);

/**
 * @brief De-initialize timer
 * @param instance Timer instance
 * @return HAL_TIMER_OK if successful
 */
HAL_TIMER_Status_t HAL_TIMER_DeInit(HAL_TIMER_Instance_t instance);

/**
 * @brief Delay in milliseconds
 * @param ms Delay time in milliseconds
 */
void HAL_TIMER_DelayMs(uint32_t ms);

/**
 * @brief Delay in microseconds
 * @param us Delay time in microseconds
 */
void HAL_TIMER_DelayUs(uint32_t us);

#ifdef __cplusplus
}
#endif

#endif /* HAL_TIMER_H */

