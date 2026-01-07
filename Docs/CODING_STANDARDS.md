# Coding Standards

## Mục Đích

Document này định nghĩa coding standards cho dự án embedded firmware này. Tuân theo standards này giúp:
- Code dễ đọc và maintain
- Giảm bugs
- Tăng portability
- Team collaboration tốt hơn

## Ngôn Ngữ

- **C Standard**: C11 (ISO/IEC 9899:2011)
- **Guidelines**: MISRA C:2012 (càng nhiều càng tốt)
- **Compiler**: GCC, Keil, IAR compatible

## Naming Conventions

### Files

```
hal_gpio.h          - Header file
hal_gpio.c          - Source file
mcu_config.h        - Configuration file
```

**Rules**:
- Lowercase with underscores
- Descriptive names
- `.h` for headers, `.c` for implementation

### Functions

```c
/* Layer prefix_Module_Action() */
HAL_GPIO_WritePin()         /* HAL layer */
BSP_LED_On()                /* BSP layer */
App_LED_SetPattern()        /* Application layer */
MCU_GPIO_SetPin()           /* MCU driver (internal) */
```

**Rules**:
- PascalCase sau prefix
- Layer prefix: `HAL_`, `BSP_`, `App_`, `MCU_`, `RTOS_`
- Descriptive action verbs: `Init`, `DeInit`, `Read`, `Write`, `Set`, `Get`, `Enable`, `Disable`

### Variables

```c
/* Global variables */
g_systemStatus          /* Global */

/* Static variables */
s_ledState              /* Static (file scope) */
s_buttonContext         /* Static struct */

/* Local variables */
ledIndex                /* Local */
buttonPressed           /* Local boolean */

/* Pointers */
p_data                  /* Pointer */
pp_buffer               /* Pointer to pointer */

/* Constants */
MAX_BUFFER_SIZE         /* Macro constant */
kMaxRetries             /* const variable */
```

**Rules**:
- camelCase
- Prefix for scope: `g_` (global), `s_` (static), `p_` (pointer)
- UPPERCASE for macros
- Descriptive names, không dùng single letters (trừ loop counters)

### Types

```c
/* Enums */
typedef enum {
    HAL_GPIO_MODE_INPUT = 0,
    HAL_GPIO_MODE_OUTPUT
} HAL_GPIO_Mode_t;

/* Structs */
typedef struct {
    uint16_t pin;
    HAL_GPIO_Mode_t mode;
} HAL_GPIO_Config_t;

/* Function pointers */
typedef void (*HAL_TIMER_Callback_t)(void);

/* Handles (opaque pointers) */
typedef void* RTOS_TaskHandle_t;
```

**Rules**:
- PascalCase với suffix `_t`
- Enum values: `PREFIX_NAME_VALUE`
- Always typedef enums and structs

### Macros

```c
#define HAL_GPIO_PIN_0          (0x0001U)
#define BSP_LED_ACTIVE_STATE    1
#define APP_VERSION_MAJOR       1

/* Function-like macros */
#define MIN(a, b)               ((a) < (b) ? (a) : (b))
#define BIT_SET(reg, bit)       ((reg) |= (1U << (bit)))
```

**Rules**:
- UPPERCASE với underscores
- Parentheses around parameters và entire expression
- Cast literals: `1U`, `0x01U`

## File Organization

### Header File Structure

```c
/**
 * @file    hal_gpio.h
 * @brief   Hardware Abstraction Layer for GPIO
 * @author  DevbriX
 * @date    2026-01-07
 */

#ifndef HAL_GPIO_H
#define HAL_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include <stdint.h>
#include <stdbool.h>

/*============================================================================*/
/* DEFINES                                                                    */
/*============================================================================*/
#define HAL_GPIO_PIN_0      (0x0001U)

/*============================================================================*/
/* TYPES                                                                      */
/*============================================================================*/
typedef enum {
    HAL_GPIO_OK = 0,
    HAL_GPIO_ERROR
} HAL_GPIO_Status_t;

/*============================================================================*/
/* PUBLIC FUNCTION PROTOTYPES                                                 */
/*============================================================================*/
HAL_GPIO_Status_t HAL_GPIO_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* HAL_GPIO_H */
```

### Source File Structure

