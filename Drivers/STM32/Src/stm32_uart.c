/**
 * @file    mcu_uart.c
 * @brief   MCU-specific UART driver - Implementation
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * UART driver implementation cho STM32 và ESP32.
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "mcu_uart.h"
#include "mcu_config.h"
#include <string.h>

#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32 UART Registers */
    #define USART1_BASE     0x40011000UL
    #define USART2_BASE     0x40004400UL
    #define USART3_BASE     0x40004800UL
    
    typedef struct {
        volatile uint32_t SR;   /* Status register */
        volatile uint32_t DR;   /* Data register */
        volatile uint32_t BRR;  /* Baud rate register */
        volatile uint32_t CR1;  /* Control register 1 */
        volatile uint32_t CR2;  /* Control register 2 */
        volatile uint32_t CR3;  /* Control register 3 */
        volatile uint32_t GTPR; /* Guard time and prescaler register */
    } USART_TypeDef;
    
    #define USART1  ((USART_TypeDef*)USART1_BASE)
    #define USART2  ((USART_TypeDef*)USART2_BASE)
    #define USART3  ((USART_TypeDef*)USART3_BASE)
    
    /* USART_SR flags */
    #define USART_SR_TXE    (1U << 7)   /* Transmit data register empty */
    #define USART_SR_TC     (1U << 6)   /* Transmission complete */
    #define USART_SR_RXNE   (1U << 5)   /* Read data register not empty */
    
    /* USART_CR1 flags */
    #define USART_CR1_UE    (1U << 13)  /* USART enable */
    #define USART_CR1_M     (1U << 12)  /* Word length */
    #define USART_CR1_PCE   (1U << 10)  /* Parity control enable */
    #define USART_CR1_PS    (1U << 9)   /* Parity selection */
    #define USART_CR1_TE    (1U << 3)   /* Transmitter enable */
    #define USART_CR1_RE    (1U << 2)   /* Receiver enable */
    
    /* USART_CR2 flags */
    #define USART_CR2_STOP  (3U << 12)  /* STOP bits */
    
    #define RCC_APB2ENR     (*(volatile uint32_t*)(0x40023800UL + 0x44))
    #define RCC_APB1ENR     (*(volatile uint32_t*)(0x40023800UL + 0x40))
    
#elif defined(MCU_ESP32)
    #include "driver/uart.h"
    
#else
    /* Generic/Mock */
#endif

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static bool s_uart_busy[HAL_UART_MAX] = {false};

/*============================================================================*/
/* PRIVATE FUNCTION PROTOTYPES                                                */
/*============================================================================*/
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
static USART_TypeDef* MCU_UART_GetInstance(HAL_UART_Instance_t instance);
static uint32_t MCU_UART_GetTickCount(void);
#endif

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

int MCU_UART_Init(HAL_UART_Instance_t instance, 
                  HAL_UART_BaudRate_t baudrate,
                  HAL_UART_WordLength_t wordlength,
                  HAL_UART_StopBits_t stopbits,
                  HAL_UART_Parity_t parity)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32 UART initialization */
    USART_TypeDef* uart = MCU_UART_GetInstance(instance);
    if (uart == NULL) {
        return -1;
    }
    
    /* Enable UART clock */
    if (instance == HAL_UART_1) {
        RCC_APB2ENR |= (1U << 4);  /* USART1 clock enable */
    } else if (instance == HAL_UART_2) {
        RCC_APB1ENR |= (1U << 17); /* USART2 clock enable */
    } else if (instance == HAL_UART_3) {
        RCC_APB1ENR |= (1U << 18); /* USART3 clock enable */
    }
    
    /* Disable UART */
    uart->CR1 &= ~USART_CR1_UE;
    
    /* Configure baud rate (simplified calculation for 72MHz APB clock) */
    /* BRR = APB_Clock / baudrate */
    uint32_t apb_clock = (instance == HAL_UART_1) ? MCU_APB2_CLOCK_HZ : MCU_APB1_CLOCK_HZ;
    uart->BRR = apb_clock / baudrate;
    
    /* Configure word length */
    if (wordlength == HAL_UART_WORDLENGTH_9B) {
        uart->CR1 |= USART_CR1_M;
    } else {
        uart->CR1 &= ~USART_CR1_M;
    }
    
    /* Configure parity */
    if (parity != HAL_UART_PARITY_NONE) {
        uart->CR1 |= USART_CR1_PCE;
        if (parity == HAL_UART_PARITY_ODD) {
            uart->CR1 |= USART_CR1_PS;
        } else {
            uart->CR1 &= ~USART_CR1_PS;
        }
    } else {
        uart->CR1 &= ~USART_CR1_PCE;
    }
    
    /* Configure stop bits */
    uart->CR2 &= ~USART_CR2_STOP;
    if (stopbits == HAL_UART_STOPBITS_2) {
        uart->CR2 |= (2U << 12);  /* 2 stop bits */
    }
    
    /* Enable TX and RX */
    uart->CR1 |= USART_CR1_TE | USART_CR1_RE;
    
    /* Enable UART */
    uart->CR1 |= USART_CR1_UE;
    
    s_uart_busy[instance] = false;
    return 0;
    
