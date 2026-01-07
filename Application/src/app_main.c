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
#include "hal_gpio.h"
#include "hal_uart.h"
#include "hal_timer.h"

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
        HAL_TIMER_DelayMs(10);
    }
}

/*============================================================================*/
/* PRIVATE FUNCTIONS                                                          */
/*============================================================================*/

static void App_SystemInit(void)
{
    /* Initialize HAL layers */
    HAL_GPIO_Init(HAL_GPIO_PORT_A);
    HAL_GPIO_Init(HAL_GPIO_PORT_B);
    HAL_GPIO_Init(HAL_GPIO_PORT_C);
    
    /* Initialize UART for debug */
    HAL_UART_Config_t uart_config = {
        .BaudRate = HAL_UART_BAUD_115200,
        .WordLength = HAL_UART_WORDLENGTH_8B,
        .StopBits = HAL_UART_STOPBITS_1,
        .Parity = HAL_UART_PARITY_NONE
    };
    HAL_UART_Init(HAL_UART_1, &uart_config);
    
    /* Initialize BSP */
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
    
    HAL_UART_TransmitString(HAL_UART_1, banner);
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