```c
/**
 * @file    hal_gpio.c
 * @brief   Hardware Abstraction Layer for GPIO - Implementation
 * @author  DevbriX
 * @date    2026-01-07
 */

/*============================================================================*/
/* INCLUDES                                                                   */
/*============================================================================*/
#include "hal_gpio.h"
#include "mcu_gpio.h"

/*============================================================================*/
/* PRIVATE DEFINES                                                            */
/*============================================================================*/
#define GPIO_TIMEOUT_MS     1000U

/*============================================================================*/
/* PRIVATE TYPES                                                              */
/*============================================================================*/
typedef struct {
    bool initialized;
    uint32_t state;
} GPIO_Context_t;

/*============================================================================*/
/* PRIVATE VARIABLES                                                          */
/*============================================================================*/
static GPIO_Context_t s_gpio_context;

/*============================================================================*/
/* PRIVATE FUNCTION PROTOTYPES                                                */
/*============================================================================*/
static void GPIO_ConfigurePin(uint16_t pin);

/*============================================================================*/
/* PUBLIC FUNCTIONS                                                           */
/*============================================================================*/

HAL_GPIO_Status_t HAL_GPIO_Init(void)
{
    /* Implementation */
    return HAL_GPIO_OK;
}

/*============================================================================*/
/* PRIVATE FUNCTIONS                                                          */
/*============================================================================*/

static void GPIO_ConfigurePin(uint16_t pin)
{
    /* Implementation */
}
```

## Coding Style

### Indentation

- **4 spaces** (không dùng tabs)
- Braces trên same line (K&R style)

```c
if (condition) {
    /* code */
} else {
    /* code */
}

void function(void) {
    /* code */
}
```

### Line Length

- **Max 100 characters**
- Break long lines:

```c
/* Good */
HAL_UART_Status_t status = HAL_UART_Transmit(HAL_UART_1, 
                                              pData, 
                                              size, 
                                              timeout);

/* Good */
if (very_long_condition_one && 
    very_long_condition_two && 
    very_long_condition_three) {
    /* code */
}
```

### Spacing

```c
/* Good */
int a = 5;
int b = a + 3;
function(arg1, arg2);
if (a == b) {

/* Bad */
int a=5;
int b=a+3;
function( arg1,arg2 );
if(a==b){
```

### Comments

```c
/* Single line comment */

/**
 * @brief Multi-line comment
 * 
 * Detailed description here.
 * More details.
 */

// C++ style comments OK for temporary notes
// TODO: Fix this later
```

### Function Documentation

```c
/**
 * @brief Write to GPIO pin
 * 
 * @param port GPIO port
 * @param pin GPIO pin number
 * @param state Pin state (SET or RESET)
 * 
 * @return HAL_GPIO_OK if successful
 *         HAL_GPIO_ERROR on error
 *         HAL_GPIO_INVALID_PARAM if parameters invalid
 * 
 * @note This function is thread-safe if using RTOS
 * @warning Do not call from ISR
 */
HAL_GPIO_Status_t HAL_GPIO_WritePin(HAL_GPIO_Port_t port, 
                                    uint16_t pin, 
                                    HAL_GPIO_PinState_t state);
```

## Data Types

### Standard Types

```c
/* Use stdint.h types */
#include <stdint.h>
#include <stdbool.h>

uint8_t     /* Unsigned 8-bit */
uint16_t    /* Unsigned 16-bit */
uint32_t    /* Unsigned 32-bit */
int8_t      /* Signed 8-bit */
int16_t     /* Signed 16-bit */
int32_t     /* Signed 32-bit */
bool        /* Boolean */
```

### Avoid

```c
/* Don't use */
char        /* Unless for strings */
int         /* Use int32_t or int16_t */
short       /* Use int16_t */
long        /* Use int32_t */
unsigned    /* Use uint32_t */
```

### Enums

```c
/* Always specify underlying type and first value */
typedef enum {
    HAL_GPIO_OK = 0,
    HAL_GPIO_ERROR = 1,
    HAL_GPIO_TIMEOUT = 2
} HAL_GPIO_Status_t;
```

## Error Handling

### Return Codes

```c
/* Every function returns status */
typedef enum {
    STATUS_OK = 0,
    STATUS_ERROR = -1,
    STATUS_TIMEOUT = -2,
    STATUS_INVALID_PARAM = -3
} Status_t;

Status_t Function(void) {
    if (error_condition) {
        return STATUS_ERROR;
    }
    return STATUS_OK;
}
```

### Parameter Validation

```c
HAL_GPIO_Status_t HAL_GPIO_WritePin(HAL_GPIO_Port_t port, 
                                    uint16_t pin, 
                                    HAL_GPIO_PinState_t state)
{
    /* Validate parameters */
    if (port >= HAL_GPIO_PORT_MAX) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    if (pin == 0) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    /* Implementation */
    return HAL_GPIO_OK;
}
```

