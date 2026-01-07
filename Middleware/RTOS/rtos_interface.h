/**
 * @file    rtos_interface.h
 * @brief   RTOS Interface Layer
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * RTOS interface cung cấp abstraction layer cho RTOS functions.
 * Điều này cho phép thay đổi RTOS (FreeRTOS, ThreadX, etc.) mà không
 * ảnh hưởng đến application code.
 * 
 * Đây là một ví dụ về middleware layer trong kiến trúc 4-layer.
 */

#ifndef RTOS_INTERFACE_H
#define RTOS_INTERFACE_H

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
#define RTOS_WAIT_FOREVER       0xFFFFFFFF
#define RTOS_NO_WAIT            0

/*============================================================================*/
/* TYPES                                                                      */
/*============================================================================*/

/**
 * @brief Task handle type (opaque pointer)
 */
typedef void* RTOS_TaskHandle_t;

/**
 * @brief Semaphore handle type (opaque pointer)
 */
typedef void* RTOS_SemaphoreHandle_t;

/**
 * @brief Mutex handle type (opaque pointer)
 */
typedef void* RTOS_MutexHandle_t;

/**
 * @brief Queue handle type (opaque pointer)
 */
typedef void* RTOS_QueueHandle_t;

/**
 * @brief Task priority levels
 */
typedef enum {
    RTOS_PRIORITY_IDLE = 0,
    RTOS_PRIORITY_LOW,
    RTOS_PRIORITY_NORMAL,
    RTOS_PRIORITY_HIGH,
    RTOS_PRIORITY_REALTIME
} RTOS_Priority_t;

/**
 * @brief RTOS status codes
 */
typedef enum {
    RTOS_OK = 0,
    RTOS_ERROR,
    RTOS_TIMEOUT,
    RTOS_INVALID_PARAM,
    RTOS_NO_MEMORY
} RTOS_Status_t;

/**
 * @brief Task function type
 */
typedef void (*RTOS_TaskFunction_t)(void* params);

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES - KERNEL                                        */
/*============================================================================*/

/**
 * @brief Initialize RTOS kernel
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_Init(void);

/**
 * @brief Start RTOS scheduler
 * @note This function does not return if successful
 */
void RTOS_Start(void);

/**
 * @brief Get system tick count
 * @return Current tick count
 */
uint32_t RTOS_GetTickCount(void);

/**
 * @brief Delay task for specified milliseconds
 * @param ms Delay time in milliseconds
 */
void RTOS_DelayMs(uint32_t ms);

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES - TASKS                                         */
/*============================================================================*/

/**
 * @brief Create a new task
 * @param function Task function
 * @param name Task name
 * @param stack_size Stack size in bytes
 * @param params Task parameters
 * @param priority Task priority
 * @param handle Pointer to store task handle
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_TaskCreate(RTOS_TaskFunction_t function,
                              const char* name,
                              uint32_t stack_size,
                              void* params,
                              RTOS_Priority_t priority,
                              RTOS_TaskHandle_t* handle);

/**
 * @brief Delete a task
 * @param handle Task handle (NULL for current task)
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_TaskDelete(RTOS_TaskHandle_t handle);

/**
 * @brief Suspend a task
 * @param handle Task handle
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_TaskSuspend(RTOS_TaskHandle_t handle);

/**
 * @brief Resume a suspended task
 * @param handle Task handle
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_TaskResume(RTOS_TaskHandle_t handle);

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES - SEMAPHORES                                    */
/*============================================================================*/

/**
 * @brief Create a binary semaphore
 * @param handle Pointer to store semaphore handle
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_SemaphoreCreate(RTOS_SemaphoreHandle_t* handle);

/**
 * @brief Delete a semaphore
 * @param handle Semaphore handle
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_SemaphoreDelete(RTOS_SemaphoreHandle_t handle);

/**
 * @brief Give (release) a semaphore
 * @param handle Semaphore handle
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_SemaphoreGive(RTOS_SemaphoreHandle_t handle);

/**
 * @brief Take (acquire) a semaphore
 * @param handle Semaphore handle
 * @param timeout Timeout in milliseconds (RTOS_WAIT_FOREVER for infinite)
 * @return RTOS_OK if successful, RTOS_TIMEOUT if timeout
 */
RTOS_Status_t RTOS_SemaphoreTake(RTOS_SemaphoreHandle_t handle, uint32_t timeout);

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES - MUTEXES                                       */
/*============================================================================*/

/**
 * @brief Create a mutex
 * @param handle Pointer to store mutex handle
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_MutexCreate(RTOS_MutexHandle_t* handle);

/**
 * @brief Delete a mutex
 * @param handle Mutex handle
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_MutexDelete(RTOS_MutexHandle_t handle);

/**
 * @brief Lock a mutex
 * @param handle Mutex handle
 * @param timeout Timeout in milliseconds
 * @return RTOS_OK if successful, RTOS_TIMEOUT if timeout
 */
RTOS_Status_t RTOS_MutexLock(RTOS_MutexHandle_t handle, uint32_t timeout);

/**
 * @brief Unlock a mutex
 * @param handle Mutex handle
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_MutexUnlock(RTOS_MutexHandle_t handle);

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES - QUEUES                                        */
/*============================================================================*/

/**
 * @brief Create a queue
 * @param length Queue length (number of items)
 * @param item_size Size of each item in bytes
 * @param handle Pointer to store queue handle
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_QueueCreate(uint32_t length, 
                               uint32_t item_size,
                               RTOS_QueueHandle_t* handle);

/**
 * @brief Delete a queue
 * @param handle Queue handle
 * @return RTOS_OK if successful
 */
RTOS_Status_t RTOS_QueueDelete(RTOS_QueueHandle_t handle);

/**
 * @brief Send item to queue
 * @param handle Queue handle
 * @param item Pointer to item to send
 * @param timeout Timeout in milliseconds
 * @return RTOS_OK if successful, RTOS_TIMEOUT if timeout
 */
RTOS_Status_t RTOS_QueueSend(RTOS_QueueHandle_t handle, 
                             const void* item,
                             uint32_t timeout);

/**
 * @brief Receive item from queue
 * @param handle Queue handle
 * @param item Pointer to store received item
 * @param timeout Timeout in milliseconds
 * @return RTOS_OK if successful, RTOS_TIMEOUT if timeout
 */
RTOS_Status_t RTOS_QueueReceive(RTOS_QueueHandle_t handle, 
                                void* item,
                                uint32_t timeout);

#ifdef __cplusplus
}
#endif

#endif /* RTOS_INTERFACE_H */

