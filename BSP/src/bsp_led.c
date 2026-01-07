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
#include "../../HAL/Inc/hal_gpio.h"

/*============================================================================*/
/* PRIVATE TYPES                                                              */
/*============================================================================*/
typedef struct {
    hal_gpio_pin_t pin;
} BSP_LED_Map_t;

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static const BSP_LED_Map_t s_led_map[BSP_LED_MAX] = {
    {BSP_LED1_PIN},  /* LED 1 */
    {BSP_LED2_PIN},  /* LED 2 */
    {BSP_LED3_PIN}   /* LED 3 */
};

static BSP_LED_State_t s_led_state[BSP_LED_MAX] = {BSP_LED_OFF};
static bool s_led_initialized = false;

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

BSP_LED_Status_t BSP_LED_Init(void)
{
    /* Initialize all LED pins */
    for (uint8_t i = 0; i < BSP_LED_MAX; i++) {
        /* Configure pin as output */
        if (hal_gpio_pin_mode(s_led_map[i].pin, HAL_GPIO_MODE_OUTPUT) != HAL_GPIO_OK) {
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
    hal_gpio_state_t pin_state = (BSP_LED_ACTIVE_STATE) ? 
                                HAL_GPIO_STATE_HIGH : HAL_GPIO_STATE_LOW;
    
    hal_gpio_digital_write(s_led_map[led].pin, pin_state);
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
    hal_gpio_state_t pin_state = (BSP_LED_ACTIVE_STATE) ? 
                                HAL_GPIO_STATE_LOW : HAL_GPIO_STATE_HIGH;
    
    hal_gpio_digital_write(s_led_map[led].pin, pin_state);
    s_led_state[led] = BSP_LED_OFF;
    
    return BSP_LED_OK;
}

BSP_LED_Status_t BSP_LED_Toggle(BSP_LED_t led)
{
    /* Validate parameter */
    if (led >= BSP_LED_MAX || !s_led_initialized) {
        return BSP_LED_INVALID_PARAM;
    }
    
    hal_gpio_toggle(s_led_map[led].pin);
    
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
