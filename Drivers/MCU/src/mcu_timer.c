/**
 * @file    mcu_timer.c
 * @brief   MCU-specific Timer driver - Implementation
 * @author  DevbriX
 * @date    2026-01-07
 * 
 * @description
 * Timer driver implementation cho STM32 và ESP32.
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "mcu_timer.h"
#include "mcu_config.h"

#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32 Timer Registers */
    #define TIM1_BASE       0x40010000UL
    #define TIM2_BASE       0x40000000UL
    #define TIM3_BASE       0x40000400UL
    
    typedef struct {
        volatile uint32_t CR1;      /* Control register 1 */
        volatile uint32_t CR2;      /* Control register 2 */
        volatile uint32_t SMCR;     /* Slave mode control register */
        volatile uint32_t DIER;     /* DMA/interrupt enable register */
        volatile uint32_t SR;       /* Status register */
        volatile uint32_t EGR;      /* Event generation register */
        volatile uint32_t CCMR1;    /* Capture/compare mode register 1 */
        volatile uint32_t CCMR2;    /* Capture/compare mode register 2 */
        volatile uint32_t CCER;     /* Capture/compare enable register */
        volatile uint32_t CNT;      /* Counter */
        volatile uint32_t PSC;      /* Prescaler */
        volatile uint32_t ARR;      /* Auto-reload register */
        volatile uint32_t RCR;      /* Repetition counter register */
        volatile uint32_t CCR1;     /* Capture/compare register 1 */
        volatile uint32_t CCR2;     /* Capture/compare register 2 */
        volatile uint32_t CCR3;     /* Capture/compare register 3 */
        volatile uint32_t CCR4;     /* Capture/compare register 4 */
    } TIM_TypeDef;
    
    #define TIM1    ((TIM_TypeDef*)TIM1_BASE)
    #define TIM2    ((TIM_TypeDef*)TIM2_BASE)
    #define TIM3    ((TIM_TypeDef*)TIM3_BASE)
    
    /* TIM_CR1 flags */
    #define TIM_CR1_CEN     (1U << 0)   /* Counter enable */
    
    /* TIM_DIER flags */
    #define TIM_DIER_UIE    (1U << 0)   /* Update interrupt enable */
    
    /* TIM_SR flags */
    #define TIM_SR_UIF      (1U << 0)   /* Update interrupt flag */
    
    #define RCC_APB2ENR     (*(volatile uint32_t*)(0x40023800UL + 0x44))
    #define RCC_APB1ENR     (*(volatile uint32_t*)(0x40023800UL + 0x40))
    
#elif defined(MCU_ESP32)
    #include "driver/gptimer.h"
    #include "freertos/FreeRTOS.h"
    #include "freertos/task.h"
    
    static gptimer_handle_t s_gptimer_handles[HAL_TIMER_MAX] = {NULL};
    
#else
    /* Generic/Mock */
#endif

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static volatile uint32_t s_timer_count[HAL_TIMER_MAX] = {0};
static MCU_TIMER_IRQCallback_t s_irq_callbacks[HAL_TIMER_MAX] = {NULL};

/*============================================================================*/
/* PRIVATE FUNCTION PROTOTYPES                                                */
/*============================================================================*/
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
static TIM_TypeDef* MCU_TIMER_GetInstance(HAL_TIMER_Instance_t instance);
#endif

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

