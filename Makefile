# VDPID - VDP Chip Identifier for RC2014/CP/M
# Build using z88dk for CP/M target

ZCC = zcc
ZCCFLAGS = +cpm -SO3 --opt-code-size -create-app
SRC = vdpid.c
OUT = vdpid

all: vdpid.com

vdpid.com: $(SRC)
	$(ZCC) $(ZCCFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f *.bin *.ihx *_CODE.bin *_DATA.bin *_BSS.bin vdpid vdpid.com

.PHONY: all clean
