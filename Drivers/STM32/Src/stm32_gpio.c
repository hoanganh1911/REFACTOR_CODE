/**
 * @file    stm32_gpio.c
 * @brief   STM32-specific GPIO driver implementation
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * GPIO driver for STM32F4/H7 microcontrollers.
 * Implements direct register access for GPIO control.
 * 
 * Supported MCUs:
 * - STM32F4 series
 * - STM32H7 series
 * 
 * This file should only be compiled when MCU_STM32F4 or MCU_STM32H7 is defined.
 */

#include "../Inc/stm32_gpio.h"
#include "../../Config/mcu_config.h"

#if defined(MCU_STM32F4) || defined(MCU_STM32H7)

#include <stddef.h>

/*============================================================================*/
/* STM32 REGISTER DEFINITIONS                                                 */
/*============================================================================*/

/* GPIO Port Base Addresses */
#define GPIOA_BASE      0x40020000UL
#define GPIOB_BASE      0x40020400UL
#define GPIOC_BASE      0x40020800UL
#define GPIOD_BASE      0x40020C00UL
#define GPIOE_BASE      0x40021000UL
#define GPIOF_BASE      0x40021400UL
#define GPIOG_BASE      0x40021800UL
#define GPIOH_BASE      0x40021C00UL

/* RCC (Reset and Clock Control) */
#define RCC_BASE        0x40023800UL
#define RCC_AHB1ENR     (*(volatile uint32_t*)(RCC_BASE + 0x30))

/* GPIO Register Structure */
typedef struct {
    volatile uint32_t MODER;    /**< GPIO port mode register */
    volatile uint32_t OTYPER;   /**< GPIO port output type register */
    volatile uint32_t OSPEEDR;  /**< GPIO port output speed register */
    volatile uint32_t PUPDR;    /**< GPIO port pull-up/pull-down register */
    volatile uint32_t IDR;      /**< GPIO port input data register */
    volatile uint32_t ODR;      /**< GPIO port output data register */
    volatile uint32_t BSRR;     /**< GPIO port bit set/reset register */
    volatile uint32_t LCKR;     /**< GPIO port configuration lock register */
    volatile uint32_t AFR[2];   /**< GPIO alternate function registers */
} GPIO_TypeDef;

/* GPIO Port Pointers */
#define GPIOA   ((GPIO_TypeDef*)GPIOA_BASE)
#define GPIOB   ((GPIO_TypeDef*)GPIOB_BASE)
#define GPIOC   ((GPIO_TypeDef*)GPIOC_BASE)
#define GPIOD   ((GPIO_TypeDef*)GPIOD_BASE)
#define GPIOE   ((GPIO_TypeDef*)GPIOE_BASE)
#define GPIOF   ((GPIO_TypeDef*)GPIOF_BASE)
#define GPIOG   ((GPIO_TypeDef*)GPIOG_BASE)
#define GPIOH   ((GPIO_TypeDef*)GPIOH_BASE)

/*============================================================================*/
/* PRIVATE TYPES                                                              */
/*============================================================================*/

/**
 * @brief STM32 pin mapping structure
 * Maps abstract pin number to physical GPIO port and pin
 */
typedef struct {
    GPIO_TypeDef* port;     /**< GPIO port base address */
    uint8_t pin_num;        /**< Pin number within port (0-15) */
} stm32_pin_map_t;

/*============================================================================*/
/* PIN MAPPING TABLE                                                          */
/*============================================================================*/

/**
 * PIN MAPPING TABLE for STM32 Blue Pill Board
 * 
 * This table defines how abstract pin numbers map to physical STM32 pins.
 * Customize this table for your specific board layout.
 * 
 * Default mapping (Blue Pill):
 * - Pin 0-15:   GPIOA (PA0-PA15)
 * - Pin 16-31:  GPIOB (PB0-PB15) 
 * - Pin 32-47:  GPIOC (PC0-PC15)
 * - Pin 48-63:  GPIOD (PD0-PD15)
 * - Pin 64-79:  GPIOE (PE0-PE15)
 * 
 * Special pins:
 * - Pin 13:  PA13 (SWDIO - be careful!)
 * - Pin 14:  PA14 (SWCLK - be careful!)
 * - Pin 45:  PC13 (Built-in LED on Blue Pill)
 */
