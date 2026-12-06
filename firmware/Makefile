#-------------------------------------------------------------------------------
# WeAct MiniSTM32H7xx (STM32H743VIT6) - LVGL "Hello world!" marquee
#
#   make                 build -> build/firmware.hex, .bin, .elf, .map
#   make TOOLCHAIN=zig   use the Zig C compiler (pip install ziglang, no root)
#   make TOOLCHAIN=arm   use arm-none-eabi-gcc (default, recommended)
#   make clean
#
# The firmware is freestanding: no newlib / libc is linked. LVGL uses its
# built-in minimal libc, the missing pieces are in Core/Src/libc_shim.c.
#-------------------------------------------------------------------------------

TARGET  := firmware
BUILD   := build
TOOLCHAIN ?= arm

# ------------------------------------------------------------------ toolchain
ifeq ($(TOOLCHAIN),zig)
  ZIG     ?= $(shell command -v zig 2>/dev/null || echo zig)
  ZCFLAGS := -target thumb-freestanding-eabihf -mcpu=cortex_m7 \
             -mfloat-abi=hard -mfpu=fpv5-d16
  CC      := $(ZIG) cc $(ZCFLAGS)
  OBJCOPY := python3 tools/elf2hex.py
  LINK    := $(CC)
  TOOLCHAIN_NOTE := $(shell $(ZIG) version 2>/dev/null | sed 's/^/zig /')
  LINK_EXTRA :=
  MAP_FLAG   :=
  MEM_FLAG   :=
else
  CROSS   ?= arm-none-eabi-
  CC      := $(CROSS)gcc
  OBJCOPY := $(CROSS)objcopy
  LINK    := $(CC)
  TOOLCHAIN_NOTE := $(shell $(CC) -dumpversion 2>/dev/null | sed 's/^/arm-none-eabi-gcc /')
  LINK_EXTRA := -nostdlib
  MAP_FLAG   := -Wl,-Map=$(BUILD)/$(TARGET).map
  MEM_FLAG   := -Wl,--print-memory-usage
endif

# objcopy front ends (toolchain independent call syntax)
OBJCOPY_HEX := $(if $(filter zig,$(TOOLCHAIN)),$(OBJCOPY),$(OBJCOPY) -O ihex)
OBJCOPY_BIN := $(if $(filter zig,$(TOOLCHAIN)),$(OBJCOPY),$(OBJCOPY) -O binary)

# --------------------------------------------------------------------- flags
CPU      := -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard
# the C compiler already knows the MCU (zig gets it from the target triple)
CC_CPU   := $(if $(ZCFLAGS),,$(CPU))
AS_CPU   := $(if $(ZCFLAGS),-mthumb,$(CPU))
DEFS     := -DUSE_HAL_DRIVER -DSTM32H743xx -DLV_CONF_INCLUDE_SIMPLE

INCLUDES := \
  -ICore/Inc \
  -IDrivers/STM32H7xx_HAL_Driver/Inc \
  -IDrivers/CMSIS/Device/ST/STM32H7xx/Include \
  -IDrivers/CMSIS/Include \
  -Ithird_party/lvgl \
  -Ithird_party/lvgl/src

CFLAGS   := $(CC_CPU) $(DEFS) $(INCLUDES) \
            -O2 -g3 -std=gnu11 -ffreestanding -fno-builtin \
            -ffunction-sections -fdata-sections -fno-common \
            -Wall -Wextra -Wno-unused-parameter -Wno-sign-compare \
            -Wno-missing-field-initializers
CFLAGS   += -MMD -MP

# the CPU flags are applied once: by CC (zig cc already picks the target MCU)
LDFLAGS  := -T linker/STM32H743VITx_FLASH.ld \
            -Wl,--gc-sections $(MAP_FLAG) $(MEM_FLAG) \
            -Wl,--entry=Reset_Handler $(LINK_EXTRA)

LDLIBS   :=

# ------------------------------------------------------------------- sources
APP_SRCS := \
  Core/Src/startup_stm32h743xx.S \
  Core/Src/system_stm32h7xx.c \
  Core/Src/syscalls.c \
  Core/Src/libc_shim.c \
  Core/Src/mini_printf.c \
  Core/Src/clock.c \
  Core/Src/systick.c \
  Core/Src/gpio.c \
  Core/Src/spi.c \
  Core/Src/tim.c \
  Core/Src/lcd.c \
  Core/Src/board_lvgl.c \
  Core/Src/ui.c \
  Core/Src/error_handler.c \
  Core/Src/main.c

