/**
 * @file    bsp_led.c
 * @brief   Board Support Package - LED Driver Implementation
 * @author  DevbriX
 * @date    2026-01-07
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "bsp_led.h"
#include "bsp_config.h"
#include "hal_gpio.h"

/*============================================================================*/
/* PRIVATE TYPES                                                              */
/*============================================================================*/
typedef struct {
    HAL_GPIO_Port_t port;
    uint16_t        pin;
} BSP_LED_Map_t;

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static const BSP_LED_Map_t s_led_map[BSP_LED_MAX] = {
    {BSP_LED1_PORT, BSP_LED1_PIN},  /* LED 1 */
    {BSP_LED2_PORT, BSP_LED2_PIN},  /* LED 2 */
    {BSP_LED3_PORT, BSP_LED3_PIN}   /* LED 3 */
};

static BSP_LED_State_t s_led_state[BSP_LED_MAX] = {BSP_LED_OFF};
static bool s_led_initialized = false;

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

BSP_LED_Status_t BSP_LED_Init(void)
{
    HAL_GPIO_Config_t gpio_config;
    
    /* Initialize all LED GPIO ports */
    for (uint8_t i = 0; i < BSP_LED_MAX; i++) {
        /* Initialize GPIO port */
        HAL_GPIO_Init(s_led_map[i].port);
        
        /* Configure pin as output */
        gpio_config.Pin = s_led_map[i].pin;
        gpio_config.Mode = HAL_GPIO_MODE_OUTPUT;
        gpio_config.Pull = HAL_GPIO_PULL_NONE;
        gpio_config.Speed = HAL_GPIO_SPEED_LOW;
        
        if (HAL_GPIO_ConfigPin(s_led_map[i].port, &gpio_config) != HAL_GPIO_OK) {
            return BSP_LED_ERROR;
        }
        
        /* Turn off LED initially */
        BSP_LED_Off((BSP_LED_t)i);
    }
    
    s_led_initialized = true;
    
    return BSP_LED_OK;
}

BSP_LED_Status_t BSP_LED_On(BSP_LED_t led)
{
    /* Validate parameter */
    if (led >= BSP_LED_MAX || !s_led_initialized) {
        return BSP_LED_INVALID_PARAM;
    }
    
    /* Set pin state based on active level */
    HAL_GPIO_PinState_t pin_state = (BSP_LED_ACTIVE_STATE) ? 
                                    HAL_GPIO_PIN_SET : HAL_GPIO_PIN_RESET;
    
    HAL_GPIO_WritePin(s_led_map[led].port, s_led_map[led].pin, pin_state);
    s_led_state[led] = BSP_LED_ON;
    
    return BSP_LED_OK;
}

BSP_LED_Status_t BSP_LED_Off(BSP_LED_t led)
{
    /* Validate parameter */
    if (led >= BSP_LED_MAX || !s_led_initialized) {
        return BSP_LED_INVALID_PARAM;
    }
    
    /* Set pin state based on active level */
    HAL_GPIO_PinState_t pin_state = (BSP_LED_ACTIVE_STATE) ? 
                                    HAL_GPIO_PIN_RESET : HAL_GPIO_PIN_SET;
    
    HAL_GPIO_WritePin(s_led_map[led].port, s_led_map[led].pin, pin_state);
    s_led_state[led] = BSP_LED_OFF;
    
    return BSP_LED_OK;
}

BSP_LED_Status_t BSP_LED_Toggle(BSP_LED_t led)
{
    /* Validate parameter */
    if (led >= BSP_LED_MAX || !s_led_initialized) {
        return BSP_LED_INVALID_PARAM;
    }
    
    HAL_GPIO_TogglePin(s_led_map[led].port, s_led_map[led].pin);
    
    /* Update state */
    s_led_state[led] = (s_led_state[led] == BSP_LED_ON) ? 
                       BSP_LED_OFF : BSP_LED_ON;
    
    return BSP_LED_OK;
}

BSP_LED_Status_t BSP_LED_SetState(BSP_LED_t led, BSP_LED_State_t state)
{
    if (state == BSP_LED_ON) {
        return BSP_LED_On(led);
    } else {
        return BSP_LED_Off(led);
    }
}

BSP_LED_State_t BSP_LED_GetState(BSP_LED_t led)
{
    if (led >= BSP_LED_MAX) {
        return BSP_LED_OFF;
    }
    
    return s_led_state[led];
}

BSP_LED_Status_t BSP_LED_AllOn(void)
{
    for (uint8_t i = 0; i < BSP_LED_MAX; i++) {
        BSP_LED_On((BSP_LED_t)i);
    }
    
    return BSP_LED_OK;
}

BSP_LED_Status_t BSP_LED_AllOff(void)
{
    for (uint8_t i = 0; i < BSP_LED_MAX; i++) {
        BSP_LED_Off((BSP_LED_t)i);
    }
    
    return BSP_LED_OK;
}

