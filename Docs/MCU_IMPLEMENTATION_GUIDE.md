# MCU Implementation Guide

## Tổng Quan

Document này hướng dẫn cách sử dụng MCU drivers đã được implement cho **STM32** và **ESP32**.

## MCU Được Hỗ Trợ

### 1. STM32 Family
- ✅ STM32F4 series
- ✅ STM32H7 series
- 🔄 Có thể mở rộng cho các dòng khác

### 2. ESP32
- ✅ ESP32 (với ESP-IDF)
- ✅ ESP32-S2/S3/C3 (cần điều chỉnh nhỏ)

### 3. Generic
- ✅ Mock implementation (cho simulation/testing)

## Cách Chọn MCU

### Bước 1: Cấu Hình MCU

Edit file `Config/mcu_config.h`:

```c
/* Uncomment MCU bạn đang sử dụng */

/* Cho STM32F4 */
#define MCU_STM32F4

/* Hoặc cho STM32H7 */
// #define MCU_STM32H7

/* Hoặc cho ESP32 */
// #define MCU_ESP32

/* Hoặc generic (mock) */
// #define MCU_GENERIC
```

### Bước 2: Cấu Hình Clock

```c
/* Cho STM32F4 @ 72MHz */
#define MCU_SYSTEM_CLOCK_HZ     72000000UL
#define MCU_AHB_CLOCK_HZ        72000000UL
#define MCU_APB1_CLOCK_HZ       36000000UL
#define MCU_APB2_CLOCK_HZ       72000000UL

/* Cho STM32H7 @ 480MHz */
#define MCU_SYSTEM_CLOCK_HZ     480000000UL
#define MCU_AHB_CLOCK_HZ        240000000UL
#define MCU_APB1_CLOCK_HZ       120000000UL
#define MCU_APB2_CLOCK_HZ       120000000UL

/* Cho ESP32 @ 240MHz */
#define MCU_SYSTEM_CLOCK_HZ     240000000UL
```

## Chi Tiết Implementation

### GPIO Driver

#### STM32 Implementation
```c
/* Sử dụng GPIO registers trực tiếp */
- GPIOA->MODER   : Mode register
- GPIOA->ODR     : Output data register
- GPIOA->IDR     : Input data register
- GPIOA->BSRR    : Bit set/reset (atomic)

/* Features */
- ✅ Atomic set/reset (BSRR register)
- ✅ Configurable pull-up/pull-down
- ✅ Configurable output speed
- ✅ Clock enable/disable
```

#### ESP32 Implementation
```c
/* Sử dụng ESP-IDF GPIO driver */
- gpio_config()      : Configure GPIO
- gpio_set_level()   : Set pin state
- gpio_get_level()   : Get pin state

/* Features */
- ✅ Pull-up/pull-down support
- ✅ Interrupt support (ready)
- ✅ GPIO matrix (flexible pin mapping)
```

### UART Driver

#### STM32 Implementation
```c
/* Sử dụng USART registers */
- USART->SR      : Status register
- USART->DR      : Data register
- USART->BRR     : Baud rate register
- USART->CR1/2/3 : Control registers

/* Features */
- ✅ Configurable baud rate
- ✅ Parity support (even/odd/none)
- ✅ Stop bits (1/2)
- ✅ Word length (8/9 bits)
- ✅ Timeout handling
```

#### ESP32 Implementation
```c
/* Sử dụng ESP-IDF UART driver */
- uart_param_config()    : Configure UART
- uart_driver_install()  : Install driver
- uart_write_bytes()     : Transmit
- uart_read_bytes()      : Receive

/* Features */
- ✅ Hardware FIFO
- ✅ DMA support
- ✅ Flow control
- ✅ Built-in timeout
```

### Timer Driver

#### STM32 Implementation
```c
/* Sử dụng TIM registers */
- TIM->CR1       : Control register
- TIM->CNT       : Counter register
- TIM->PSC       : Prescaler
- TIM->ARR       : Auto-reload register

/* Features */
- ✅ Configurable period (microseconds)
- ✅ Interrupt mode support
- ✅ Counter access
- ✅ Delay functions (us/ms)
```

