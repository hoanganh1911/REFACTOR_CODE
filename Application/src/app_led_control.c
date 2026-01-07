/**
 * @file    app_led_control.c
 * @brief   Application - LED Control Module Implementation
 * @author  DevbriX
 * @date    2026-01-07
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "app_led_control.h"
#include "bsp_led.h"
#include "../../HAL/Inc/hal_timer.h"

/*============================================================================*/
/* PRIVATE DEFINES                                                            */
/*============================================================================*/
#define BLINK_SLOW_PERIOD_MS        1000
#define BLINK_FAST_PERIOD_MS        200
#define HEARTBEAT_PATTERN_LENGTH    4

/*============================================================================*/
/* PRIVATE TYPES                                                              */
/*============================================================================*/
typedef struct {
    App_LED_Pattern_t   pattern;
    uint32_t            counter;
    uint8_t             state_index;
} App_LED_Context_t;

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static App_LED_Context_t s_led_context = {
    .pattern = APP_LED_PATTERN_OFF,
    .counter = 0,
    .state_index = 0
};

/* Heartbeat pattern: short on, short off, short on, long off */
static const uint16_t s_heartbeat_pattern[HEARTBEAT_PATTERN_LENGTH] = {
    100,  /* On for 100ms */
    100,  /* Off for 100ms */
    100,  /* On for 100ms */
    700   /* Off for 700ms */
};

/*============================================================================*/
/* PRIVATE FUNCTION PROTOTYPES                                                */
/*============================================================================*/
static void App_LED_ProcessBlink(uint32_t period_ms);
static void App_LED_ProcessHeartbeat(void);

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

void App_LED_Init(void)
{
    /* BSP LED already initialized in main */
    s_led_context.pattern = APP_LED_PATTERN_OFF;
    s_led_context.counter = 0;
    s_led_context.state_index = 0;
    
    BSP_LED_AllOff();
}

void App_LED_SetPattern(App_LED_Pattern_t pattern)
{
    /* Change pattern */
    s_led_context.pattern = pattern;
    s_led_context.counter = 0;
    s_led_context.state_index = 0;
    
    /* Set initial state */
    switch (pattern) {
        case APP_LED_PATTERN_OFF:
            BSP_LED_Off(BSP_LED_1);
            break;
            
        case APP_LED_PATTERN_ON:
            BSP_LED_On(BSP_LED_1);
            break;
            
        default:
            /* Other patterns handled in Process function */
            break;
    }
}

void App_LED_Process(void)
{
    switch (s_led_context.pattern) {
        case APP_LED_PATTERN_OFF:
        case APP_LED_PATTERN_ON:
            /* Static states - nothing to process */
            break;
            
        case APP_LED_PATTERN_BLINK_SLOW:
            App_LED_ProcessBlink(BLINK_SLOW_PERIOD_MS);
            break;
            
        case APP_LED_PATTERN_BLINK_FAST:
            App_LED_ProcessBlink(BLINK_FAST_PERIOD_MS);
            break;
            
        case APP_LED_PATTERN_HEARTBEAT:
            App_LED_ProcessHeartbeat();
            break;
            
        default:
            break;
    }
}

void App_LED_StartupSequence(void)
{
    /* Light up LEDs in sequence */
    for (uint8_t i = 0; i < BSP_LED_MAX; i++) {
        BSP_LED_On((BSP_LED_t)i);
        hal_timer_delay_ms(200);
    }
    
    /* Turn off LEDs in sequence */
    for (uint8_t i = 0; i < BSP_LED_MAX; i++) {
        BSP_LED_Off((BSP_LED_t)i);
        hal_timer_delay_ms(200);
    }
    
    /* Blink all LEDs together */
    for (uint8_t i = 0; i < 3; i++) {
        BSP_LED_AllOn();
        hal_timer_delay_ms(100);
        BSP_LED_AllOff();
        hal_timer_delay_ms(100);
    }
}

/*============================================================================*/
/* PRIVATE FUNCTIONS                                                          */
/*============================================================================*/

static void App_LED_ProcessBlink(uint32_t period_ms)
{
    s_led_context.counter += 10; /* Called every 10ms */
    
    if (s_led_context.counter >= period_ms) {
        s_led_context.counter = 0;
        BSP_LED_Toggle(BSP_LED_1);
    }
}

static void App_LED_ProcessHeartbeat(void)
{
    s_led_context.counter += 10; /* Called every 10ms */
    
    uint16_t current_period = s_heartbeat_pattern[s_led_context.state_index];
    
    if (s_led_context.counter >= current_period) {
        s_led_context.counter = 0;
        
        /* Move to next state */
        s_led_context.state_index++;
        if (s_led_context.state_index >= HEARTBEAT_PATTERN_LENGTH) {
            s_led_context.state_index = 0;
        }
        
        /* Toggle LED (on for even indices, off for odd) */
        if (s_led_context.state_index % 2 == 0) {
            BSP_LED_On(BSP_LED_1);
        } else {
            BSP_LED_Off(BSP_LED_1);
        }
    }
}

