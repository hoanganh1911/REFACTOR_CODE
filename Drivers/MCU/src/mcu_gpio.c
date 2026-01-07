/**
 * @file    mcu_gpio.c
 * @brief   MCU-specific GPIO driver - Implementation
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * GPIO driver implementation cho STM32 và ESP32.
 * Sử dụng conditional compilation để hỗ trợ nhiều MCU.
 * 
 * Supported MCUs:
 * - STM32F4 family
 * - STM32H7 family
 * - ESP32
 * - Generic (mock implementation)
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "mcu_gpio.h"
#include "mcu_config.h"

#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32 HAL Library (nếu sử dụng) */
    /* #include "stm32f4xx.h" hoặc "stm32h7xx.h" */
    
    /* Hoặc định nghĩa trực tiếp registers */
    #define GPIOA_BASE      0x40020000UL
    #define GPIOB_BASE      0x40020400UL
    #define GPIOC_BASE      0x40020800UL
    #define GPIOD_BASE      0x40020C00UL
    #define GPIOE_BASE      0x40021000UL
    
    #define RCC_BASE        0x40023800UL
    #define RCC_AHB1ENR     (*(volatile uint32_t*)(RCC_BASE + 0x30))
    
    typedef struct {
        volatile uint32_t MODER;    /* Mode register */
        volatile uint32_t OTYPER;   /* Output type register */
        volatile uint32_t OSPEEDR;  /* Output speed register */
        volatile uint32_t PUPDR;    /* Pull-up/pull-down register */
        volatile uint32_t IDR;      /* Input data register */
        volatile uint32_t ODR;      /* Output data register */
        volatile uint32_t BSRR;     /* Bit set/reset register */
        volatile uint32_t LCKR;     /* Lock register */
        volatile uint32_t AFR[2];   /* Alternate function registers */
    } GPIO_TypeDef;
    
    #define GPIOA   ((GPIO_TypeDef*)GPIOA_BASE)
    #define GPIOB   ((GPIO_TypeDef*)GPIOB_BASE)
    #define GPIOC   ((GPIO_TypeDef*)GPIOC_BASE)
    #define GPIOD   ((GPIO_TypeDef*)GPIOD_BASE)
    #define GPIOE   ((GPIO_TypeDef*)GPIOE_BASE)
    
#elif defined(MCU_ESP32)
    #include "driver/gpio.h"
    
#else
    /* Generic/Mock implementation */
    typedef struct {
        volatile uint32_t MODE;
        volatile uint32_t ODR;
        volatile uint32_t IDR;
        volatile uint32_t PUPD;
        volatile uint32_t SPEED;
    } GPIO_Registers_t;
    
    static GPIO_Registers_t s_gpio_ports[HAL_GPIO_PORT_MAX];
#endif

/*============================================================================*/
/* PRIVATE FUNCTION PROTOTYPES                                                */
/*============================================================================*/
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
static GPIO_TypeDef* MCU_GPIO_GetPort(HAL_GPIO_Port_t port);
static uint32_t MCU_GPIO_GetPinPosition(uint16_t pin);
#endif

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

void MCU_GPIO_EnableClock(HAL_GPIO_Port_t port)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Enable GPIO clock via RCC */
    if (port < HAL_GPIO_PORT_MAX) {
        RCC_AHB1ENR |= (1U << port);
    }
    
#elif defined(MCU_ESP32)
    /* ESP32: GPIO clock is always enabled */
    (void)port;
    
#else
    /* Generic/Mock implementation */
    (void)port;
#endif
}

void MCU_GPIO_DisableClock(HAL_GPIO_Port_t port)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Disable GPIO clock via RCC */
    if (port < HAL_GPIO_PORT_MAX) {
        RCC_AHB1ENR &= ~(1U << port);
    }
    
#elif defined(MCU_ESP32)
    /* ESP32: Cannot disable GPIO clock */
    (void)port;
    
#else
    /* Generic/Mock implementation */
    (void)port;
