# Hướng Dẫn Porting Firmware

## Mục Đích

Document này hướng dẫn cách port firmware này sang:
1. MCU khác (ví dụ: STM32F4 → STM32H7, hoặc STM32 → ESP32)
2. Board khác (cùng MCU nhưng pin khác nhau)

## Porting Sang MCU Khác

### Bước 1: Chuẩn Bị

1. **Đọc datasheet của MCU mới**:
   - Memory map
   - Peripheral registers
   - Clock configuration
   - Interrupt vectors

2. **Xác định các peripheral tương đương**:
   - GPIO → GPIOx
   - UART → USART/UART
   - Timer → TIMx
   - etc.

### Bước 2: Cập Nhật MCU Configuration

**File**: `Config/mcu_config.h`

```c
/* Thay đổi MCU selection */
// #define MCU_STM32F4       /* Old */
#define MCU_STM32H7          /* New */

/* Cập nhật clock frequencies */
#define MCU_SYSTEM_CLOCK_HZ     480000000UL  /* 480 MHz for H7 */
#define MCU_AHB_CLOCK_HZ        240000000UL
#define MCU_APB1_CLOCK_HZ       120000000UL
#define MCU_APB2_CLOCK_HZ       120000000UL

/* Cập nhật memory sizes */
#define MCU_FLASH_SIZE          (2048 * 1024)    /* 2 MB */
#define MCU_RAM_SIZE            (1024 * 1024)    /* 1 MB */
```

### Bước 3: Implement MCU-Specific Drivers

Viết lại các file trong `Drivers/MCU/src/`:

#### 3.1 GPIO Driver (`mcu_gpio.c`)

**Ví dụ cho STM32**:

```c
void MCU_GPIO_EnableClock(HAL_GPIO_Port_t port)
{
    /* STM32F4 */
    #ifdef MCU_STM32F4
    RCC->AHB1ENR |= (1 << port);
    #endif
    
    /* STM32H7 */
    #ifdef MCU_STM32H7
    RCC->AHB4ENR |= (1 << port);
    #endif
}

void MCU_GPIO_SetPin(HAL_GPIO_Port_t port, uint16_t pin)
{
    GPIO_TypeDef* gpio_base = (GPIO_TypeDef*)(GPIOA_BASE + (port * 0x400));
    gpio_base->BSRR = pin;  /* Atomic set */
}
```

**Ví dụ cho ESP32**:

```c
void MCU_GPIO_SetPin(HAL_GPIO_Port_t port, uint16_t pin)
{
    (void)port;  /* ESP32 doesn't have ports */
    gpio_set_level(pin, 1);
}
```

#### 3.2 UART Driver (`mcu_uart.c`)

**STM32**:
```c
int MCU_UART_Init(HAL_UART_Instance_t instance, ...)
{
    USART_TypeDef* uart = (instance == HAL_UART_1) ? USART1 : USART2;
    
    /* Enable clock */
    if (instance == HAL_UART_1) {
        RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    }
    
    /* Configure baud rate */
    uart->BRR = calculate_brr(baudrate);
    
    /* Enable TX and RX */
    uart->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
    
    return 0;
}
```

**ESP32**:
```c
int MCU_UART_Init(HAL_UART_Instance_t instance, ...)
{
    uart_config_t uart_config = {
        .baud_rate = baudrate,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };
    
    uart_param_config(instance, &uart_config);
    uart_driver_install(instance, 256, 256, 0, NULL, 0);
    
    return 0;
}
```

#### 3.3 Timer Driver (`mcu_timer.c`)

Implement tương tự cho Timer peripheral.

### Bước 4: Cập Nhật Startup Code

1. **Startup Assembly File**: 
   - Copy từ MCU vendor (STM32CubeMX, ESP-IDF, etc.)
   - File: `startup_<mcu>.s`

2. **Linker Script**:
   - Cập nhật memory regions
   - File: `linker_script.ld`

```ld
MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 2048K
  RAM (rwx)   : ORIGIN = 0x20000000, LENGTH = 1024K
}
```

3. **System Init**:
   - Clock configuration
   - PLL setup
   - Flash latency

### Bước 5: Cập Nhật Build System

**Makefile hoặc CMakeLists.txt**:

```makefile
# MCU-specific flags
ifeq ($(MCU),STM32H7)
    CFLAGS += -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16
    LDFLAGS += -T linker_stm32h7.ld
endif

ifeq ($(MCU),ESP32)
    CFLAGS += -DESP32
    # Include ESP-IDF build system
endif
```

### Bước 6: Testing

1. **Unit Tests**: Test từng MCU driver
2. **HAL Verification**: Verify HAL vẫn hoạt động
3. **Integration Tests**: Test toàn bộ system

### Checklist Porting MCU

- [ ] Đọc datasheet MCU mới
- [ ] Cập nhật `mcu_config.h`
- [ ] Implement `mcu_gpio.c`
- [ ] Implement `mcu_uart.c`
- [ ] Implement `mcu_timer.c`
- [ ] Implement các peripheral khác (SPI, I2C, ADC, etc.)
- [ ] Cập nhật startup code
- [ ] Cập nhật linker script
- [ ] Cập nhật build system
- [ ] Test từng driver
- [ ] Integration testing
- [ ] Performance verification

## Porting Sang Board Khác (Cùng MCU)

