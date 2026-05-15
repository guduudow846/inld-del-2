MCU     = atmega328p
F_CPU   = 16000000UL

TARGET  = app
BUILD_DIR = build

CC      = avr-gcc
OBJCOPY = avr-objcopy
SIZE    = avr-size
AVRDUDE = avrdude

PROGRAMMER = arduino
PORT       = COM4
BAUD       = 115200

CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=c11 \
         -Iinclude -Ihal \
         -Idrivers/gpio \
         -Idrivers/uart \
         -Idrivers/millis \
         -Idrivers/spi \
         -Idrivers/servo \
         -Idrivers/buzzer \
         -Idrivers/shift_register \
         -Idrivers/led \
         -Idrivers/mfrc522 \
         -Idrivers/ds1307 \
         -Idrivers/keypad \
         -Idrivers/twi \
         -Isrc

SRCS = \
    src/main.c \
    src/app.c \
    drivers/gpio/gpio.c \
    drivers/uart/uart.c \
    drivers/uart/ring_buffer.c \
    drivers/millis/millis.c \
    drivers/spi/spi.c \
    drivers/servo/servo.c \
    drivers/buzzer/buzzer.c \
    drivers/shift_register/shift_register.c \
    drivers/led/led.c \
    drivers/mfrc522/mfrc522.c \
    drivers/ds1307/ds1307.c \
    drivers/twi/twi.c \
    drivers/keypad/keypad.c

OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)

ELF  = $(BUILD_DIR)/$(TARGET).elf
HEX  = $(BUILD_DIR)/$(TARGET).hex
MAP  = $(BUILD_DIR)/$(TARGET).map

all: $(HEX)

$(HEX): $(ELF)
	$(OBJCOPY) -O ihex -R .eeprom $< $@
	$(SIZE) $<

$(ELF): $(OBJS)
	$(CC) $(CFLAGS) -Wl,-Map=$(MAP) -o $@ $^

$(BUILD_DIR)/%.o: %.c
	@if not exist "$(dir $@)" mkdir "$(dir $@)"
	$(CC) $(CFLAGS) -c $< -o $@

flash: $(HEX)
	$(AVRDUDE) -c $(PROGRAMMER) -p m328p -P $(PORT) -b $(BAUD) -U flash:w:$(HEX):i

clean:
	@if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)

.PHONY: all clean flash