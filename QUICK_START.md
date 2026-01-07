# Quick Start Guide

## Bắt Đầu Nhanh Với STM32 hoặc ESP32

### 🚀 Option 1: STM32 (Ví dụ: STM32F4 Discovery)

#### 1. Cài Đặt Toolchain

**Linux/macOS:**
```bash
# Install ARM GCC
sudo apt-get install gcc-arm-none-eabi  # Ubuntu/Debian
brew install gcc-arm-embedded            # macOS

# Install ST-Link tools
sudo apt-get install stlink-tools
```

**Windows:**
- Download ARM GCC: https://developer.arm.com/downloads/-/gnu-rm
- Download ST-Link: https://www.st.com/en/development-tools/stsw-link004.html

#### 2. Cấu Hình Dự Án

Edit `Config/mcu_config.h`:
```c
#define MCU_STM32F4  // Uncomment this line

#define MCU_SYSTEM_CLOCK_HZ     72000000UL
#define MCU_APB1_CLOCK_HZ       36000000UL
#define MCU_APB2_CLOCK_HZ       72000000UL
```

Edit `BSP/inc/bsp_config.h`:
```c
/* LED trên STM32F4 Discovery thường ở PD12-15 */
#define BSP_LED1_PORT       HAL_GPIO_PORT_D
#define BSP_LED1_PIN        HAL_GPIO_PIN_12  // Green LED

/* User button thường ở PA0 */
#define BSP_BUTTON1_PORT    HAL_GPIO_PORT_A
#define BSP_BUTTON1_PIN     HAL_GPIO_PIN_0
```

#### 3. Build

```bash
cd Refactor_code
make all
```

#### 4. Flash

```bash
# Using ST-Link
st-flash write build/embedded_firmware.bin 0x8000000

# Or using OpenOCD
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
        -c "program build/embedded_firmware.elf verify reset exit"
```

#### 5. Test

Kết nối serial terminal (PA9=TX, PA10=RX):
```bash
# Linux/macOS
screen /dev/ttyUSB0 115200

# Windows (PuTTY)
# Port: COM3, Baud: 115200
```

---

### 🚀 Option 2: ESP32 (Ví dụ: ESP32-DevKitC)

#### 1. Cài Đặt ESP-IDF

```bash
# Clone ESP-IDF
git clone --recursive https://github.com/espressif/esp-idf.git
cd esp-idf
./install.sh

# Setup environment
. ./export.sh
```

#### 2. Tạo ESP32 Project

```bash
# Create new ESP-IDF project
idf.py create-project embedded_firmware

# Copy source files
cp -r ../Refactor_code/Drivers components/
cp -r ../Refactor_code/BSP components/
cp -r ../Refactor_code/Application components/
```

#### 3. Cấu Hình CMake

Create `main/CMakeLists.txt`:
```cmake
idf_component_register(
    SRCS 
        "../components/Drivers/HAL/src/hal_gpio.c"
        "../components/Drivers/HAL/src/hal_uart.c"
        "../components/Drivers/HAL/src/hal_timer.c"
        "../components/Drivers/MCU/src/mcu_gpio.c"
        "../components/Drivers/MCU/src/mcu_uart.c"
        "../components/Drivers/MCU/src/mcu_timer.c"
        "../components/BSP/src/bsp_led.c"
        "../components/BSP/src/bsp_button.c"
        "../components/Application/src/app_main.c"
        "../components/Application/src/app_led_control.c"
        "../components/Application/src/app_button_handler.c"
    INCLUDE_DIRS 
        "../components/Drivers/HAL/inc"
        "../components/Drivers/MCU/inc"
        "../components/BSP/inc"
        "../components/Application/inc"
        "../components/Config"
    REQUIRES driver
)

target_compile_definitions(${COMPONENT_LIB} PRIVATE MCU_ESP32)
```

#### 4. Cấu Hình

Edit `Config/mcu_config.h`:
```c
#define MCU_ESP32  // Uncomment this line

#define MCU_SYSTEM_CLOCK_HZ     240000000UL
```

