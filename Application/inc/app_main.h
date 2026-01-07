/**
 * @file    app_main.h
 * @brief   Application Main Module
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * Application layer chứa business logic và application-specific code.
 * Layer này sử dụng các API từ BSP, Middleware, và HAL layers.
 */

#ifndef APP_MAIN_H
#define APP_MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/

/**
 * @brief Initialize application
 */
void App_Init(void);

/**
 * @brief Main application loop
 */
void App_Run(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_MAIN_H */