Đơn giản hơn nhiều! Chỉ cần thay đổi BSP configuration.

### Bước 1: Cập Nhật BSP Configuration

**File**: `BSP/inc/bsp_config.h`

```c
/* Old Board */
#define BSP_LED1_PORT       HAL_GPIO_PORT_A
#define BSP_LED1_PIN        HAL_GPIO_PIN_5

/* New Board */
#define BSP_LED1_PORT       HAL_GPIO_PORT_B
#define BSP_LED1_PIN        HAL_GPIO_PIN_7

/* Button configuration */
#define BSP_BUTTON1_PORT    HAL_GPIO_PORT_C
#define BSP_BUTTON1_PIN     HAL_GPIO_PIN_13  /* Change if different */

/* UART pins (if using software mapping) */
#define BSP_UART1_TX_PORT   HAL_GPIO_PORT_A
#define BSP_UART1_TX_PIN    HAL_GPIO_PIN_9
#define BSP_UART1_RX_PORT   HAL_GPIO_PORT_A
#define BSP_UART1_RX_PIN    HAL_GPIO_PIN_10
```

### Bước 2: Cập Nhật Board Name

```c
#define BSP_BOARD_NAME      "New Custom Board v2.0"
#define BSP_BOARD_VERSION   "v2.0"
```

### Bước 3: Test

- [ ] Verify LED hoạt động
- [ ] Verify Button hoạt động
- [ ] Verify UART communication
- [ ] Verify các peripheral khác

## Multi-MCU Support Strategy

### Option 1: Conditional Compilation

```c
#ifdef MCU_STM32F4
    // STM32F4 implementation
#elif defined(MCU_STM32H7)
    // STM32H7 implementation
#elif defined(MCU_ESP32)
    // ESP32 implementation
#endif
```

**Ưu điểm**: Tất cả code trong một file  
**Nhược điểm**: Code phức tạp, khó maintain

### Option 2: Separate Files

```
Drivers/MCU/
├── stm32f4/
│   ├── mcu_gpio_stm32f4.c
│   └── mcu_uart_stm32f4.c
├── stm32h7/
│   ├── mcu_gpio_stm32h7.c
│   └── mcu_uart_stm32h7.c
└── esp32/
    ├── mcu_gpio_esp32.c
    └── mcu_uart_esp32.c
```

**Ưu điểm**: Clean, dễ maintain  
**Nhược điểm**: Nhiều file hơn

Chọn file build dựa vào Makefile:

```makefile
ifeq ($(MCU_FAMILY),STM32F4)
    MCU_SRC = $(wildcard Drivers/MCU/stm32f4/*.c)
endif
```

## Common Pitfalls (Lỗi Thường Gặp)

### 1. Endianness
- STM32: Little-endian
- Some DSPs: Big-endian
- **Solution**: Use portable types, avoid type punning

### 2. Register Sizes
- 8-bit MCU: 8-bit registers
- 32-bit MCU: 32-bit registers
- **Solution**: Use `uint32_t`, `uint16_t` correctly

### 3. Clock Frequencies
- Different MCUs have different max frequencies
- **Solution**: Always calculate delays/timings from clock config

### 4. Interrupt Vectors
- Different MCUs have different interrupt numbers
- **Solution**: Use HAL abstraction for interrupts

### 5. Memory Alignment
- ARM Cortex-M: May require aligned access
- **Solution**: Use `__attribute__((aligned(4)))`

## Testing Strategy

### 1. Unit Tests
Test mỗi MCU driver function:
```c
void test_gpio_set_pin(void) {
    MCU_GPIO_SetPin(HAL_GPIO_PORT_A, HAL_GPIO_PIN_5);
    assert(GPIO_PIN_IS_SET(GPIOA, 5));
}
```

### 2. HAL Verification Tests
Verify HAL vẫn hoạt động sau khi port:
```c
void test_hal_gpio_write(void) {
    HAL_GPIO_WritePin(HAL_GPIO_PORT_A, HAL_GPIO_PIN_5, HAL_GPIO_PIN_SET);
    // Verify using multimeter or logic analyzer
}
```

### 3. Integration Tests
Test toàn bộ application trên MCU mới.

## Performance Considerations

### CPU Speed
- Fast MCU (400MHz): Có thể tối ưu cho performance
- Slow MCU (16MHz): Cần tối ưu cho size

### Memory
- Large RAM: Có thể dùng buffers lớn
- Small RAM: Cần optimize memory usage

### Power
- Battery-powered: Enable sleep modes
- Always-on: Optimize for performance

## Documentation

Sau khi port xong, cập nhật:

1. **README.md**: MCU mới được support
2. **CHANGELOG.md**: Ghi lại changes
3. **Build instructions**: Update build commands
4. **Pin mapping**: Document pin connections

## Kết Luận

Với kiến trúc layered architecture tốt:
- Porting sang MCU mới chỉ cần thay đổi MCU Driver layer
- Porting sang board mới chỉ cần thay đổi BSP config
- HAL, Middleware và Application layer không cần thay đổi

**Thời gian porting ước tính**:
- Board khác (cùng MCU): 1-2 giờ
- MCU khác (cùng family): 1-2 ngày
- MCU khác (khác family): 3-7 ngày
- MCU khác (khác architecture): 1-2 tuần

So với viết lại toàn bộ từ đầu (4-8 tuần), đây là tiết kiệm rất lớn!

