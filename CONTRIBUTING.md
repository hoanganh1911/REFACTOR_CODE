# Contributing to Embedded Firmware Project

Thank you for your interest in contributing! This document provides guidelines and instructions for contributing to this project.

## Table of Contents

1. [Code of Conduct](#code-of-conduct)
2. [How to Contribute](#how-to-contribute)
3. [Development Setup](#development-setup)
4. [Coding Standards](#coding-standards)
5. [Commit Guidelines](#commit-guidelines)
6. [Pull Request Process](#pull-request-process)
7. [Testing](#testing)
8. [Documentation](#documentation)

## Code of Conduct

### Our Pledge

We are committed to providing a welcoming and inspiring community for everyone.

### Expected Behavior

- Be respectful and inclusive
- Accept constructive criticism gracefully
- Focus on what is best for the community
- Show empathy towards other community members

### Unacceptable Behavior

- Harassment, trolling, or discriminatory behavior
- Personal attacks or insults
- Publishing others' private information
- Other conduct which could reasonably be considered inappropriate

## How to Contribute

### Reporting Bugs

Before creating bug reports, please check existing issues. When creating a bug report, include:

- **Description**: Clear description of the bug
- **Steps to Reproduce**: Detailed steps to reproduce the issue
- **Expected Behavior**: What you expected to happen
- **Actual Behavior**: What actually happened
- **Environment**:
  - MCU/Board
  - Compiler and version
  - OS
- **Code Samples**: Minimal code to reproduce (if applicable)
- **Screenshots**: If applicable

**Example Bug Report**:

```markdown
### Bug: HAL_UART_Transmit hangs on timeout

**Description**: UART transmit function hangs when timeout occurs

**Steps to Reproduce**:
1. Initialize UART with HAL_UART_Init()
2. Call HAL_UART_Transmit() with 1000ms timeout
3. Disconnect UART cable (simulate timeout)

**Expected**: Function returns HAL_UART_TIMEOUT after 1000ms
**Actual**: Function hangs indefinitely

**Environment**:
- Board: STM32F4 Discovery
- Compiler: GCC ARM 10.3
- OS: Ubuntu 20.04
```

### Suggesting Features

Feature suggestions are welcome! Please include:

- **Use Case**: Why this feature would be useful
- **Proposed Solution**: How you envision the feature working
- **Alternatives**: Alternative solutions you've considered
- **Impact**: Which layers/modules would be affected

### Contributing Code

1. **Fork** the repository
2. **Create a branch** from `develop`:
   ```bash
   git checkout -b feature/my-new-feature
   ```
3. **Make changes** following coding standards
4. **Test** your changes
5. **Commit** with clear messages
6. **Push** to your fork
7. **Create Pull Request**

## Development Setup

### Prerequisites

```bash
# Install toolchain
sudo apt-get install gcc-arm-none-eabi
sudo apt-get install make

# Clone repository
git clone https://github.com/yourusername/embedded-firmware.git
cd embedded-firmware

# Create development branch
git checkout -b feature/my-feature
```

### Build and Test

```bash
# Build project
make all

# Build specific layer
make driver
make bsp
make app

# Clean
make clean
```

## Coding Standards

Please follow the coding standards defined in [CODING_STANDARDS.md](Docs/CODING_STANDARDS.md).

### Key Points

- **Naming**: Use consistent naming conventions
  - Functions: `Layer_Module_Action()`
  - Variables: `camelCase` with prefixes (`g_`, `s_`, `p_`)
  - Types: `PascalCase_t`
  - Macros: `UPPERCASE`

- **Formatting**:
  - 4 spaces indentation (no tabs)
  - Max 100 characters per line
  - K&R braces style

- **Documentation**:
  - All functions must be documented
  - Use Doxygen format

- **Types**:
  - Use `stdint.h` types (`uint32_t`, `int16_t`, etc.)
  - Avoid `int`, `long`, `char` (except for strings)

### Example

```c
/**
 * @brief Write to GPIO pin
 * 
 * @param port GPIO port
 * @param pin GPIO pin number
 * @param state Pin state
 * @return HAL_GPIO_OK if successful
 */
HAL_GPIO_Status_t HAL_GPIO_WritePin(HAL_GPIO_Port_t port, 
                                    uint16_t pin, 
                                    HAL_GPIO_PinState_t state)
{
    /* Validate parameters */
    if (port >= HAL_GPIO_PORT_MAX) {
        return HAL_GPIO_INVALID_PARAM;
    }
    
    /* Implementation */
    MCU_GPIO_SetPin(port, pin);
    
    return HAL_GPIO_OK;
}
```

## Commit Guidelines

### Commit Message Format

```
<type>(<scope>): <subject>

<body>

<footer>
```

### Types

- **feat**: New feature
- **fix**: Bug fix
- **docs**: Documentation changes
- **style**: Code style changes (formatting, no logic change)
- **refactor**: Code refactoring
- **test**: Adding tests
- **chore**: Build system, dependencies

### Examples

```
feat(hal): Add SPI driver

Implement HAL SPI driver with the following features:
- Master mode support
- Configurable clock speed
- DMA support

Closes #123

---

fix(bsp): Fix button debouncing issue

Button was triggering multiple times due to insufficient debounce time.
Increased debounce time from 20ms to 50ms.

Fixes #456

---

docs(readme): Update installation instructions

Added instructions for macOS installation.
```

### Scope Examples

- `hal`: HAL layer
- `bsp`: BSP layer
- `app`: Application layer
- `mcu`: MCU drivers
- `rtos`: RTOS interface
- `build`: Build system
- `docs`: Documentation

## Pull Request Process

### Before Submitting

1. **Update documentation** if needed
2. **Add tests** for new features
3. **Update CHANGELOG.md**
4. **Ensure code compiles** without warnings
5. **Test on target hardware** (if possible)
6. **Run static analysis** (if available)

### PR Description Template

```markdown
## Description
Brief description of changes

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Breaking change
- [ ] Documentation update

## Affected Layers
- [ ] Driver Layer (HAL)
- [ ] Driver Layer (MCU)
- [ ] BSP Layer
- [ ] Middleware Layer
- [ ] Application Layer

## Testing
- [ ] Compiled successfully
- [ ] Tested on target hardware
- [ ] Unit tests pass (if applicable)

## Checklist
- [ ] Code follows coding standards
- [ ] Documentation updated
- [ ] CHANGELOG.md updated
- [ ] No compiler warnings
- [ ] Comments added for complex logic

## Related Issues
Closes #issue_number
```

### Review Process

1. **Automated checks**: Must pass (build, lint)
2. **Code review**: At least one approval required
3. **Testing**: Verify on actual hardware if possible
4. **Documentation**: Check if docs are updated
5. **Merge**: Squash and merge to `develop`

## Testing

### Unit Tests

Add unit tests for new functions:

```c
/* test_hal_gpio.c */
#include "hal_gpio.h"
#include <assert.h>

void test_gpio_write_pin_valid(void) {
    HAL_GPIO_Status_t status;
    status = HAL_GPIO_WritePin(HAL_GPIO_PORT_A, 
                               HAL_GPIO_PIN_5, 
                               HAL_GPIO_PIN_SET);
    assert(status == HAL_GPIO_OK);
}

void test_gpio_write_pin_invalid_port(void) {
    HAL_GPIO_Status_t status;
    status = HAL_GPIO_WritePin(HAL_GPIO_PORT_MAX, 
                               HAL_GPIO_PIN_5, 
                               HAL_GPIO_PIN_SET);
    assert(status == HAL_GPIO_INVALID_PARAM);
}
```

### Hardware Testing

When testing on hardware:
1. Test normal operation
2. Test edge cases
3. Test error conditions
4. Test timing/performance
5. Document test results

## Documentation

### Code Documentation

Use Doxygen format:

```c
/**
 * @brief Brief description
 * 
 * @param param1 Description of param1
 * @param param2 Description of param2
 * 
 * @return Return value description
 * 
 * @note Additional notes
 * @warning Warnings about usage
 * 
 * @example
 * HAL_UART_Init(HAL_UART_1, &config);
 */
```

### Module Documentation

Each new module should have:
- Header file with complete API documentation
- Implementation file with internal documentation
- Usage examples in docs

### Architecture Documentation

When adding new layers or significant features:
- Update `ARCHITECTURE.md`
- Add diagrams if helpful
- Document design decisions

## Architecture Guidelines

### Adding New HAL Driver

1. Create header in `Drivers/HAL/inc/hal_<peripheral>.h`
2. Define interface (types, functions)
3. Implement in `Drivers/HAL/src/hal_<peripheral>.c`
4. Create MCU driver header in `Drivers/MCU/inc/mcu_<peripheral>.h`
5. Implement MCU driver in `Drivers/MCU/src/mcu_<peripheral>.c`
6. Update documentation

### Adding New BSP Driver

1. Create header in `BSP/inc/bsp_<device>.h`
2. Implement in `BSP/src/bsp_<device>.c`
3. Update `bsp_config.h` if needed
4. Document pin connections

### Adding New Application Module

1. Create header in `Application/inc/app_<module>.h`
2. Implement in `Application/src/app_<module>.c`
3. Integrate into `app_main.c`
4. Document usage

## Questions?

If you have questions:
1. Check existing documentation
2. Search existing issues
3. Ask on discussions
4. Create new issue if needed

## Thank You!

Your contributions help make this project better for everyone!

---

Happy Coding! 🚀

