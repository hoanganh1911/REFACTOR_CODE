/**
 * @file    app_main.c
 * @brief   Application Main Module - Implementation
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * Entry point và main loop của application.
 * Minh họa cách sử dụng các layer bên dưới (HAL, BSP, Middleware).
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "app_main.h"
#include "app_led_control.h"
#include "app_button_handler.h"

/* BSP Layer */
#include "bsp_led.h"
#include "bsp_button.h"

/* HAL Layer */
#include "../../HAL/Inc/hal_gpio.h"
#include "../../HAL/Inc/hal_uart.h"
#include "../../HAL/Inc/hal_timer.h"

/* Middleware Layer */
#include "rtos_interface.h"

#include <stdio.h>

/*============================================================================*/
/* PRIVATE FUNCTION PROTOTYPES                                                */
/*============================================================================*/
static void App_SystemInit(void);
static void App_PrintBanner(void);

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

void App_Init(void)
{
    /* Initialize system */
    App_SystemInit();
    
    /* Print banner */
    App_PrintBanner();
    
    /* Initialize application modules */
    App_LED_Init();
    App_Button_Init();
    
    /* Run LED startup sequence */
    App_LED_StartupSequence();
}

void App_Run(void)
{
    /* Main application loop */
    while (1) {
        /* Process button events */
        App_Button_Process();
        
        /* Process LED patterns */
        App_LED_Process();
        
        /* Small delay */
        hal_timer_delay_ms(10);
    }
}

/*============================================================================*/
/* PRIVATE FUNCTIONS                                                          */
/*============================================================================*/

static void App_SystemInit(void)
{
    /* Note: GPIO clock enable is now automatic in pin-based HAL */
    
    /* Initialize UART for debug */
    hal_uart_config_t uart_config = {
        .baudrate = HAL_UART_BAUD_115200,
        .wordlength = HAL_UART_WORDLENGTH_8B,
        .stopbits = HAL_UART_STOPBITS_1,
        .parity = HAL_UART_PARITY_NONE
    };
    hal_uart_init(HAL_UART_1, &uart_config);
    
    /* Initialize BSP (automatically initializes GPIO pins) */
    BSP_LED_Init();
    BSP_BUTTON_Init();
}

static void App_PrintBanner(void)
{
    const char* banner = 
        "\r\n"
        "===========================================\r\n"
        "  Embedded Firmware - Layered Architecture\r\n"
        "  Author: DevbriX\r\n"
        "  Date: 2026-01-07\r\n"
        "===========================================\r\n"
        "\r\n"
        "Architecture Layers:\r\n"
        "  [4] Application Layer\r\n"
        "  [3] Middleware Layer (RTOS)\r\n"
        "  [2] BSP Layer (Board Support)\r\n"
        "  [1] Driver Layer (HAL + MCU)\r\n"
        "  [0] Hardware\r\n"
        "\r\n"
        "System initialized successfully!\r\n"
        "\r\n";
    
    hal_uart_transmit_string(HAL_UART_1, banner);
}

/*============================================================================*/
/* ENTRY POINT                                                                */
/*============================================================================*/

/**
 * @brief Main entry point
 */
int main(void)
{
    /* Initialize application */
    App_Init();
    
    /* Run main loop */
    App_Run();
    
    /* Should never reach here */
    return 0;
}

