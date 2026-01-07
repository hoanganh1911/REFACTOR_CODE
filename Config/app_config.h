/**
 * @file    app_config.h
 * @brief   Application Configuration File
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * File này chứa cấu hình cho application.
 */

#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* APPLICATION INFORMATION                                                    */
/*============================================================================*/

#define APP_NAME            "Embedded Firmware Demo"
#define APP_VERSION_MAJOR   1
#define APP_VERSION_MINOR   0
#define APP_VERSION_PATCH   0
#define APP_VERSION_STRING  "1.0.0"

#define APP_AUTHOR          "DevbriX"
#define APP_DATE            "2026-01-07"

/*============================================================================*/
/* FEATURE ENABLES                                                            */
/*============================================================================*/

#define APP_ENABLE_LED_CONTROL      1
#define APP_ENABLE_BUTTON_HANDLER   1
#define APP_ENABLE_UART_DEBUG       1
#define APP_ENABLE_RTOS             0   /* Set to 1 to enable RTOS */

/*============================================================================*/
/* TIMING CONFIGURATION                                                       */
/*============================================================================*/

#define APP_MAIN_LOOP_PERIOD_MS     10      /* Main loop period */
#define APP_LED_UPDATE_PERIOD_MS    10      /* LED update period */
#define APP_BUTTON_POLL_PERIOD_MS   10      /* Button polling period */

/*============================================================================*/
/* DEBUG CONFIGURATION                                                        */
/*============================================================================*/

#define APP_DEBUG_ENABLE            1
#define APP_DEBUG_LEVEL             2   /* 0=None, 1=Error, 2=Warning, 3=Info, 4=Verbose */

#if APP_DEBUG_ENABLE
    #define APP_DEBUG_PRINT(...)    /* Implement debug print */
#else
    #define APP_DEBUG_PRINT(...)
#endif

/*============================================================================*/
/* RTOS CONFIGURATION (if enabled)                                            */
/*============================================================================*/

#if APP_ENABLE_RTOS

#define APP_TASK_LED_STACK_SIZE     256
#define APP_TASK_LED_PRIORITY       RTOS_PRIORITY_LOW

#define APP_TASK_BUTTON_STACK_SIZE  256
#define APP_TASK_BUTTON_PRIORITY    RTOS_PRIORITY_NORMAL

#define APP_TASK_MAIN_STACK_SIZE    512
#define APP_TASK_MAIN_PRIORITY      RTOS_PRIORITY_NORMAL

#endif /* APP_ENABLE_RTOS */

#ifdef __cplusplus
}
#endif

#endif /* APP_CONFIG_H */

