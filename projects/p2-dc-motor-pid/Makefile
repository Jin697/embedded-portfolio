TARGET    = dc_motor_pid
MCU       = cortex-m4
CPU       = -mcpu=$(MCU) -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16
DEFS      = -DSTM32F407xx

CC        = arm-none-eabi-gcc
OBJCOPY   = arm-none-eabi-objcopy
SIZE      = arm-none-eabi-size

SRC_DIR   = firmware/Core/Src
INC_DIR   = firmware/Core/Inc
BUILD     = build

CFLAGS    = $(CPU) $(DEFS) -O2 -g -Wall -I$(INC_DIR) -ffunction-sections -fdata-sections
LDFLAGS   = $(CPU) -T STM32F407VGTx_FLASH.ld -Wl,--gc-sections

SRCS      = $(wildcard $(SRC_DIR)/*.c)
OBJS      = $(patsubst $(SRC_DIR)/%.c,$(BUILD)/%.o,$(SRCS))

.PHONY: all clean flash

all: $(TARGET).bin
	$(SIZE) $(TARGET).elf

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.o: $(SRC_DIR)/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS)
	$(LD) $(LDFLAGS) $^ -o $@

%.bin: %.elf
	$(OBJCOPY) -O binary $< $@

flash: $(TARGET).bin
	st-flash write $(TARGET).bin 0x08000000

clean:
	rm -rf $(BUILD) $(TARGET).elf $(TARGET).bin