#elif defined(MCU_ESP32)
    /* ESP32 UART initialization */
    if (instance >= HAL_UART_MAX) {
        return -1;
    }
    
    uart_config_t uart_config = {
        .baud_rate = baudrate,
        .data_bits = (wordlength == HAL_UART_WORDLENGTH_8B) ? 
                     UART_DATA_8_BITS : UART_DATA_8_BITS,
        .parity = (parity == HAL_UART_PARITY_NONE) ? UART_PARITY_DISABLE :
                  (parity == HAL_UART_PARITY_EVEN) ? UART_PARITY_EVEN : 
                  UART_PARITY_ODD,
        .stop_bits = (stopbits == HAL_UART_STOPBITS_1) ? 
                     UART_STOP_BITS_1 : UART_STOP_BITS_2,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_APB,
    };
    
    if (uart_param_config((uart_port_t)instance, &uart_config) != ESP_OK) {
        return -1;
    }
    
    /* Install UART driver */
    if (uart_driver_install((uart_port_t)instance, 256, 256, 0, NULL, 0) != ESP_OK) {
        return -1;
    }
    
    s_uart_busy[instance] = false;
    return 0;
    
#else
    /* Generic/Mock implementation */
    if (instance >= HAL_UART_MAX) {
        return -1;
    }
    
    (void)baudrate;
    (void)wordlength;
    (void)stopbits;
    (void)parity;
    
    s_uart_busy[instance] = false;
    return 0;
#endif
}

int MCU_UART_Transmit(HAL_UART_Instance_t instance,
                      const uint8_t* pData,
                      uint16_t size,
                      uint32_t timeout)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32 UART transmission */
    USART_TypeDef* uart = MCU_UART_GetInstance(instance);
    if (uart == NULL || pData == NULL) {
        return -1;
    }
    
    s_uart_busy[instance] = true;
    uint32_t start_tick = MCU_UART_GetTickCount();
    
    for (uint16_t i = 0; i < size; i++) {
        /* Wait for TXE (Transmit Data Register Empty) */
        while (!(uart->SR & USART_SR_TXE)) {
            if ((MCU_UART_GetTickCount() - start_tick) > timeout) {
                s_uart_busy[instance] = false;
                return 0;  /* Timeout */
            }
        }
        
        /* Write data to DR */
        uart->DR = pData[i];
    }
    
    /* Wait for TC (Transmission Complete) */
    while (!(uart->SR & USART_SR_TC)) {
        if ((MCU_UART_GetTickCount() - start_tick) > timeout) {
            s_uart_busy[instance] = false;
            return size;  /* Partial transmission */
        }
    }
    
    s_uart_busy[instance] = false;
    return size;
    
#elif defined(MCU_ESP32)
    /* ESP32 UART transmission */
    if (instance >= HAL_UART_MAX || pData == NULL) {
        return -1;
    }
    
    s_uart_busy[instance] = true;
    
    int written = uart_write_bytes((uart_port_t)instance, 
                                    (const char*)pData, 
                                    size);
    
    /* Wait for transmission complete */
    uart_wait_tx_done((uart_port_t)instance, timeout / portTICK_PERIOD_MS);
    
    s_uart_busy[instance] = false;
    return (written > 0) ? written : -1;
    