static const stm32_pin_map_t pin_map[] = {
    /* Pin 0-15: Port A (PA0-PA15) */
    {GPIOA, 0},  {GPIOA, 1},  {GPIOA, 2},  {GPIOA, 3},
    {GPIOA, 4},  {GPIOA, 5},  {GPIOA, 6},  {GPIOA, 7},
    {GPIOA, 8},  {GPIOA, 9},  {GPIOA, 10}, {GPIOA, 11},
    {GPIOA, 12}, {GPIOA, 13}, {GPIOA, 14}, {GPIOA, 15},
    
    /* Pin 16-31: Port B (PB0-PB15) */
    {GPIOB, 0},  {GPIOB, 1},  {GPIOB, 2},  {GPIOB, 3},
    {GPIOB, 4},  {GPIOB, 5},  {GPIOB, 6},  {GPIOB, 7},
    {GPIOB, 8},  {GPIOB, 9},  {GPIOB, 10}, {GPIOB, 11},
    {GPIOB, 12}, {GPIOB, 13}, {GPIOB, 14}, {GPIOB, 15},
    
    /* Pin 32-47: Port C (PC0-PC15) */
    {GPIOC, 0},  {GPIOC, 1},  {GPIOC, 2},  {GPIOC, 3},
    {GPIOC, 4},  {GPIOC, 5},  {GPIOC, 6},  {GPIOC, 7},
    {GPIOC, 8},  {GPIOC, 9},  {GPIOC, 10}, {GPIOC, 11},
    {GPIOC, 12}, {GPIOC, 13}, {GPIOC, 14}, {GPIOC, 15},
    
    /* Pin 48-63: Port D (PD0-PD15) - Optional, add if your board has it */
    {GPIOD, 0},  {GPIOD, 1},  {GPIOD, 2},  {GPIOD, 3},
    {GPIOD, 4},  {GPIOD, 5},  {GPIOD, 6},  {GPIOD, 7},
    {GPIOD, 8},  {GPIOD, 9},  {GPIOD, 10}, {GPIOD, 11},
    {GPIOD, 12}, {GPIOD, 13}, {GPIOD, 14}, {GPIOD, 15},
    
    /* Pin 64-79: Port E (PE0-PE15) - Optional, add if your board has it */
    {GPIOE, 0},  {GPIOE, 1},  {GPIOE, 2},  {GPIOE, 3},
    {GPIOE, 4},  {GPIOE, 5},  {GPIOE, 6},  {GPIOE, 7},
    {GPIOE, 8},  {GPIOE, 9},  {GPIOE, 10}, {GPIOE, 11},
    {GPIOE, 12}, {GPIOE, 13}, {GPIOE, 14}, {GPIOE, 15},
};

#define PIN_MAP_SIZE  (sizeof(pin_map) / sizeof(pin_map[0]))

/*============================================================================*/
/* PRIVATE FUNCTION PROTOTYPES                                                */
/*============================================================================*/

static void enable_gpio_clock(GPIO_TypeDef* port);

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

