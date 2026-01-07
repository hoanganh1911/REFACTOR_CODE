/**
 * @file    hal_gpio.c
 * @brief   Hardware Abstraction Layer for GPIO - Implementation (Pin-based)
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * Arduino-style GPIO implementation với pin-based numbering.
 * Tự động chuyển đổi pin number sang port/pin cho MCU layer.
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "../Inc/hal_gpio.h"

/* Include platform-specific driver based on build configuration */
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    #include "../Drivers/STM32/Inc/stm32_gpio.h"
#elif defined(MCU_ESP32)
    #include "../Drivers/ESP32/Inc/esp32_gpio.h"
#else
    #include "../Drivers/Generic/Inc/generic_gpio.h"
#endif

#include <stddef.h>

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/

/* Track which pins have been initialized */
static uint8_t s_pin_initialized[(HAL_GPIO_MAX_PIN + 1) / 8] = {0};

/*============================================================================*/
/* PRIVATE FUNCTION PROTOTYPES                                                */
/*============================================================================*/

static bool is_pin_valid(hal_gpio_pin_t pin);
static void mark_pin_initialized(hal_gpio_pin_t pin);
static bool is_pin_initialized(hal_gpio_pin_t pin);

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

hal_gpio_status_t hal_gpio_pin_mode(hal_gpio_pin_t pin, hal_gpio_mode_t mode)
{
    /* Validate pin number */
    if (pin > HAL_GPIO_PIN_MAX) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    /* Configure pin mode and pull */
    hal_gpio_pull_t pull = HAL_GPIO_PULL_NONE;
    hal_gpio_mode_t mcu_mode = mode;
    
    /* Handle special modes with built-in pull resistors */
    switch (mode) {
        case HAL_GPIO_MODE_INPUT_PULLUP:
            mcu_mode = HAL_GPIO_MODE_INPUT;
            pull = HAL_GPIO_PULL_UP;
            break;
            
        case HAL_GPIO_MODE_INPUT_PULLDOWN:
            mcu_mode = HAL_GPIO_MODE_INPUT;
            pull = HAL_GPIO_PULL_DOWN;
            break;
            
        default:
            /* Keep original mode */
            break;
    }
    
    /* Configure pin using platform-specific driver */
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    stm32_gpio_config_pin(pin, mcu_mode, pull, HAL_GPIO_SPEED_LOW);
#elif defined(MCU_ESP32)
    esp32_gpio_config_pin(pin, mcu_mode, pull, HAL_GPIO_SPEED_LOW);
#else
    generic_gpio_config_pin(pin, mcu_mode, pull, HAL_GPIO_SPEED_LOW);
#endif
    
    return HAL_GPIO_OK;
}

hal_gpio_status_t hal_gpio_digital_write(hal_gpio_pin_t pin, hal_gpio_state_t state)
{
    /* Validate pin */
    if (pin > HAL_GPIO_PIN_MAX) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    /* Write pin state using platform-specific driver */
    if (state == HAL_GPIO_STATE_HIGH) {
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
        stm32_gpio_set_pin(pin);
#elif defined(MCU_ESP32)
        esp32_gpio_set_pin(pin);
#else
        generic_gpio_set_pin(pin);
#endif
    } else {
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
        stm32_gpio_reset_pin(pin);
#elif defined(MCU_ESP32)
        esp32_gpio_reset_pin(pin);
#else
        generic_gpio_reset_pin(pin);
#endif
    }
    
    return HAL_GPIO_OK;
}

hal_gpio_state_t hal_gpio_digital_read(hal_gpio_pin_t pin)
{
    /* Validate pin */
    if (pin > HAL_GPIO_PIN_MAX) {
        return HAL_GPIO_STATE_LOW;
    }
    
    /* Read pin state using platform-specific driver */
    uint8_t state;
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    state = stm32_gpio_read_pin(pin);
#elif defined(MCU_ESP32)
    state = esp32_gpio_read_pin(pin);
#else
    state = generic_gpio_read_pin(pin);
#endif
    
    return (state != 0) ? HAL_GPIO_STATE_HIGH : HAL_GPIO_STATE_LOW;
}

hal_gpio_status_t hal_gpio_toggle(hal_gpio_pin_t pin)
{
    /* Validate pin */
    if (pin > HAL_GPIO_PIN_MAX) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    /* Toggle pin using platform-specific driver */
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    stm32_gpio_toggle_pin(pin);
#elif defined(MCU_ESP32)
    esp32_gpio_toggle_pin(pin);
#else
    generic_gpio_toggle_pin(pin);
#endif
    
    return HAL_GPIO_OK;
}

hal_gpio_status_t hal_gpio_config(const hal_gpio_config_t* config)
{
    /* Validate parameter */
    if (config == NULL) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    /* Validate pin number */
    if (config->pin > HAL_GPIO_PIN_MAX) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    /* Configure pin using platform-specific driver */
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    stm32_gpio_config_pin(config->pin, config->mode, 
                          HAL_GPIO_PULL_NONE, config->speed);
#elif defined(MCU_ESP32)
    esp32_gpio_config_pin(config->pin, config->mode, 
                          HAL_GPIO_PULL_NONE, config->speed);
#else
    generic_gpio_config_pin(config->pin, config->mode, 
                            HAL_GPIO_PULL_NONE, config->speed);
#endif
    
    return HAL_GPIO_OK;
}
