/**
 * @file    generic_gpio.c
 * @brief   Generic/Mock GPIO driver implementation
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * Generic GPIO implementation for testing and simulation.
 * This driver provides a mock implementation when no specific
 * MCU is targeted. Useful for unit testing and host-based testing.
 */

#include "../Inc/generic_gpio.h"
#include <stdio.h>

/* Simulate GPIO pin states (max 128 pins) */
static uint8_t gpio_pin_states[128] = {0};
static uint8_t gpio_pin_modes[128] = {0};

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

void generic_gpio_config_pin(uint8_t pin, hal_gpio_mode_t mode,
                             hal_gpio_pull_t pull, hal_gpio_speed_t speed)
{
    (void)pull;
    (void)speed;
    
    if (pin < 128) {
        gpio_pin_modes[pin] = (uint8_t)mode;
        printf("[GENERIC_GPIO] Pin %d configured as mode %d\n", pin, mode);
    }
}

void generic_gpio_set_pin(uint8_t pin)
{
    if (pin < 128) {
        gpio_pin_states[pin] = 1;
        printf("[GENERIC_GPIO] Pin %d set to HIGH\n", pin);
    }
}

void generic_gpio_reset_pin(uint8_t pin)
{
    if (pin < 128) {
        gpio_pin_states[pin] = 0;
        printf("[GENERIC_GPIO] Pin %d set to LOW\n", pin);
    }
}

uint8_t generic_gpio_read_pin(uint8_t pin)
{
    if (pin < 128) {
        printf("[GENERIC_GPIO] Pin %d read: %d\n", pin, gpio_pin_states[pin]);
        return gpio_pin_states[pin];
    }
    return 0;
}

void generic_gpio_toggle_pin(uint8_t pin)
{
    if (pin < 128) {
        gpio_pin_states[pin] = !gpio_pin_states[pin];
        printf("[GENERIC_GPIO] Pin %d toggled to %d\n", pin, gpio_pin_states[pin]);
    }
}
