/**
 * @file    bsp_button.c
 * @brief   Board Support Package - Button Driver Implementation
 * @author  DevbriX
 * @date    2026-01-07
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "bsp_button.h"
#include "bsp_config.h"
#include "hal_gpio.h"
#include "hal_timer.h"

/*============================================================================*/
/* PRIVATE TYPES                                                              */
/*============================================================================*/
typedef struct {
    HAL_GPIO_Port_t port;
    uint16_t        pin;
} BSP_BUTTON_Map_t;

typedef struct {
    BSP_BUTTON_State_t      current_state;
    BSP_BUTTON_State_t      last_state;
    uint32_t                debounce_time;
    BSP_BUTTON_Callback_t   callback;
} BSP_BUTTON_Context_t;

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static const BSP_BUTTON_Map_t s_button_map[BSP_BUTTON_MAX] = {
    {BSP_BUTTON1_PORT, BSP_BUTTON1_PIN},  /* Button 1 */
    {BSP_BUTTON2_PORT, BSP_BUTTON2_PIN}   /* Button 2 */
};

static BSP_BUTTON_Context_t s_button_context[BSP_BUTTON_MAX];
static bool s_button_initialized = false;
static uint32_t s_tick_count = 0;

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

BSP_BUTTON_Status_t BSP_BUTTON_Init(void)
{
    HAL_GPIO_Config_t gpio_config;
    
    /* Initialize all button GPIO ports */
    for (uint8_t i = 0; i < BSP_BUTTON_MAX; i++) {
        /* Initialize GPIO port */
        HAL_GPIO_Init(s_button_map[i].port);
        
        /* Configure pin as input with pull-up/pull-down */
        gpio_config.Pin = s_button_map[i].pin;
        gpio_config.Mode = HAL_GPIO_MODE_INPUT;
        gpio_config.Pull = (BSP_BUTTON_PRESSED_STATE) ? 
                          HAL_GPIO_PULL_DOWN : HAL_GPIO_PULL_UP;
        gpio_config.Speed = HAL_GPIO_SPEED_LOW;
        
        if (HAL_GPIO_ConfigPin(s_button_map[i].port, &gpio_config) != HAL_GPIO_OK) {
            return BSP_BUTTON_ERROR;
        }
        
        /* Initialize context */
        s_button_context[i].current_state = BSP_BUTTON_RELEASED;
        s_button_context[i].last_state = BSP_BUTTON_RELEASED;
        s_button_context[i].debounce_time = 0;
        s_button_context[i].callback = NULL;
    }
    
    s_button_initialized = true;
    
    return BSP_BUTTON_OK;
}

BSP_BUTTON_State_t BSP_BUTTON_GetState(BSP_BUTTON_t button)
{
    /* Validate parameter */
    if (button >= BSP_BUTTON_MAX || !s_button_initialized) {
        return BSP_BUTTON_RELEASED;
    }
    
    /* Read pin state */
    HAL_GPIO_PinState_t pin_state = HAL_GPIO_ReadPin(s_button_map[button].port, 
                                                       s_button_map[button].pin);
    
    /* Convert to button state based on active level */
    if (BSP_BUTTON_PRESSED_STATE) {
        return (pin_state == HAL_GPIO_PIN_SET) ? 
               BSP_BUTTON_PRESSED : BSP_BUTTON_RELEASED;
    } else {
        return (pin_state == HAL_GPIO_PIN_RESET) ? 
               BSP_BUTTON_PRESSED : BSP_BUTTON_RELEASED;
    }
}

bool BSP_BUTTON_IsPressed(BSP_BUTTON_t button)
{
    return (BSP_BUTTON_GetState(button) == BSP_BUTTON_PRESSED);
}

BSP_BUTTON_Status_t BSP_BUTTON_RegisterCallback(BSP_BUTTON_t button,
                                                 BSP_BUTTON_Callback_t callback)
{
    /* Validate parameter */
    if (button >= BSP_BUTTON_MAX) {
        return BSP_BUTTON_INVALID_PARAM;
    }
    
    s_button_context[button].callback = callback;
    
    return BSP_BUTTON_OK;
}

void BSP_BUTTON_Process(void)
{
    if (!s_button_initialized) {
        return;
    }
    
    s_tick_count++;
    
    /* Process each button */
    for (uint8_t i = 0; i < BSP_BUTTON_MAX; i++) {
        BSP_BUTTON_State_t current = BSP_BUTTON_GetState((BSP_BUTTON_t)i);
        
        /* Check for state change */
        if (current != s_button_context[i].last_state) {
            /* Start debounce timer */
            s_button_context[i].debounce_time = s_tick_count;
        } else {
            /* Check if debounce time has elapsed */
            if ((s_tick_count - s_button_context[i].debounce_time) >= BSP_BUTTON_DEBOUNCE_TIME) {
                /* Update current state */
                if (current != s_button_context[i].current_state) {
                    s_button_context[i].current_state = current;
                    
                    /* Call callback on button press */
                    if (current == BSP_BUTTON_PRESSED && 
                        s_button_context[i].callback != NULL) {
                        s_button_context[i].callback((BSP_BUTTON_t)i);
                    }
                }
            }
        }
        
        s_button_context[i].last_state = current;
    }
}