int MCU_TIMER_Init(HAL_TIMER_Instance_t instance, 
                   uint32_t period,
                   HAL_TIMER_Mode_t mode)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32 Timer initialization */
    TIM_TypeDef* tim = MCU_TIMER_GetInstance(instance);
    if (tim == NULL) {
        return -1;
    }
    
    /* Enable timer clock */
    if (instance == HAL_TIMER_1) {
        RCC_APB2ENR |= (1U << 0);  /* TIM1 clock enable */
    } else if (instance == HAL_TIMER_2) {
        RCC_APB1ENR |= (1U << 0);  /* TIM2 clock enable */
    } else if (instance == HAL_TIMER_3) {
        RCC_APB1ENR |= (1U << 1);  /* TIM3 clock enable */
    }
    
    /* Disable timer */
    tim->CR1 &= ~TIM_CR1_CEN;
    
    /* Calculate prescaler and auto-reload values */
    /* For simplicity: PSC = 72-1 (1MHz counter), ARR = period */
    uint32_t apb_clock = (instance == HAL_TIMER_1) ? MCU_APB2_CLOCK_HZ : MCU_APB1_CLOCK_HZ;
    uint32_t prescaler = (apb_clock / 1000000) - 1;  /* 1 MHz counter frequency */
    uint32_t arr_value = period;  /* Period in microseconds */
    
    tim->PSC = prescaler;
    tim->ARR = arr_value;
    tim->CNT = 0;
    
    /* Enable update interrupt if in interrupt mode */
    if (mode == HAL_TIMER_MODE_INTERRUPT) {
        tim->DIER |= TIM_DIER_UIE;
        /* TODO: Enable NVIC interrupt */
    } else {
        tim->DIER &= ~TIM_DIER_UIE;
    }
    
    s_timer_count[instance] = 0;
    return 0;
    
#elif defined(MCU_ESP32)
    /* ESP32 Timer initialization */
    if (instance >= HAL_TIMER_MAX) {
        return -1;
    }
    
    gptimer_config_t timer_config = {
        .clk_src = GPTIMER_CLK_SRC_DEFAULT,
        .direction = GPTIMER_COUNT_UP,
        .resolution_hz = 1000000,  /* 1 MHz, 1 tick = 1 us */
    };
    
    if (gptimer_new_timer(&timer_config, &s_gptimer_handles[instance]) != ESP_OK) {
        return -1;
    }
    
    gptimer_alarm_config_t alarm_config = {
        .reload_count = 0,
        .alarm_count = period,
        .flags.auto_reload_on_alarm = true,
    };
    
    if (gptimer_set_alarm_action(s_gptimer_handles[instance], &alarm_config) != ESP_OK) {
        return -1;
    }
    
    if (mode == HAL_TIMER_MODE_INTERRUPT) {
        /* TODO: Register interrupt callback */
    }
    
    s_timer_count[instance] = 0;
    return 0;
    
#else
    /* Generic/Mock implementation */
    if (instance >= HAL_TIMER_MAX) {
        return -1;
    }
    
    (void)period;
    (void)mode;
    
    s_timer_count[instance] = 0;
    return 0;
#endif
}

void MCU_TIMER_Start(HAL_TIMER_Instance_t instance)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Enable timer counter */
    TIM_TypeDef* tim = MCU_TIMER_GetInstance(instance);
    if (tim != NULL) {
        tim->CR1 |= TIM_CR1_CEN;
    }
    
#elif defined(MCU_ESP32)
    /* ESP32: Start timer */
    if (instance < HAL_TIMER_MAX && s_gptimer_handles[instance] != NULL) {
        gptimer_enable(s_gptimer_handles[instance]);
        gptimer_start(s_gptimer_handles[instance]);
    }
    
#else
    /* Generic/Mock implementation */
    (void)instance;
#endif
}

void MCU_TIMER_Stop(HAL_TIMER_Instance_t instance)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Disable timer counter */
    TIM_TypeDef* tim = MCU_TIMER_GetInstance(instance);
    if (tim != NULL) {
        tim->CR1 &= ~TIM_CR1_CEN;
    }
    
#elif defined(MCU_ESP32)
    /* ESP32: Stop timer */
    if (instance < HAL_TIMER_MAX && s_gptimer_handles[instance] != NULL) {
        gptimer_stop(s_gptimer_handles[instance]);
        gptimer_disable(s_gptimer_handles[instance]);
    }
    
#else
    /* Generic/Mock implementation */
    (void)instance;
#endif
}

uint32_t MCU_TIMER_GetCount(HAL_TIMER_Instance_t instance)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Read counter register */
    TIM_TypeDef* tim = MCU_TIMER_GetInstance(instance);
    if (tim != NULL) {
        return tim->CNT;
    }
    return 0;
    
#elif defined(MCU_ESP32)
    /* ESP32: Get counter value */
    if (instance < HAL_TIMER_MAX && s_gptimer_handles[instance] != NULL) {
        uint64_t count = 0;
        gptimer_get_raw_count(s_gptimer_handles[instance], &count);
        return (uint32_t)count;
    }
    return 0;
    
