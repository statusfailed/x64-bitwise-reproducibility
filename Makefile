CC = gcc
CFLAGS = -O0 -msse -msse2 -msse3 -msse4.1 -Wall
STATIC_CFLAGS = -O0 -msse -msse2 -msse3 -msse4.1 -Wall -ffreestanding -fno-stack-protector -fno-pie -mstackrealign -nostdlib -nostartfiles -nodefaultlibs
STATIC_LDFLAGS = -static -no-pie
TARGET = main
STATIC_TARGET = main.static
BF16_CFLAGS = -O0 -mavx512bf16 -mavx512vl -mavx512f -Wall
BF16_STATIC_CFLAGS = -O0 -mavx512bf16 -mavx512vl -mavx512f -Wall -ffreestanding -fno-stack-protector -fno-pie -mstackrealign -nostdlib -nostartfiles -nodefaultlibs
BF16_TARGET = VDPBF16PS
BF16_STATIC_TARGET = VDPBF16PS.static

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) -o $(TARGET) main.c

static: $(STATIC_TARGET)

$(STATIC_TARGET): static.c
	$(CC) $(STATIC_CFLAGS) $(STATIC_LDFLAGS) -o $(STATIC_TARGET) static.c

vdpbf16ps: $(BF16_TARGET)

$(BF16_TARGET): VDPBF16PS.c
	$(CC) $(BF16_CFLAGS) -o $(BF16_TARGET) VDPBF16PS.c

vdpbf16ps-static: $(BF16_STATIC_TARGET)

$(BF16_STATIC_TARGET): VDPBF16PS-static.c
	$(CC) $(BF16_STATIC_CFLAGS) $(STATIC_LDFLAGS) -o $(BF16_STATIC_TARGET) VDPBF16PS-static.c

clean:
	rm -f $(TARGET) $(STATIC_TARGET) $(BF16_TARGET) $(BF16_STATIC_TARGET)

.PHONY: all static vdpbf16ps vdpbf16ps-static clean