#else
    /* Generic/Mock implementation */
    if (instance >= HAL_UART_MAX || pData == NULL) {
        return -1;
    }
    
    s_uart_busy[instance] = true;
    (void)timeout;
    s_uart_busy[instance] = false;
    return size;
#endif
}

int MCU_UART_Receive(HAL_UART_Instance_t instance,
                     uint8_t* pData,
                     uint16_t size,
                     uint32_t timeout)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32 UART reception */
    USART_TypeDef* uart = MCU_UART_GetInstance(instance);
    if (uart == NULL || pData == NULL) {
        return -1;
    }
    
    s_uart_busy[instance] = true;
    uint32_t start_tick = MCU_UART_GetTickCount();
    
    for (uint16_t i = 0; i < size; i++) {
        /* Wait for RXNE (Read Data Register Not Empty) */
        while (!(uart->SR & USART_SR_RXNE)) {
            if ((MCU_UART_GetTickCount() - start_tick) > timeout) {
                s_uart_busy[instance] = false;
                return i;  /* Return number of bytes received */
            }
        }
        
        /* Read data from DR */
        pData[i] = (uint8_t)(uart->DR & 0xFF);
    }
    
    s_uart_busy[instance] = false;
    return size;
    
#elif defined(MCU_ESP32)
    /* ESP32 UART reception */
    if (instance >= HAL_UART_MAX || pData == NULL) {
        return -1;
    }
    
    s_uart_busy[instance] = true;
    
    int read = uart_read_bytes((uart_port_t)instance, 
                               pData, 
                               size, 
                               timeout / portTICK_PERIOD_MS);
    
    s_uart_busy[instance] = false;
    return (read >= 0) ? read : -1;
    
#else
    /* Generic/Mock implementation */
    if (instance >= HAL_UART_MAX || pData == NULL) {
        return -1;
    }
    
    s_uart_busy[instance] = true;
    (void)timeout;
    s_uart_busy[instance] = false;
    return size;
#endif
}

bool MCU_UART_IsBusy(HAL_UART_Instance_t instance)
{
    if (instance >= HAL_UART_MAX) {
        return false;
    }
    
    return s_uart_busy[instance];
}

void MCU_UART_DeInit(HAL_UART_Instance_t instance)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32 UART de-initialization */
    USART_TypeDef* uart = MCU_UART_GetInstance(instance);
    if (uart != NULL) {
        /* Disable UART */
        uart->CR1 &= ~USART_CR1_UE;
        
        /* Disable clock */
        if (instance == HAL_UART_1) {
            RCC_APB2ENR &= ~(1U << 4);
        } else if (instance == HAL_UART_2) {
            RCC_APB1ENR &= ~(1U << 17);
        } else if (instance == HAL_UART_3) {
            RCC_APB1ENR &= ~(1U << 18);
        }
    }
    
#elif defined(MCU_ESP32)
    /* ESP32 UART de-initialization */
    if (instance < HAL_UART_MAX) {
        uart_driver_delete((uart_port_t)instance);
    }
    
#else
    /* Generic/Mock implementation */
    (void)instance;
#endif
    
    if (instance < HAL_UART_MAX) {
        s_uart_busy[instance] = false;
    }
}

/*============================================================================*/
/* PRIVATE FUNCTIONS                                                          */
/*============================================================================*/

#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
static USART_TypeDef* MCU_UART_GetInstance(HAL_UART_Instance_t instance)
{
    switch (instance) {
        case HAL_UART_1: return USART1;
        case HAL_UART_2: return USART2;
        case HAL_UART_3: return USART3;
        default: return NULL;
    }
}

static uint32_t MCU_UART_GetTickCount(void)
{
    /* Simple tick counter - in real implementation, use SysTick */
    static volatile uint32_t s_tick = 0;
    return s_tick++;
}
#endif

