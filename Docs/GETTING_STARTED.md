# Getting Started Guide

## Giới Thiệu

Chào mừng đến với dự án Embedded Firmware với kiến trúc phân lớp! Document này sẽ hướng dẫn bạn từng bước để bắt đầu với dự án.

## Yêu Cầu Hệ Thống

### Phần Cứng
- Development board (STM32, ESP32, Arduino, hoặc bất kỳ MCU nào)
- USB cable để programming/debugging
- (Optional) Logic analyzer
- (Optional) Oscilloscope

### Phần Mềm
- **Compiler**: GCC ARM, Keil, IAR, hoặc compiler phù hợp với MCU
- **Build System**: Make, CMake
- **Text Editor/IDE**: VS Code, Eclipse, Keil µVision, IAR Embedded Workbench
- **Git**: Version control
- **Serial Terminal**: PuTTY, Tera Term, hoặc screen

### Kiến Thức Cần Có
- C programming
- Basic embedded systems
- Basic understanding of MCU peripherals
- Command line usage

## Cài Đặt

### 1. Clone Repository

```bash
git clone https://github.com/yourusername/embedded-firmware.git
cd embedded-firmware
```

### 2. Cài Đặt Toolchain

#### Cho ARM Cortex-M (STM32, NRF, etc.)

**Linux**:
```bash
sudo apt-get install gcc-arm-none-eabi
sudo apt-get install make
```

**Windows**:
- Download ARM GCC from: https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm
- Add to PATH

**macOS**:
```bash
brew install gcc-arm-embedded
brew install make
```

#### Cho ESP32

```bash
# Install ESP-IDF
git clone --recursive https://github.com/espressif/esp-idf.git
cd esp-idf
./install.sh
```

### 3. Verify Installation

```bash
arm-none-eabi-gcc --version
make --version
```

## Cấu Hình Dự Án

### 1. Chọn MCU

Edit `Config/mcu_config.h`:

```c
/* Uncomment MCU của bạn */
#define MCU_STM32F4
// #define MCU_ESP32
// #define MCU_NRF52
```

### 2. Cấu Hình Clock

```c
#define MCU_SYSTEM_CLOCK_HZ     72000000UL  /* Adjust for your MCU */
```

### 3. Cấu Hình Board

Edit `BSP/inc/bsp_config.h`:

```c
/* LED pins */
#define BSP_LED1_PORT       HAL_GPIO_PORT_A
#define BSP_LED1_PIN        HAL_GPIO_PIN_5  /* Change to your LED pin */

/* Button pins */
#define BSP_BUTTON1_PORT    HAL_GPIO_PORT_C
#define BSP_BUTTON1_PIN     HAL_GPIO_PIN_13 /* Change to your button pin */

/* Debug UART */
#define BSP_DEBUG_UART      HAL_UART_1
```

### 4. Cấu Hình Application

Edit `Config/app_config.h`:

```c
/* Enable/disable features */
#define APP_ENABLE_LED_CONTROL      1
#define APP_ENABLE_BUTTON_HANDLER   1
#define APP_ENABLE_UART_DEBUG       1
```

## Build Dự Án

### Build Tất Cả

```bash
make all
```

Output:
```
Compiling hal_gpio.c...
Compiling hal_uart.c...
Compiling bsp_led.c...
...
Linking embedded_firmware.elf...
Size information:
   text    data     bss     dec     hex filename
  12345     256    1024   13625    353d build/embedded_firmware.elf
Build complete!
```

### Build Từng Layer

```bash
make driver      # Build Driver Layer only
make bsp         # Build BSP Layer only
make middleware  # Build Middleware Layer only
make app         # Build Application Layer only
```

### Clean

```bash
make clean
```

## Flash Firmware

### Cho STM32 (Using ST-Link)

```bash
st-flash write build/embedded_firmware.bin 0x8000000
```

Hoặc sử dụng STM32CubeProgrammer.

### Cho ESP32

```bash
esptool.py --port /dev/ttyUSB0 write_flash 0x10000 build/embedded_firmware.bin
```

### Cho Arduino

```bash
avrdude -p atmega328p -c arduino -P /dev/ttyUSB0 -U flash:w:build/embedded_firmware.hex
```

## Chạy Và Test

### 1. Kết Nối Serial Terminal

```bash
# Linux/macOS
screen /dev/ttyUSB0 115200

# Windows (PuTTY)
# Port: COM3, Baud: 115200
```

### 2. Reset Board

Bạn sẽ thấy output:

```
===========================================
  Embedded Firmware - Layered Architecture
  Author: DevbriX
  Date: 2026-01-07
===========================================

Architecture Layers:
  [4] Application Layer
  [3] Middleware Layer (RTOS)
  [2] BSP Layer (Board Support)
  [1] Driver Layer (HAL + MCU)
  [0] Hardware

System initialized successfully!
```

### 3. Test LED

LED sẽ chạy startup sequence:
1. Lần lượt bật từng LED
2. Lần lượt tắt từng LED
3. Blink tất cả LED 3 lần
4. Chạy heartbeat pattern

### 4. Test Button

- **Button 1**: Cycle qua các LED patterns (OFF → ON → BLINK_SLOW → BLINK_FAST → HEARTBEAT)
- **Button 2**: Toggle tất cả LEDs on/off

Mỗi lần nhấn button, UART sẽ in ra message:

```
Button 1 pressed! Pattern: BLINK_SLOW
Button 2 pressed! Count: 1
```

## Cấu Trúc Code