#else
    /* Generic/Mock implementation */
    if (instance < HAL_TIMER_MAX) {
        return s_timer_count[instance];
    }
    return 0;
#endif
}

void MCU_TIMER_Reset(HAL_TIMER_Instance_t instance)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Reset counter register */
    TIM_TypeDef* tim = MCU_TIMER_GetInstance(instance);
    if (tim != NULL) {
        tim->CNT = 0;
    }
    
#elif defined(MCU_ESP32)
    /* ESP32: Reset counter */
    if (instance < HAL_TIMER_MAX && s_gptimer_handles[instance] != NULL) {
        gptimer_set_raw_count(s_gptimer_handles[instance], 0);
    }
    
#else
    /* Generic/Mock implementation */
    if (instance < HAL_TIMER_MAX) {
        s_timer_count[instance] = 0;
    }
#endif
}

void MCU_TIMER_RegisterCallback(HAL_TIMER_Instance_t instance,
                                MCU_TIMER_IRQCallback_t callback)
{
    if (instance < HAL_TIMER_MAX) {
        s_irq_callbacks[instance] = callback;
    }
}

void MCU_TIMER_DeInit(HAL_TIMER_Instance_t instance)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Disable timer */
    TIM_TypeDef* tim = MCU_TIMER_GetInstance(instance);
    if (tim != NULL) {
        tim->CR1 &= ~TIM_CR1_CEN;
        tim->DIER = 0;
        
        /* Disable clock */
        if (instance == HAL_TIMER_1) {
            RCC_APB2ENR &= ~(1U << 0);
        } else if (instance == HAL_TIMER_2) {
            RCC_APB1ENR &= ~(1U << 0);
        } else if (instance == HAL_TIMER_3) {
            RCC_APB1ENR &= ~(1U << 1);
        }
    }
    
#elif defined(MCU_ESP32)
    /* ESP32: Delete timer */
    if (instance < HAL_TIMER_MAX && s_gptimer_handles[instance] != NULL) {
        gptimer_disable(s_gptimer_handles[instance]);
        gptimer_del_timer(s_gptimer_handles[instance]);
        s_gptimer_handles[instance] = NULL;
    }
    
#else
    /* Generic/Mock implementation */
    (void)instance;
#endif
    
    if (instance < HAL_TIMER_MAX) {
        s_timer_count[instance] = 0;
        s_irq_callbacks[instance] = NULL;
    }
}

void MCU_TIMER_DelayMs(uint32_t ms)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Use SysTick or busy wait */
    /* Simplified busy wait implementation */
    volatile uint32_t count = ms * (MCU_SYSTEM_CLOCK_HZ / 10000);
    while (count--) {
        __asm volatile("nop");
    }
    
#elif defined(MCU_ESP32)
    /* ESP32: Use FreeRTOS delay */
    vTaskDelay(ms / portTICK_PERIOD_MS);
    
#else
    /* Generic/Mock implementation */
    volatile uint32_t count = ms * 10000;
    while (count--) {
        __asm volatile("nop");
    }
#endif
}

void MCU_TIMER_DelayUs(uint32_t us)
{
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32: Busy wait */
    volatile uint32_t count = us * (MCU_SYSTEM_CLOCK_HZ / 10000000);
    while (count--) {
        __asm volatile("nop");
    }
    
#elif defined(MCU_ESP32)
    /* ESP32: Use ets_delay_us */
    ets_delay_us(us);
    
#else
    /* Generic/Mock implementation */
    volatile uint32_t count = us * 10;
    while (count--) {
        __asm volatile("nop");
    }
#endif
}

/*============================================================================*/
/* PRIVATE FUNCTIONS                                                          */
/*============================================================================*/

#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
static TIM_TypeDef* MCU_TIMER_GetInstance(HAL_TIMER_Instance_t instance)
{
    switch (instance) {
        case HAL_TIMER_1: return TIM1;
        case HAL_TIMER_2: return TIM2;
        case HAL_TIMER_3: return TIM3;
        default: return NULL;
    }
}
#endif

