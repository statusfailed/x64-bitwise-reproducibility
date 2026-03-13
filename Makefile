CC = gcc
CFLAGS = -O0 -msse -msse2 -msse3 -msse4.1 -Wall
STATIC_CFLAGS = -O0 -msse -msse2 -msse3 -msse4.1 -Wall -ffreestanding -fno-stack-protector -fno-pie -mstackrealign -nostdlib -nostartfiles -nodefaultlibs
STATIC_LDFLAGS = -static -no-pie
TARGET = main
STATIC_TARGET = main.static

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) -o $(TARGET) main.c

static: $(STATIC_TARGET)

$(STATIC_TARGET): static.c
	$(CC) $(STATIC_CFLAGS) $(STATIC_LDFLAGS) -o $(STATIC_TARGET) static.c

clean:
	rm -f $(TARGET) $(STATIC_TARGET)

.PHONY: all static clean
