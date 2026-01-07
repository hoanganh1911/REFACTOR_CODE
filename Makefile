# =============================================================================
# Makefile for Embedded Firmware Project
# Author: DevbriX
# Date: 2026-01-07
# =============================================================================

# Project name
PROJECT = embedded_firmware

# Toolchain
CC = gcc
AR = ar
OBJCOPY = objcopy
SIZE = size

# Build directory
BUILD_DIR = build

# Source directories
DRIVER_HAL_SRC_DIR = Drivers/HAL/src
DRIVER_MCU_SRC_DIR = Drivers/MCU/src
BSP_SRC_DIR = BSP/src
MIDDLEWARE_SRC_DIR = Middleware/RTOS
APP_SRC_DIR = Application/src

# Include directories
INCLUDES = -I Drivers/HAL/inc \
           -I Drivers/MCU/inc \
           -I BSP/inc \
           -I Middleware/RTOS \
           -I Application/inc \
           -I Config

# Source files
DRIVER_HAL_SRC = $(wildcard $(DRIVER_HAL_SRC_DIR)/*.c)
DRIVER_MCU_SRC = $(wildcard $(DRIVER_MCU_SRC_DIR)/*.c)
BSP_SRC = $(wildcard $(BSP_SRC_DIR)/*.c)
MIDDLEWARE_SRC = $(wildcard $(MIDDLEWARE_SRC_DIR)/*.c)
APP_SRC = $(wildcard $(APP_SRC_DIR)/*.c)

ALL_SRC = $(DRIVER_HAL_SRC) $(DRIVER_MCU_SRC) $(BSP_SRC) $(MIDDLEWARE_SRC) $(APP_SRC)

# Object files
OBJS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(notdir $(ALL_SRC)))

# Compiler flags
CFLAGS = -Wall -Wextra -std=c11 -O2 $(INCLUDES)
CFLAGS += -DDEBUG

# Linker flags
LDFLAGS = -lm

# Default target
all: $(BUILD_DIR) $(BUILD_DIR)/$(PROJECT).elf
	@echo "Build complete!"

# Create build directory
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

# Link
$(BUILD_DIR)/$(PROJECT).elf: $(OBJS)
	@echo "Linking $@..."
	$(CC) $(OBJS) $(LDFLAGS) -o $@
	@echo "Size information:"
	$(SIZE) $@

# Compile Driver HAL sources
$(BUILD_DIR)/%.o: $(DRIVER_HAL_SRC_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Compile Driver MCU sources
$(BUILD_DIR)/%.o: $(DRIVER_MCU_SRC_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Compile BSP sources
$(BUILD_DIR)/%.o: $(BSP_SRC_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Compile Middleware sources
$(BUILD_DIR)/%.o: $(MIDDLEWARE_SRC_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Compile Application sources
$(BUILD_DIR)/%.o: $(APP_SRC_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Individual layer builds
driver: $(BUILD_DIR)
	@echo "Building Driver Layer..."
	@$(MAKE) $(patsubst %.c,$(BUILD_DIR)/%.o,$(notdir $(DRIVER_HAL_SRC) $(DRIVER_MCU_SRC)))

bsp: $(BUILD_DIR)
	@echo "Building BSP Layer..."
	@$(MAKE) $(patsubst %.c,$(BUILD_DIR)/%.o,$(notdir $(BSP_SRC)))

middleware: $(BUILD_DIR)
	@echo "Building Middleware Layer..."
	@$(MAKE) $(patsubst %.c,$(BUILD_DIR)/%.o,$(notdir $(MIDDLEWARE_SRC)))

app: $(BUILD_DIR)
	@echo "Building Application Layer..."
	@$(MAKE) $(patsubst %.c,$(BUILD_DIR)/%.o,$(notdir $(APP_SRC)))

# Clean
clean:
	@echo "Cleaning build files..."
	@rm -rf $(BUILD_DIR)
	@echo "Clean complete!"

# Help
help:
	@echo "Available targets:"
	@echo "  all         - Build entire project (default)"
	@echo "  driver      - Build Driver Layer only"
	@echo "  bsp         - Build BSP Layer only"
	@echo "  middleware  - Build Middleware Layer only"
	@echo "  app         - Build Application Layer only"
	@echo "  clean       - Remove all build files"
	@echo "  help        - Show this help message"

.PHONY: all driver bsp middleware app clean help