Edit `BSP/inc/bsp_config.h`:
```c
/* LED thường ở GPIO2 trên ESP32-DevKitC */
#define BSP_LED1_PIN        HAL_GPIO_PIN_2

/* Boot button ở GPIO0 */
#define BSP_BUTTON1_PIN     HAL_GPIO_PIN_0
```

#### 5. Build & Flash

```bash
# Configure
idf.py menuconfig

# Build
idf.py build

# Flash
idf.py -p /dev/ttyUSB0 flash

# Monitor
idf.py monitor
```

---

## 📝 Verify Installation

Sau khi flash xong, bạn sẽ thấy:

### Serial Output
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

### LED Behavior
1. **Startup sequence**: 
   - LEDs sáng lần lượt
   - LEDs tắt lần lượt
   - Blink 3 lần
2. **Normal operation**: Heartbeat pattern

### Button Test
- **Button 1**: Nhấn để thay đổi LED pattern
- **Button 2**: Nhấn để toggle all LEDs

---

## 🔧 Troubleshooting

### STM32

**Problem**: Build failed
```bash
# Check toolchain
arm-none-eabi-gcc --version

# Clean and rebuild
make clean
make all
```

**Problem**: Flash failed
```bash
# Check ST-Link connection
st-info --probe

# Try different tool
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg
```

**Problem**: No serial output
- Verify UART pins (PA9=TX, PA10=RX)
- Check baud rate (115200)
- Verify USB-Serial adapter connection

### ESP32

**Problem**: Build failed
```bash
# Re-setup environment
. ~/esp/esp-idf/export.sh

# Full clean
idf.py fullclean
idf.py build
```

**Problem**: Flash failed
```bash
# Check port
ls /dev/ttyUSB*

# Try different baud rate
idf.py -p /dev/ttyUSB0 -b 460800 flash
```

**Problem**: Boot loop
- Check GPIO0 (boot pin) not stuck
- Try: `idf.py erase_flash`
- Reflash: `idf.py flash`

---

## 📚 Next Steps

1. ✅ Verify LED blink
2. ✅ Test button input
3. ✅ Check UART output
4. 📖 Read [ARCHITECTURE.md](Docs/ARCHITECTURE.md)
5. 📖 Read [MCU_IMPLEMENTATION_GUIDE.md](Docs/MCU_IMPLEMENTATION_GUIDE.md)
6. 🔨 Start customizing for your application!

---

## 🎯 Common Tasks

### Change LED Pattern
```c
// In Application/src/app_main.c
App_LED_SetPattern(APP_LED_PATTERN_BLINK_FAST);
```

### Add New Peripheral (Example: SPI)
1. Create `Drivers/HAL/inc/hal_spi.h`
2. Create `Drivers/HAL/src/hal_spi.c`
3. Create `Drivers/MCU/src/mcu_spi.c` (with STM32/ESP32 impl)
4. Use in application: `HAL_SPI_Init(...)`

### Port to Different Board
1. Update `BSP/inc/bsp_config.h` (pin mappings)
2. Update `Config/mcu_config.h` (clock settings)
3. Rebuild and test

---

## 💡 Tips

### STM32
- Use STM32CubeMX to find pin mappings
- Check reference manual for clock tree
- Enable SWD for debugging (SWDIO, SWCLK)

### ESP32
- Use `idf.py menuconfig` for config
- Check pinout diagram for your board
- GPIO 6-11 reserved for flash

### Both
- Start simple (LED blink first)
- Test each layer independently
- Use UART debug output liberally
- Check linter errors: `make clean && make all`

---

Happy Coding! 🎉

For detailed documentation, see:
- [GETTING_STARTED.md](Docs/GETTING_STARTED.md)
- [MCU_IMPLEMENTATION_GUIDE.md](Docs/MCU_IMPLEMENTATION_GUIDE.md)
- [PORTING_GUIDE.md](Docs/PORTING_GUIDE.md)

