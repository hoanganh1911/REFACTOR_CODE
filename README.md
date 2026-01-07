# Embedded Firmware Project - Kiến Trúc Phân Lớp

## Giới thiệu
Dự án này minh họa kiến trúc phần mềm nhúng (embedded software architecture) phân lớp theo các nguyên tắc thiết kế portable và reusable firmware.

## Kiến Trúc Phần Mềm

Dự án được tổ chức theo mô hình **4-layer architecture**:

```
┌─────────────────────────────────────┐
│      Application Layer              │
│  (Application code & Business logic)│
├─────────────────────────────────────┤
│      Middleware Layer                │
│  (RTOS, Protocol Stacks, File Sys)  │
├─────────────────────────────────────┤
│   Board Support Package (BSP)       │
│  (External ICs, Sensors, Buttons)   │
├─────────────────────────────────────┤
│      Driver Layer (HAL)              │
│  (Microcontroller low-level drivers)│
├─────────────────────────────────────┤
│         Hardware                     │
└─────────────────────────────────────┘
```

## Cấu Trúc Thư Mục

```
Refactor_code/
├── Drivers/                    # Driver Layer
│   ├── HAL/                   # Hardware Abstraction Layer
│   │   ├── inc/              # Header files
│   │   └── src/              # Source files
│   └── MCU/                  # MCU-specific drivers
│       ├── inc/
│       └── src/
├── BSP/                       # Board Support Package
│   ├── inc/
│   └── src/
├── Middleware/                # Middleware Layer
│   ├── RTOS/
│   ├── Protocol_Stacks/
│   └── FileSystem/
├── Application/               # Application Layer
│   ├── inc/
│   └── src/
├── Config/                    # Configuration files
├── Docs/                      # Documentation
└── README.md
```

## Lớp Phần Mềm (Software Layers)

### 1. Driver Layer (HAL)
- Chứa low-level drivers cho vi điều khiển
- Cung cấp Hardware Abstraction Layer (HAL)
- Trừu tượng hóa chi tiết phần cứng
- **Interface**: HAL API

**Ví dụ modules**: GPIO, UART, SPI, I2C, Timer, ADC, PWM

### 2. BSP Layer (Board Support Package)
- Driver cho các IC ngoài vi điều khiển
- Phụ thuộc vào Driver Layer
- **Interface**: BSP API

**Ví dụ modules**: EEPROM, Flash Memory, LCD, Sensors, LED, Button

### 3. Middleware Layer
- RTOS (Real-Time Operating System)
- Protocol stacks (TCP/IP, USB, CAN)
- File systems
- **Interface**: Middleware API

### 4. Application Layer
- Application-specific code
- Business logic
- System features
- **Interface**: Public Application API

## Lợi Ích Của Kiến Trúc Này

1. **Portability**: Dễ dàng chuyển sang MCU khác
2. **Reusability**: Code có thể tái sử dụng cho nhiều dự án
3. **Maintainability**: Dễ bảo trì và debug
4. **Scalability**: Dễ mở rộng tính năng
5. **Abstraction**: Ẩn chi tiết implementation
6. **Modularity**: Các module độc lập, dễ thay thế
7. **Lower Cost**: Giảm thời gian phát triển nhờ tái sử dụng
8. **Fewer Bugs**: Code được test nhiều lần

## Nguyên Tắc Thiết Kế

### Interface Design
- Mỗi layer có interface rõ ràng
- Interface nhất quán và không đổi theo thời gian
- Function prototypes được định nghĩa trong header files

### Information Hiding
- Chi tiết implementation được ẩn đi
- Application code không cần biết chi tiết driver hoạt động
- Sử dụng "black box" approach

### Separation of Concerns
- Mỗi layer có trách nhiệm riêng
- Driver layer điều khiển hardware
- Application layer chứa business logic
- Không trộn lẫn code giữa các layer

## Quy Ước Đặt Tên

### Files
- Header files: `module_name.h`
- Source files: `module_name.c`
- Config files: `module_name_config.h`

### Functions
- HAL functions: `HAL_<Peripheral>_<Function>()`
- BSP functions: `BSP_<Device>_<Function>()`
- App functions: `App_<Module>_<Function>()`

### Variables
- Global: `g_variableName`
- Static: `s_variableName`
- Pointer: `p_variableName`

## Coding Standards

Dự án tuân theo:
- MISRA C guidelines
- Portable C code practices
- Consistent naming conventions
- Comprehensive documentation

## Build System

```bash
# Build all
make all

# Build specific target
make driver
make bsp
make middleware
make app

# Clean
make clean
```

## Getting Started

1. **Cấu hình MCU**: Chọn vi điều khiển trong `Config/mcu_config.h`
2. **Cấu hình Board**: Thiết lập board trong `BSP/inc/bsp_config.h`
3. **Viết Application**: Implement application code trong `Application/src/`
4. **Build & Flash**: Biên dịch và nạp vào board

## Dependencies

- ARM GCC Toolchain (hoặc compiler phù hợp)
- Make build system
- (Optional) RTOS: FreeRTOS

## Examples

Xem thư mục `Application/src/` cho các ví dụ:
- LED blinking
- Button input
- UART communication
- Sensor reading

## Tài Liệu Tham Khảo

1. **Embedded Software Architecture**: Thiết kế kiến trúc phân lớp
2. **HAL Design**: Hardware Abstraction Layer patterns
3. **MISRA C**: Coding standards for embedded systems
4. **Portable Firmware**: Best practices

## License

MIT License

## Tác Giả

DevbriX - Embedded Systems Developer

## Đóng Góp

Mọi đóng góp đều được hoan nghênh. Vui lòng tạo pull request hoặc issue.