### Assertions

```c
#include <assert.h>

void Function(uint8_t* pData) {
    assert(pData != NULL);  /* Debug builds only */
    
    /* Implementation */
}
```

## Memory Management

### Dynamic Memory

**AVOID** dynamic memory (malloc/free) trong embedded systems nếu có thể.

Nếu cần:
```c
/* Use memory pool hoặc static allocation */
#define MAX_BUFFERS 10
static uint8_t s_buffer_pool[MAX_BUFFERS][BUFFER_SIZE];
```

### Stack Usage

- Avoid large local arrays
- Use static hoặc dynamic memory cho large buffers

```c
/* Bad - Large stack usage */
void Function(void) {
    uint8_t buffer[4096];  /* 4KB on stack! */
}

/* Good */
static uint8_t s_buffer[4096];  /* In .bss section */

void Function(void) {
    /* Use s_buffer */
}
```

## Const Correctness

```c
/* Use const for read-only data */
const uint8_t* pData;           /* Pointer to const data */
uint8_t* const pBuffer;         /* Const pointer */
const uint8_t* const pConst;    /* Const pointer to const data */

/* Function parameters */
void ProcessData(const uint8_t* pInput, uint8_t* pOutput);
```

## Volatile Usage

```c
/* For hardware registers */
volatile uint32_t* pRegister = (volatile uint32_t*)0x40000000;

/* For variables shared with ISRs */
static volatile bool s_interrupt_flag = false;

void ISR_Handler(void) {
    s_interrupt_flag = true;
}
```

## Portability Guidelines

### Avoid

```c
/* Platform-specific types */
int     /* Size varies: 16-bit or 32-bit */
long    /* Size varies: 32-bit or 64-bit */

/* Platform-specific assumptions */
sizeof(int) == 4    /* Not always true! */

/* Bit-fields in structs (implementation-defined) */
struct {
    uint32_t bit1 : 1;
    uint32_t bit2 : 1;
};
```

### Use

```c
/* Fixed-width types */
uint32_t value;
int16_t temperature;

/* Explicit sizeof */
uint8_t buffer[sizeof(uint32_t)];

/* Bit manipulation */
#define BIT0    (1U << 0)
#define BIT1    (1U << 1)
value |= BIT0;
```

## MISRA C Compliance

Tuân theo MISRA C:2012 guidelines, đặc biệt:

### Required Rules

- **Rule 1.3**: No undefined behavior
- **Rule 2.2**: No dead code
- **Rule 8.4**: Compatible declarations
- **Rule 9.1**: Initialize variables
- **Rule 10.3**: Cast carefully
- **Rule 11.8**: Don't cast away const
- **Rule 21.3**: No malloc/free

### Advisory Rules

- **Rule 2.7**: Use all parameters
- **Rule 8.13**: Use const
- **Rule 15.5**: One exit point per function (relaxed)

## Testing

### Unit Tests

```c
/* test_hal_gpio.c */
void test_gpio_write_pin(void) {
    HAL_GPIO_Status_t status;
    
    status = HAL_GPIO_WritePin(HAL_GPIO_PORT_A, 
                               HAL_GPIO_PIN_5, 
                               HAL_GPIO_PIN_SET);
    
    assert(status == HAL_GPIO_OK);
}
```

## Version Control

### Commit Messages

```
feat: Add HAL UART driver
fix: Fix GPIO toggle bug
docs: Update README
refactor: Restructure BSP layer
test: Add unit tests for GPIO
```

### Branch Naming

```
feature/add-spi-driver
bugfix/uart-timeout-issue
refactor/bsp-led-driver
```

## Tools

### Static Analysis
- Cppcheck
- Clang-Tidy
- MISRA C checker

### Code Formatting
- clang-format (with provided `.clang-format`)

### Documentation
- Doxygen

## Checklist

Before committing code:

- [ ] Code compiles without warnings
- [ ] Follows naming conventions
- [ ] Functions documented
- [ ] Parameters validated
- [ ] Error handling implemented
- [ ] No magic numbers (use #define)
- [ ] const correctness
- [ ] No memory leaks
- [ ] Thread-safe if using RTOS
- [ ] Tested on target hardware

## References

- MISRA C:2012 Guidelines
- CERT C Secure Coding Standard
- JPL Institutional Coding Standard
- Barr Group Embedded C Coding Standard

