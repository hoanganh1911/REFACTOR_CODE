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
} hal_timer_instance_t;

/**
 * @brief Timer mode
 */
typedef enum {
    HAL_TIMER_MODE_POLLING = 0,
    HAL_TIMER_MODE_INTERRUPT
} hal_timer_mode_t;

/**
 * @brief Timer status codes
 */
typedef enum {
    HAL_TIMER_OK = 0,
    HAL_TIMER_ERROR,
    HAL_TIMER_INVALID_PARAM
} hal_timer_status_t;

/**
 * @brief Timer callback function type
 */
typedef void (*hal_timer_callback_t)(void);

/**
 * @brief Timer configuration structure
 */
typedef struct {
    uint32_t                period;         /**< Timer period in microseconds */
    hal_timer_mode_t        mode;           /**< Operating mode */
    hal_timer_callback_t    callback;       /**< Callback for interrupt mode */
} hal_timer_config_t;

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize timer
 * @param instance Timer instance
 * @param config Pointer to configuration structure
 * @return HAL_TIMER_OK if successful
 */
hal_timer_status_t hal_timer_init(hal_timer_instance_t instance,
                                  const hal_timer_config_t* config);

/**
 * @brief Start timer
 * @param instance Timer instance
 * @return HAL_TIMER_OK if successful
 */
hal_timer_status_t hal_timer_start(hal_timer_instance_t instance);

/**
 * @brief Stop timer
 * @param instance Timer instance
 * @return HAL_TIMER_OK if successful
 */
hal_timer_status_t hal_timer_stop(hal_timer_instance_t instance);

/**
 * @brief Get timer counter value
 * @param instance Timer instance
 * @return Current counter value
 */
uint32_t hal_timer_get_count(hal_timer_instance_t instance);

/**
 * @brief Reset timer counter
 * @param instance Timer instance
 * @return HAL_TIMER_OK if successful
 */
hal_timer_status_t hal_timer_reset(hal_timer_instance_t instance);

/**
 * @brief De-initialize timer
 * @param instance Timer instance
 * @return HAL_TIMER_OK if successful
 */
hal_timer_status_t hal_timer_deinit(hal_timer_instance_t instance);

/**
 * @brief Delay in milliseconds
 * @param ms Delay time in milliseconds
 */
void hal_timer_delay_ms(uint32_t ms);

/**
 * @brief Delay in microseconds
 * @param us Delay time in microseconds
 */
void hal_timer_delay_us(uint32_t us);

#ifdef __cplusplus
}
#endif

#endif /* HAL_TIMER_H */