# ST HAL: only the modules enabled in Core/Inc/stm32h7xx_hal_conf.h
HAL_SRCS := \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_cortex.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_dma.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_dma_ex.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_exti.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_flash.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_flash_ex.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_gpio.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_pwr.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_pwr_ex.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_rcc.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_rcc_ex.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_spi.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_tim.c \
  Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_tim_ex.c

# LVGL: core + used modules + the ST7735 display driver
LVGL_DIR := third_party/lvgl/src
LVGL_SRCS := \
  $(wildcard $(LVGL_DIR)/core/*.c) \
  $(wildcard $(LVGL_DIR)/display/*.c) \
  $(wildcard $(LVGL_DIR)/draw/*.c) \
  $(wildcard $(LVGL_DIR)/draw/sw/*.c) \
  $(wildcard $(LVGL_DIR)/draw/sw/blend/*.c) \
  $(LVGL_DIR)/font/lv_binfont_loader.c \
  $(LVGL_DIR)/font/lv_font.c \
  $(LVGL_DIR)/font/lv_font_fmt_txt.c \
  $(LVGL_DIR)/font/lv_font_montserrat_8.c \
  $(LVGL_DIR)/font/lv_font_montserrat_16.c \
  $(LVGL_DIR)/font/lv_font_montserrat_20.c \
  $(LVGL_DIR)/libs/bin_decoder/lv_bin_decoder.c \
  $(wildcard $(LVGL_DIR)/layouts/*.c) \
  $(wildcard $(LVGL_DIR)/layouts/flex/*.c) \
  $(wildcard $(LVGL_DIR)/layouts/grid/*.c) \
  $(wildcard $(LVGL_DIR)/misc/*.c) \
  $(wildcard $(LVGL_DIR)/indev/*.c) \
  $(wildcard $(LVGL_DIR)/misc/cache/*.c) \
  $(wildcard $(LVGL_DIR)/misc/cache/class/*.c) \
  $(wildcard $(LVGL_DIR)/misc/cache/instance/*.c) \
  $(wildcard $(LVGL_DIR)/osal/*.c) \
  $(LVGL_DIR)/others/sysmon/lv_sysmon.c \
  $(wildcard $(LVGL_DIR)/stdlib/*.c) \
  $(wildcard $(LVGL_DIR)/stdlib/builtin/*.c) \
  $(wildcard $(LVGL_DIR)/themes/*.c) \
  $(wildcard $(LVGL_DIR)/themes/default/*.c) \
  $(wildcard $(LVGL_DIR)/themes/simple/*.c) \
  $(wildcard $(LVGL_DIR)/tick/*.c) \
  $(filter-out $(LVGL_DIR)/widgets/calendar/%,$(wildcard $(LVGL_DIR)/widgets/*/*.c)) \
  $(wildcard $(LVGL_DIR)/drivers/display/lcd/*.c) \
  $(wildcard $(LVGL_DIR)/drivers/display/st7735/*.c) \
  $(LVGL_DIR)/lv_init.c

SRCS := $(APP_SRCS) $(HAL_SRCS) $(LVGL_SRCS)

# object files: keep the directory structure inside build/
OBJS := $(addprefix $(BUILD)/,$(SRCS:.c=.o))
OBJS := $(OBJS:.S=.o)

DEPS := $(OBJS:.o=.d)
vpath %.c .
vpath %.S .

# -------------------------------------------------------------------- rules
.PHONY: all clean flash size info

all: $(BUILD)/$(TARGET).hex $(BUILD)/$(TARGET).bin
	@echo "--- $(TARGET).hex / $(TARGET).bin ready in $(BUILD)/ ($(TOOLCHAIN_NOTE))"

$(BUILD)/$(TARGET).elf: $(OBJS) linker/STM32H743VITx_FLASH.ld
	@mkdir -p $(dir $@)
	$(LINK) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD)/$(TARGET).hex: $(BUILD)/$(TARGET).elf
	$(OBJCOPY_HEX) $(BUILD)/$(TARGET).elf $@

$(BUILD)/$(TARGET).bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY_BIN) $(BUILD)/$(TARGET).elf $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.S
	@mkdir -p $(dir $@)
	$(CC) $(DEFS) -g3 $(AS_CPU) -c $< -o $@

clean:
	rm -rf $(BUILD)

size: $(BUILD)/$(TARGET).elf
	$(SIZE) $<

# flash with STM32CubeProgrammer CLI (or SWD via OpenOCD, see README)
flash: $(BUILD)/$(TARGET).hex
	STM32_Programmer_CLI -c port=SWD -w $< -v -rst

info:
	@echo "toolchain : $(TOOLCHAIN_NOTE)"
	@echo "sources   : $(words $(SRCS)) files"
	@echo "objects   : $(words $(OBJS))"

-include $(DEPS)
