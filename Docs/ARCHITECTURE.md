# Kiến Trúc Phần Mềm Nhúng (Embedded Software Architecture)

## Tổng Quan

Dự án này được xây dựng theo mô hình **4-layer software architecture** nhằm tạo ra firmware có tính:
- **Portable**: Dễ dàng chuyển đổi giữa các MCU khác nhau
- **Reusable**: Code có thể tái sử dụng cho nhiều dự án
- **Maintainable**: Dễ bảo trì và mở rộng
- **Scalable**: Dễ dàng thêm tính năng mới

## Kiến Trúc 4-Layer

```
┌───────────────────────────────────────────────────────────┐
│                    Application Layer                      │
│  - Business logic                                         │
│  - Application-specific features                          │
│  - Task scheduling                                        │
│  Files: Application/src/*.c                               │
├───────────────────────────────────────────────────────────┤
│                    Middleware Layer                       │
│  - RTOS abstraction                                       │
│  - Protocol stacks (TCP/IP, USB, etc.)                    │
│  - File systems                                           │
│  Files: Middleware/*/                                     │
├───────────────────────────────────────────────────────────┤
│              Board Support Package (BSP)                  │
│  - External IC drivers (EEPROM, sensors, etc.)           │
│  - Board-specific configuration                           │
│  - Depends on Driver Layer                                │
│  Files: BSP/src/*.c                                       │
├───────────────────────────────────────────────────────────┤
│                    Driver Layer                           │
│  ┌─────────────────────────────────────────────────┐    │
│  │  Hardware Abstraction Layer (HAL)               │    │
│  │  - High-level peripheral APIs                   │    │
│  │  - MCU-independent interface                    │    │
│  │  Files: Drivers/HAL/src/*.c                     │    │
│  └─────────────────────────────────────────────────┘    │
│  ┌─────────────────────────────────────────────────┐    │
│  │  MCU-Specific Drivers                           │    │
│  │  - Low-level register access                    │    │
│  │  - MCU-dependent implementation                 │    │
│  │  Files: Drivers/MCU/src/*.c                     │    │
│  └─────────────────────────────────────────────────┘    │
├───────────────────────────────────────────────────────────┤
│                       Hardware                            │
│  - Microcontroller                                        │
│  - External peripherals                                   │
└───────────────────────────────────────────────────────────┘
```

## Chi Tiết Các Layer

### 1. Driver Layer (HAL + MCU Drivers)

**Chức năng**: Cung cấp trừu tượng hóa phần cứng

**Hai sub-layers**:

#### a) Hardware Abstraction Layer (HAL)
- Interface chuẩn hóa cho peripheral access
- Độc lập với MCU cụ thể
- Ví dụ: `HAL_GPIO_WritePin()`, `HAL_UART_Transmit()`

**Files**:
```
Drivers/HAL/inc/hal_gpio.h    - GPIO interface
Drivers/HAL/inc/hal_uart.h    - UART interface
Drivers/HAL/inc/hal_timer.h   - Timer interface
Drivers/HAL/src/*.c            - HAL implementations
```

#### b) MCU-Specific Drivers
- Điều khiển trực tiếp registers của MCU
- Phụ thuộc hoàn toàn vào MCU family
- Được gọi bởi HAL layer

**Files**:
```
Drivers/MCU/inc/mcu_gpio.h    - MCU GPIO registers
Drivers/MCU/inc/mcu_uart.h    - MCU UART registers
Drivers/MCU/src/*.c            - Low-level implementations
```

**Lợi ích**:
- Thay đổi MCU chỉ cần viết lại MCU-specific drivers
- HAL và các layer trên không cần thay đổi

### 2. Board Support Package (BSP) Layer

**Chức năng**: Driver cho các thành phần ngoài MCU trên board

**Bao gồm**:
- LED drivers
- Button drivers
- External sensor drivers
- External memory drivers (EEPROM, Flash)
- Display drivers (LCD, OLED)

**Files**:
```
BSP/inc/bsp_led.h         - LED driver interface
BSP/inc/bsp_button.h      - Button driver interface
BSP/inc/bsp_config.h      - Board configuration
BSP/src/*.c               - BSP implementations
```

**Đặc điểm**:
- Phụ thuộc vào HAL layer
- Board-specific, nhưng portable
- Dễ thay đổi khi chuyển board

### 3. Middleware Layer

**Chức năng**: Phần mềm trung gian giữa drivers và application

**Bao gồm**:
- RTOS abstraction (FreeRTOS, ThreadX, etc.)
- Protocol stacks (TCP/IP, USB, CAN, etc.)
- File systems (FAT, LittleFS, etc.)
- Cryptography libraries
- DSP libraries

**Files (RTOS example)**:
```
Middleware/RTOS/rtos_interface.h    - RTOS abstraction interface
Middleware/RTOS/rtos_interface.c    - RTOS wrapper implementation
```

**Lợi ích**:
- Thay đổi RTOS không ảnh hưởng application code
- Cung cấp API nhất quán