void stm32_gpio_config_pin(uint8_t pin, hal_gpio_mode_t mode,
                           hal_gpio_pull_t pull, hal_gpio_speed_t speed)
{
    /* Validate pin number */
    if (pin >= PIN_MAP_SIZE) return;
    
    const stm32_pin_map_t* mapping = &pin_map[pin];
    GPIO_TypeDef* port = mapping->port;
    uint8_t pin_num = mapping->pin_num;
    
    /* Enable clock for this port */
    enable_gpio_clock(port);
    
    /* Configure GPIO mode (INPUT=0, OUTPUT=1, ALTERNATE=2, ANALOG=3) */
    port->MODER &= ~(0x03U << (pin_num * 2));
    switch (mode) {
        case HAL_GPIO_MODE_INPUT:
            port->MODER |= (0x00U << (pin_num * 2));
            break;
        case HAL_GPIO_MODE_OUTPUT:
        case HAL_GPIO_MODE_OUTPUT_OD:
            port->MODER |= (0x01U << (pin_num * 2));
            break;
        case HAL_GPIO_MODE_ALTERNATE:
            port->MODER |= (0x02U << (pin_num * 2));
            break;
        case HAL_GPIO_MODE_ANALOG:
            port->MODER |= (0x03U << (pin_num * 2));
            break;
        default:
            break;
    }
    
    /* Configure output type (Push-Pull=0, Open-Drain=1) */
    if (mode == HAL_GPIO_MODE_OUTPUT_OD) {
        port->OTYPER |= (1U << pin_num);
    } else {
        port->OTYPER &= ~(1U << pin_num);
    }
    
    /* Configure output speed */
    port->OSPEEDR &= ~(0x03U << (pin_num * 2));
    port->OSPEEDR |= (speed << (pin_num * 2));
    
    /* Configure pull-up/pull-down */
    port->PUPDR &= ~(0x03U << (pin_num * 2));
    port->PUPDR |= (pull << (pin_num * 2));
}

void stm32_gpio_set_pin(uint8_t pin)
{
    if (pin >= PIN_MAP_SIZE) return;
    
    const stm32_pin_map_t* mapping = &pin_map[pin];
    /* Use BSRR for atomic set operation (lower 16 bits set pins) */
    mapping->port->BSRR = (1U << mapping->pin_num);
}

void stm32_gpio_reset_pin(uint8_t pin)
{
    if (pin >= PIN_MAP_SIZE) return;
    
    const stm32_pin_map_t* mapping = &pin_map[pin];
    /* Use BSRR for atomic reset operation (upper 16 bits reset pins) */
    mapping->port->BSRR = (1U << (mapping->pin_num + 16));
}

uint8_t stm32_gpio_read_pin(uint8_t pin)
{
    if (pin >= PIN_MAP_SIZE) return 0;
    
    const stm32_pin_map_t* mapping = &pin_map[pin];
    /* Read from IDR (Input Data Register) */
    return (mapping->port->IDR & (1U << mapping->pin_num)) ? 1 : 0;
}

void stm32_gpio_toggle_pin(uint8_t pin)
{
    if (pin >= PIN_MAP_SIZE) return;
    
    const stm32_pin_map_t* mapping = &pin_map[pin];
    /* Toggle by XOR-ing ODR (Output Data Register) */
    mapping->port->ODR ^= (1U << mapping->pin_num);
}

/*============================================================================*/
/* PRIVATE FUNCTIONS                                                          */
/*============================================================================*/

/**
 * @brief Enable GPIO port clock
 * @param port GPIO port pointer
 */
static void enable_gpio_clock(GPIO_TypeDef* port)
{
    if (port == GPIOA) RCC_AHB1ENR |= (1U << 0);
    else if (port == GPIOB) RCC_AHB1ENR |= (1U << 1);
    else if (port == GPIOC) RCC_AHB1ENR |= (1U << 2);
    else if (port == GPIOD) RCC_AHB1ENR |= (1U << 3);
    else if (port == GPIOE) RCC_AHB1ENR |= (1U << 4);
    else if (port == GPIOF) RCC_AHB1ENR |= (1U << 5);
    else if (port == GPIOG) RCC_AHB1ENR |= (1U << 6);
    else if (port == GPIOH) RCC_AHB1ENR |= (1U << 7);
}

#endif /* MCU_STM32F4 || MCU_STM32H7 */

