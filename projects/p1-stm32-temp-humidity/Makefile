# STM32F103C8T6 (Blue Pill) 编译配置
TARGET   = temp_humidity_monitor
MCU      = cortex-m3
CPU      = -mcpu=$(MCU) -mthumb
FPU      = -mfloat-abi=soft
DEFS     = -DSTM32F103x6

CC       = arm-none-eabi-gcc
AS       = arm-none-eabi-as
LD       = arm-none-eabi-gcc
OBJCOPY  = arm-none-eabi-objcopy
SIZE     = arm-none-eabi-size

SRC_DIR  = firmware/Core/Src
INC_DIR  = firmware/Core/Inc
BUILD    = build

CFLAGS   = $(CPU) $(FPU) $(DEFS) -O2 -g -Wall -Wextra \
           -I$(INC_DIR) \
           -ffunction-sections -fdata-sections \
           -nostartfiles
LDFLAGS  = $(CPU) -T STM32F103C8Tx_FLASH.ld \
           -Wl,--gc-sections -nostartfiles

SRCS     = $(wildcard $(SRC_DIR)/*.c)
OBJS     = $(patsubst $(SRC_DIR)/%.c,$(BUILD)/%.o,$(SRCS))

.PHONY: all clean flash

all: $(TARGET).bin $(TARGET).hex
	$(SIZE) $(TARGET).elf

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.o: $(SRC_DIR)/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS)
	$(LD) $(LDFLAGS) $^ -o $@

%.bin: %.elf
	$(OBJCOPY) -O binary $< $@

%.hex: %.elf
	$(OBJCOPY) -O ihex $< $@

flash: $(TARGET).bin
	st-flash write $(TARGET).bin 0x08000000

clean:
	rm -rf $(BUILD) $(TARGET).elf $(TARGET).bin $(TARGET).hex