### Tạo Module Mới

#### 1. Tạo BSP Driver Mới (Ví dụ: Sensor)

**Header** (`BSP/inc/bsp_sensor.h`):
```c
#ifndef BSP_SENSOR_H
#define BSP_SENSOR_H

typedef enum {
    BSP_SENSOR_OK = 0,
    BSP_SENSOR_ERROR
} BSP_SENSOR_Status_t;

BSP_SENSOR_Status_t BSP_SENSOR_Init(void);
float BSP_SENSOR_ReadTemperature(void);

#endif
```

**Implementation** (`BSP/src/bsp_sensor.c`):
```c
#include "bsp_sensor.h"
#include "hal_i2c.h"  // Use HAL layer

BSP_SENSOR_Status_t BSP_SENSOR_Init(void) {
    // Initialize sensor using HAL I2C
    return BSP_SENSOR_OK;
}

float BSP_SENSOR_ReadTemperature(void) {
    // Read temperature using HAL I2C
    return 25.0f;
}
```

#### 2. Tạo Application Module Mới

**Header** (`Application/inc/app_sensor_monitor.h`):
```c
#ifndef APP_SENSOR_MONITOR_H
#define APP_SENSOR_MONITOR_H

void App_Sensor_Init(void);
void App_Sensor_Process(void);

#endif
```

**Implementation** (`Application/src/app_sensor_monitor.c`):
```c
#include "app_sensor_monitor.h"
#include "bsp_sensor.h"

void App_Sensor_Init(void) {
    BSP_SENSOR_Init();
}

void App_Sensor_Process(void) {
    float temp = BSP_SENSOR_ReadTemperature();
    // Process temperature...
}
```

#### 3. Thêm Vào Main

Edit `Application/src/app_main.c`:
```c
#include "app_sensor_monitor.h"

void App_Init(void) {
    // ... existing code ...
    App_Sensor_Init();
}

void App_Run(void) {
    while (1) {
        // ... existing code ...
        App_Sensor_Process();
        HAL_TIMER_DelayMs(10);
    }
}
```

## Debugging

### Printf Debugging

Sử dụng UART debug:

```c
char buffer[64];
snprintf(buffer, sizeof(buffer), "Temperature: %.2f C\r\n", temp);
HAL_UART_TransmitString(HAL_UART_1, buffer);
```

### GDB Debugging (với ST-Link)

```bash
# Terminal 1: Start GDB server
st-util

# Terminal 2: Start GDB
arm-none-eabi-gdb build/embedded_firmware.elf
(gdb) target extended-remote :4242
(gdb) load
(gdb) break main
(gdb) continue
```

### Logic Analyzer

Sử dụng GPIO toggle để debug timing:

```c
HAL_GPIO_WritePin(DEBUG_PORT, DEBUG_PIN, HAL_GPIO_PIN_SET);
// Code cần đo timing
HAL_GPIO_WritePin(DEBUG_PORT, DEBUG_PIN, HAL_GPIO_PIN_RESET);
```

## Common Issues & Solutions

### Issue 1: Build Failed

**Error**: `fatal error: hal_gpio.h: No such file or directory`

**Solution**: Check include paths trong Makefile:
```makefile
INCLUDES = -I Drivers/HAL/inc \
           -I Drivers/MCU/inc \
           -I BSP/inc \
           -I Application/inc
```

### Issue 2: LED Không Sáng

**Checklist**:
- [ ] Pin configuration đúng trong `bsp_config.h`?
- [ ] GPIO clock enabled?
- [ ] Pin mode là OUTPUT?
- [ ] LED polarity đúng (active high/low)?

**Debug**:
```c
// Test trực tiếp
MCU_GPIO_SetPin(BSP_LED1_PORT, BSP_LED1_PIN);
```

### Issue 3: UART Không Hoạt Động

**Checklist**:
- [ ] Baud rate đúng?
- [ ] TX/RX pins đúng?
- [ ] UART clock enabled?
- [ ] Serial terminal settings đúng?

**Debug**:
```c
// Test bằng loopback (TX → RX)
uint8_t test_data[] = "TEST";
HAL_UART_Transmit(HAL_UART_1, test_data, 4, 1000);
```

### Issue 4: Hard Fault

**Causes**:
- Stack overflow
- Null pointer dereference
- Unaligned memory access
- Invalid peripheral access

**Debug**: Enable HardFault handler và print registers.

## Next Steps

1. **Đọc Architecture Guide**: `Docs/ARCHITECTURE.md`
2. **Tìm hiểu về Porting**: `Docs/PORTING_GUIDE.md`
3. **Thêm RTOS**: Integrate FreeRTOS nếu cần
4. **Thêm Protocols**: Add SPI, I2C, CAN drivers
5. **Optimize**: Profile và optimize performance

## Tài Nguyên

### Documentation
- [ARCHITECTURE.md](ARCHITECTURE.md) - Chi tiết kiến trúc
- [PORTING_GUIDE.md](PORTING_GUIDE.md) - Hướng dẫn porting

### External Resources
- STM32 HAL Documentation
- ARM Cortex-M Programming Guide
- MISRA C Guidelines
- FreeRTOS Documentation

## Hỗ Trợ

Nếu gặp vấn đề:
1. Check issues on GitHub
2. Read documentation
3. Ask on forum/discord
4. Create new issue với detailed description

## License

MIT License - Xem file LICENSE

## Contribution

Pull requests are welcome! Please read CONTRIBUTING.md first.

---

Happy Coding! 🚀