#### ESP32 Implementation
```c
/* Sử dụng ESP-IDF GP Timer */
- gptimer_new_timer()    : Create timer
- gptimer_start()        : Start timer
- gptimer_stop()         : Stop timer

/* Features */
- ✅ High-resolution timer
- ✅ Alarm support
- ✅ Auto-reload
- ✅ FreeRTOS delay functions
```

## Build Configuration

### Cho STM32

#### Using GCC ARM
```makefile
# Makefile
CC = arm-none-eabi-gcc
CFLAGS += -mcpu=cortex-m4 -mthumb
CFLAGS += -DMCU_STM32F4
CFLAGS += -DSTM32F407xx  # Or your specific MCU

# Link với STM32 startup code
LDFLAGS += -T stm32f4xx.ld
```

#### Using STM32CubeMX
1. Generate project từ CubeMX
2. Copy `Drivers/HAL` và `Drivers/MCU` vào project
3. Add include paths
4. Define `MCU_STM32F4` trong project settings

### Cho ESP32

#### Using ESP-IDF
```cmake
# CMakeLists.txt
idf_component_register(
    SRCS 
        "Drivers/HAL/src/hal_gpio.c"
        "Drivers/HAL/src/hal_uart.c"
        "Drivers/MCU/src/mcu_gpio.c"
        "Drivers/MCU/src/mcu_uart.c"
    INCLUDE_DIRS 
        "Drivers/HAL/inc"
        "Drivers/MCU/inc"
        "Config"
    REQUIRES driver
)

target_compile_definitions(${COMPONENT_LIB} PRIVATE MCU_ESP32)
```

## Pin Mapping

### STM32 Example
```c
/* BSP Configuration */
#define BSP_LED1_PORT       HAL_GPIO_PORT_A
#define BSP_LED1_PIN        HAL_GPIO_PIN_5    /* PA5 */

#define BSP_BUTTON1_PORT    HAL_GPIO_PORT_C
#define BSP_BUTTON1_PIN     HAL_GPIO_PIN_13   /* PC13 */

/* UART pins (PA9=TX, PA10=RX for USART1) */
```

### ESP32 Example
```c
/* BSP Configuration */
#define BSP_LED1_PORT       HAL_GPIO_PORT_A  /* Don't care for ESP32 */
#define BSP_LED1_PIN        HAL_GPIO_PIN_2   /* GPIO2 */

#define BSP_BUTTON1_PORT    HAL_GPIO_PORT_A  
#define BSP_BUTTON1_PIN     HAL_GPIO_PIN_0   /* GPIO0 (BOOT button) */

/* UART pins (GPIO1=TX, GPIO3=RX for UART0) */
```

## Conditional Compilation

Code sử dụng conditional compilation để hỗ trợ nhiều MCU:

```c
#if defined(MCU_STM32F4) || defined(MCU_STM32H7)
    /* STM32 specific code */
    GPIOA->BSRR = pin;
    
#elif defined(MCU_ESP32)
    /* ESP32 specific code */
    gpio_set_level(pin_num, 1);
    
#else
    /* Generic/Mock code */
    mock_gpio_set(port, pin);
#endif
```

## Ví Dụ Sử Dụng

### Example 1: GPIO Blink (Any MCU)

```c
#include "hal_gpio.h"

int main(void) {
    /* Initialize GPIO - works on any MCU */
    HAL_GPIO_Init(HAL_GPIO_PORT_A);
    
    HAL_GPIO_Config_t config = {
        .Pin = HAL_GPIO_PIN_5,
        .Mode = HAL_GPIO_MODE_OUTPUT,
        .Pull = HAL_GPIO_PULL_NONE,
        .Speed = HAL_GPIO_SPEED_LOW
    };
    HAL_GPIO_ConfigPin(HAL_GPIO_PORT_A, &config);
    
    /* Blink */
    while (1) {
        HAL_GPIO_TogglePin(HAL_GPIO_PORT_A, HAL_GPIO_PIN_5);
        HAL_TIMER_DelayMs(500);
    }
}
```