#endif
}

void MCU_GPIO_ConfigPin(HAL_GPIO_Port_t port, uint16_t pin,
                        HAL_GPIO_Mode_t mode, HAL_GPIO_Pull_t pull,
                        HAL_GPIO_Speed_t speed)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32 implementation */
    GPIO_TypeDef* gpio = MCU_GPIO_GetPort(port);
    if (gpio == NULL) {
        return;
    }
    
    uint32_t pin_pos = MCU_GPIO_GetPinPosition(pin);
    uint32_t pos_bit = 1U << pin_pos;
    
    /* Configure mode (INPUT=0, OUTPUT=1, ALTERNATE=2, ANALOG=3) */
    gpio->MODER &= ~(0x03U << (pin_pos * 2));
    gpio->MODER |= (mode << (pin_pos * 2));
    
    /* Configure output type (Push-Pull=0, Open-Drain=1) */
    gpio->OTYPER &= ~pos_bit;  /* Push-Pull by default */
    
    /* Configure speed */
    gpio->OSPEEDR &= ~(0x03U << (pin_pos * 2));
    gpio->OSPEEDR |= (speed << (pin_pos * 2));
    
    /* Configure pull-up/pull-down */
    gpio->PUPDR &= ~(0x03U << (pin_pos * 2));
    gpio->PUPDR |= (pull << (pin_pos * 2));
    
#elif defined(MCU_ESP32)
    /* ESP32 implementation */
    uint32_t pin_num = MCU_GPIO_GetPinPosition(pin);
    
    /* Configure mode */
    gpio_config_t io_conf = {0};
    io_conf.pin_bit_mask = (1ULL << pin_num);
    
    switch (mode) {
        case HAL_GPIO_MODE_INPUT:
            io_conf.mode = GPIO_MODE_INPUT;
            break;
        case HAL_GPIO_MODE_OUTPUT:
            io_conf.mode = GPIO_MODE_OUTPUT;
            break;
        default:
            io_conf.mode = GPIO_MODE_INPUT;
            break;
    }
    
    /* Configure pull-up/pull-down */
    switch (pull) {
        case HAL_GPIO_PULL_UP:
            io_conf.pull_up_en = GPIO_PULLUP_ENABLE;
            io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
            break;
        case HAL_GPIO_PULL_DOWN:
            io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
            io_conf.pull_down_en = GPIO_PULLDOWN_ENABLE;
            break;
        default:
            io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
            io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
            break;
    }
    
    io_conf.intr_type = GPIO_INTR_DISABLE;
    gpio_config(&io_conf);
    
    (void)speed;  /* ESP32 doesn't have speed config */
    
#else
    /* Generic/Mock implementation */
    if (port >= HAL_GPIO_PORT_MAX) {
        return;
    }
    
    uint8_t pin_pos = 0;
    uint16_t temp_pin = pin;
    while (temp_pin >>= 1) {
        pin_pos++;
    }
    
    s_gpio_ports[port].MODE &= ~(0x03U << (pin_pos * 2));
    s_gpio_ports[port].MODE |= (mode << (pin_pos * 2));
    s_gpio_ports[port].PUPD &= ~(0x03U << (pin_pos * 2));
    s_gpio_ports[port].PUPD |= (pull << (pin_pos * 2));
    s_gpio_ports[port].SPEED &= ~(0x03U << (pin_pos * 2));
    s_gpio_ports[port].SPEED |= (speed << (pin_pos * 2));
#endif
}

void MCU_GPIO_SetPin(HAL_GPIO_Port_t port, uint16_t pin)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Use BSRR for atomic set */
    GPIO_TypeDef* gpio = MCU_GPIO_GetPort(port);
    if (gpio != NULL) {
        gpio->BSRR = pin;  /* Set bits in lower 16 bits */
    }
    
#elif defined(MCU_ESP32)
    /* ESP32: Set GPIO level */
    uint32_t pin_num = MCU_GPIO_GetPinPosition(pin);
    gpio_set_level((gpio_num_t)pin_num, 1);
    
