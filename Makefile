TARGET = firmware
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

MCU = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS = $(MCU) -DSTM32F401xC -IInc -Wall -g -O1 -ffunction-sections -fdata-sections

LDSCRIPT = STM32F401CCUX_FLASH.ld
LDFLAGS = $(MCU) -T$(LDSCRIPT) --specs=nosys.specs -Wl,--gc-sections

C_SRCS = $(wildcard Src/*.c)
S_SRCS = $(wildcard Startup/*.s)
OBJS = $(C_SRCS:Src/%.c=build/%.o) $(S_SRCS:Startup/%.s=build/%.o)

all: build/$(TARGET).bin

build/%.o: Src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: Startup/%.s
	$(CC) $(MCU) -c $< -o $@

build/$(TARGET).elf: $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

build/$(TARGET).bin: build/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

flash: all
	st-flash --reset write build/$(TARGET).bin 0x08000000

clean:
	rm -rf build/*

.PHONY: all flash clean