### Example 2: UART Print (Any MCU)

```c
#include "hal_uart.h"

int main(void) {
    /* Initialize UART - works on any MCU */
    HAL_UART_Config_t config = {
        .BaudRate = HAL_UART_BAUD_115200,
        .WordLength = HAL_UART_WORDLENGTH_8B,
        .StopBits = HAL_UART_STOPBITS_1,
        .Parity = HAL_UART_PARITY_NONE
    };
    HAL_UART_Init(HAL_UART_1, &config);
    
    /* Send message */
    HAL_UART_TransmitString(HAL_UART_1, "Hello from HAL!\r\n");
    
    while (1) {
        /* Your code */
    }
}
```

## Debugging

### STM32 Debugging

```bash
# Using ST-Link
st-util

# GDB
arm-none-eabi-gdb firmware.elf
(gdb) target extended-remote :4242
(gdb) load
(gdb) break main
(gdb) continue
```

### ESP32 Debugging

```bash
# Using ESP-IDF monitor
idf.py monitor

# GDB
idf.py openocd
xtensa-esp32-elf-gdb firmware.elf
(gdb) target remote :3333
```

## Performance Considerations

### STM32
- **Clock Speed**: 72MHz (F4) to 480MHz (H7)
- **GPIO Speed**: Configure via OSPEEDR register
- **UART**: Hardware FIFO, DMA recommended for high speed
- **Timer**: 16-bit or 32-bit counters

### ESP32
- **Clock Speed**: 240MHz (dual core)
- **GPIO**: Software controlled, ~2MHz max toggle
- **UART**: Hardware FIFO, good for high speeds
- **Timer**: 64-bit high-resolution timers

## Known Limitations

### STM32
- ⚠️ Requires startup code và linker script
- ⚠️ Clock configuration cần init trước
- ⚠️ Interrupt handlers cần implement

### ESP32
- ⚠️ Requires ESP-IDF framework
- ⚠️ FreeRTOS is mandatory
- ⚠️ GPIO toggling slower than STM32

## Migration Guide

### From Mock to Real MCU

1. **Define MCU**: Uncomment MCU define trong `mcu_config.h`
2. **Configure Clock**: Set correct clock frequencies
3. **Add Startup Code**: STM32 cần startup.s và system_stm32xxx.c
4. **Configure Linker**: Set correct memory regions
5. **Test GPIO**: Start với simple LED blink
6. **Test UART**: Verify serial output
7. **Test Timers**: Check timing accuracy

## Troubleshooting

### Issue: GPIO Not Working
**STM32**: Check if GPIO clock enabled  
**ESP32**: Verify GPIO is not used by flash/PSRAM

### Issue: UART No Output
**STM32**: Check baud rate calculation, TX pin config  
**ESP32**: Verify UART pins are correct

### Issue: Timer Inaccurate
**STM32**: Check PSC và ARR calculation  
**ESP32**: Verify resolution_hz setting

## Next Steps

1. ✅ GPIO, UART, Timer implemented
2. 🔄 TODO: Add SPI driver
3. 🔄 TODO: Add I2C driver
4. 🔄 TODO: Add ADC driver
5. 🔄 TODO: Add PWM support
6. 🔄 TODO: Add interrupt support
7. 🔄 TODO: Add DMA support

## References

- [STM32F4 Reference Manual](https://www.st.com/resource/en/reference_manual/dm00031020.pdf)
- [ESP32 Technical Reference](https://www.espressif.com/sites/default/files/documentation/esp32_technical_reference_manual_en.pdf)
- [HAL Architecture Documentation](ARCHITECTURE.md)
- [Porting Guide](PORTING_GUIDE.md)

