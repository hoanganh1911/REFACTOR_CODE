/**
 * @file    app_button_handler.c
 * @brief   Application - Button Handler Module Implementation
 * @author  DevbriX
 * @date    2026-01-07
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "app_button_handler.h"
#include "app_led_control.h"
#include "bsp_button.h"
#include "bsp_led.h"
#include "../../HAL/Inc/hal_uart.h"

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static uint8_t s_button_press_count = 0;
static App_LED_Pattern_t s_current_pattern = APP_LED_PATTERN_OFF;

/*============================================================================*/
/* PRIVATE FUNCTION PROTOTYPES                                                */
/*============================================================================*/
static void App_Button1_Callback(BSP_BUTTON_t button);
static void App_Button2_Callback(BSP_BUTTON_t button);
static void App_Button_SendDebugMessage(const char* message);

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

void App_Button_Init(void)
{
    /* Register button callbacks */
    BSP_BUTTON_RegisterCallback(BSP_BUTTON_1, App_Button1_Callback);
    BSP_BUTTON_RegisterCallback(BSP_BUTTON_2, App_Button2_Callback);
    
    s_button_press_count = 0;
    s_current_pattern = APP_LED_PATTERN_HEARTBEAT;
    App_LED_SetPattern(s_current_pattern);
}

void App_Button_Process(void)
{
    /* Process button events (debouncing, callbacks) */
    BSP_BUTTON_Process();
}

/*============================================================================*/
/* PRIVATE FUNCTIONS                                                          */
/*============================================================================*/

static void App_Button1_Callback(BSP_BUTTON_t button)
{
    (void)button;
    
    /* Cycle through LED patterns */
    s_current_pattern++;
    if (s_current_pattern > APP_LED_PATTERN_HEARTBEAT) {
        s_current_pattern = APP_LED_PATTERN_OFF;
    }
    
    App_LED_SetPattern(s_current_pattern);
    
    /* Send debug message */
    const char* pattern_names[] = {
        "OFF",
        "ON",
        "BLINK_SLOW",
        "BLINK_FAST",
        "HEARTBEAT"
    };
    
    char message[64];
    snprintf(message, sizeof(message), "Button 1 pressed! Pattern: %s\r\n", 
             pattern_names[s_current_pattern]);
    App_Button_SendDebugMessage(message);
}

static void App_Button2_Callback(BSP_BUTTON_t button)
{
    (void)button;
    
    /* Count button presses */
    s_button_press_count++;
    
    /* Toggle all LEDs */
    if (s_button_press_count % 2 == 1) {
        BSP_LED_AllOn();
    } else {
        BSP_LED_AllOff();
    }
    
    /* Send debug message */
    char message[64];
    snprintf(message, sizeof(message), 
             "Button 2 pressed! Count: %d\r\n", s_button_press_count);
    App_Button_SendDebugMessage(message);
}

static void App_Button_SendDebugMessage(const char* message)
{
    hal_uart_transmit_string(HAL_UART_1, message);
}