#else
    /* Generic/Mock implementation */
    if (port < HAL_GPIO_PORT_MAX) {
        s_gpio_ports[port].ODR |= pin;
    }
#endif
}

void MCU_GPIO_ResetPin(HAL_GPIO_Port_t port, uint16_t pin)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Use BSRR for atomic reset */
    GPIO_TypeDef* gpio = MCU_GPIO_GetPort(port);
    if (gpio != NULL) {
        gpio->BSRR = (pin << 16);  /* Reset bits in upper 16 bits */
    }
    
#elif defined(MCU_ESP32)
    /* ESP32: Clear GPIO level */
    uint32_t pin_num = MCU_GPIO_GetPinPosition(pin);
    gpio_set_level((gpio_num_t)pin_num, 0);
    
#else
    /* Generic/Mock implementation */
    if (port < HAL_GPIO_PORT_MAX) {
        s_gpio_ports[port].ODR &= ~pin;
    }
#endif
}

uint8_t MCU_GPIO_ReadPin(HAL_GPIO_Port_t port, uint16_t pin)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Read IDR register */
    GPIO_TypeDef* gpio = MCU_GPIO_GetPort(port);
    if (gpio != NULL) {
        return (gpio->IDR & pin) ? 1 : 0;
    }
    return 0;
    
#elif defined(MCU_ESP32)
    /* ESP32: Read GPIO level */
    uint32_t pin_num = MCU_GPIO_GetPinPosition(pin);
    return gpio_get_level((gpio_num_t)pin_num);
    
#else
    /* Generic/Mock implementation */
    if (port < HAL_GPIO_PORT_MAX) {
        return (s_gpio_ports[port].IDR & pin) ? 1 : 0;
    }
    return 0;
#endif
}

void MCU_GPIO_TogglePin(HAL_GPIO_Port_t port, uint16_t pin)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: XOR ODR register */
    GPIO_TypeDef* gpio = MCU_GPIO_GetPort(port);
    if (gpio != NULL) {
        gpio->ODR ^= pin;
    }
    
#elif defined(MCU_ESP32)
    /* ESP32: Toggle GPIO level */
    uint32_t pin_num = MCU_GPIO_GetPinPosition(pin);
    int level = gpio_get_level((gpio_num_t)pin_num);
    gpio_set_level((gpio_num_t)pin_num, !level);
    
#else
    /* Generic/Mock implementation */
    if (port < HAL_GPIO_PORT_MAX) {
        s_gpio_ports[port].ODR ^= pin;
    }
#endif
}

/*============================================================================*/
/* PRIVATE FUNCTIONS                                                          */
/*============================================================================*/

#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
static GPIO_TypeDef* MCU_GPIO_GetPort(HAL_GPIO_Port_t port)
{
    switch (port) {
        case HAL_GPIO_PORT_A: return GPIOA;
        case HAL_GPIO_PORT_B: return GPIOB;
        case HAL_GPIO_PORT_C: return GPIOC;
        case HAL_GPIO_PORT_D: return GPIOD;
        case HAL_GPIO_PORT_E: return GPIOE;
        default: return NULL;
    }
}

static uint32_t MCU_GPIO_GetPinPosition(uint16_t pin)
{
    /* Convert pin mask to position (0-15) */
    uint32_t pos = 0;
    uint16_t pin_mask = pin;
    
    while (pin_mask > 1) {
        pin_mask >>= 1;
        pos++;
    }
    
    return pos;
}
#endif

#if defined(MCU_ESP32)
static uint32_t MCU_GPIO_GetPinPosition(uint16_t pin)
{
    /* For ESP32, assume pin is already the pin number */
    /* Or convert from mask to number */
    uint32_t pos = 0;
    uint16_t pin_mask = pin;
    
    while (pin_mask > 1) {
        pin_mask >>= 1;
        pos++;
    }
    
    return pos;
}
#endif

