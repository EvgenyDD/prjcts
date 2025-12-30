CC = avr-gcc
SZ = avr-size
OBJCOPY = avr-objcopy
DUDE = C:\cvavr\avrdudeprog33\avrdude

CFLAGS = -Wall -Os -mmcu=attiny10 -DF_CPU=1000000 -std=gnu99 -g
OBJFLAGS = -j .text -j .data -O ihex
DUDEFLAGS = -p t10 -c usbasp

OBJECTS = main.o

all: main.hex

clean:
	$(RM) *.o *.hex *.elf

%.hex: %.elf
	$(OBJCOPY) --change-section-lma .eeprom=0 $(OBJFLAGS) $< $@

main.elf: $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@

%.o: %.c	
	$(CC) $(CFLAGS) -c $< -o $@
	@$(SZ) $@

%.o: %.S
	$(CC) $(CFLAGS) -x assembler-with-cpp -c $< -o $@

flash: main.hex
	$(DUDE) $(DUDEFLAGS) -U flash:w:$< -F