### 4. Application Layer

**Chức năng**: Business logic và application-specific code

**Bao gồm**:
- Main application loop
- Task scheduling
- State machines
- Algorithm implementation
- User interface logic

**Files**:
```
Application/inc/app_main.h            - Main application interface
Application/inc/app_led_control.h     - LED control module
Application/inc/app_button_handler.h  - Button handler module
Application/src/*.c                   - Application implementations
```

**Đặc điểm**:
- Sử dụng API từ các layer bên dưới
- Độc lập với hardware
- Có thể tái sử dụng cho nhiều sản phẩm

## Interface Design Principles

### 1. Separation of Concerns
Mỗi layer có trách nhiệm riêng biệt:
- **Driver**: Điều khiển hardware
- **BSP**: Hỗ trợ board-specific peripherals
- **Middleware**: Cung cấp services
- **Application**: Implement business logic

### 2. Information Hiding
- Chi tiết implementation được ẩn đi
- Chỉ expose interface cần thiết
- Sử dụng "black box" approach

### 3. Dependency Direction
```
Application   →   Middleware   →   BSP   →   HAL   →   MCU Drivers
                                                    →   Hardware
```
- Dependencies chỉ đi từ trên xuống dưới
- Layer trên không biết chi tiết layer dưới
- Layer dưới không phụ thuộc vào layer trên

### 4. Interface Consistency
- Naming conventions nhất quán
- Return codes chuẩn hóa
- Error handling thống nhất

## Ví Dụ Cụ Thể

### Ví dụ 1: Bật LED

**Application Layer**:
```c
App_LED_SetPattern(APP_LED_PATTERN_ON);
```

**BSP Layer**:
```c
BSP_LED_On(BSP_LED_1);  // Calls HAL
```

**HAL Layer**:
```c
HAL_GPIO_WritePin(HAL_GPIO_PORT_A, HAL_GPIO_PIN_5, HAL_GPIO_PIN_SET);
```

**MCU Driver Layer**:
```c
MCU_GPIO_SetPin(port, pin);  // Direct register access
// GPIOA->BSRR = (1 << 5);
```

### Ví dụ 2: Gửi dữ liệu UART

**Application Layer**:
```c
HAL_UART_TransmitString(HAL_UART_1, "Hello World\r\n");
```

**HAL Layer**:
```c
HAL_UART_Transmit(HAL_UART_1, data, size, timeout);
```

**MCU Driver Layer**:
```c
MCU_UART_Transmit(instance, data, size, timeout);
// For each byte: UART1->DR = data[i];
```

## Porting Strategy

### Chuyển sang MCU khác

**Chỉ cần thay đổi**:
1. `Drivers/MCU/src/*.c` - MCU-specific implementations
2. `Config/mcu_config.h` - MCU configuration

**Không cần thay đổi**:
- HAL layer
- BSP layer
- Middleware layer
- Application layer

### Chuyển sang Board khác (cùng MCU)

**Chỉ cần thay đổi**:
1. `BSP/inc/bsp_config.h` - Pin assignments
2. `BSP/src/*.c` - Board-specific drivers (nếu cần)

**Không cần thay đổi**:
- Driver layer
- Middleware layer
- Application layer

## Best Practices

### 1. Coding Standards
- Tuân theo MISRA C guidelines
- Consistent naming conventions
- Comprehensive documentation

### 2. Error Handling
- Return codes cho tất cả functions
- Status enums nhất quán
- Error propagation từ dưới lên

### 3. Resource Management
- Init/DeInit pairs
- Proper cleanup
- Resource tracking

### 4. Testing
- Unit tests cho mỗi layer
- Mock implementations
- Integration tests

## Configuration Management

### MCU Configuration
File: `Config/mcu_config.h`
- Clock settings
- Peripheral selection
- Memory configuration
- Interrupt priorities

### Board Configuration
File: `BSP/inc/bsp_config.h`
- Pin assignments
- Peripheral mapping
- Board-specific constants

### Application Configuration
File: `Config/app_config.h`
- Feature enables
- Application parameters
- Debug settings

## Build System

Makefile hỗ trợ build từng layer:
```bash
make driver      # Build Driver Layer
make bsp         # Build BSP Layer
make middleware  # Build Middleware Layer
make app         # Build Application Layer
make all         # Build everything
```

## Tài Liệu Tham Khảo

1. **Reusable Firmware Development** - Jacob Beningo
2. **MISRA C Guidelines**
3. **Embedded Software Architecture Patterns**
4. **Hardware Abstraction Layer Design Principles**

## Kết Luận

Kiến trúc 4-layer này cung cấp:
- ✅ Tính portable cao
- ✅ Code reusability tối đa
- ✅ Maintainability tốt
- ✅ Scalability dễ dàng
- ✅ Team collaboration hiệu quả
- ✅ Testing dễ dàng hơn

Đầu tư vào kiến trúc tốt sẽ tiết kiệm thời gian và chi phí trong dài hạn.

