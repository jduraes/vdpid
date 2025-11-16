/*
 * vdpid.c - VDP Chip Identifier for RC2014/CP/M
 * Detects and identifies V9938, V9958, and TMS9918A VDP chips.
 * Copyright (c) 2025 Joao Miguel Duraes
 * Licensed under the MIT License - see LICENSE file for details.
 *
 * Compile with: zcc +cpm -SO3 --opt-code-size -create-app vdpid.c -o vdpid
 */

#include <arch/z80.h>
#include <stdio.h>

void print(const char *s) {
    while (*s) {
        if (*s == '\n') putchar('\r');
        putchar(*s++);
    }
}

void puthex(unsigned char val) {
    const char hex[] = "0123456789ABCDEF";
    putchar(hex[val >> 4]);
    putchar(hex[val & 0x0F]);
}

void putdec(unsigned char val) {
    if (val >= 100) putchar('0' + val / 100);
    if (val >= 10) putchar('0' + (val / 10) % 10);
    putchar('0' + val % 10);
}

#define VDP_DATA    0x98
#define VDP_CMD     0x99
#define VDP_STATUS  0x99

// Read VDP status register
unsigned char vdp_read_status(void) {
    return z80_inp(VDP_STATUS);
}

// Set VDP register
void vdp_set_register(unsigned char reg, unsigned char value) {
    z80_outp(VDP_CMD, value);
    z80_outp(VDP_CMD, 0x80 | reg);
}

// Check if VDP is present
unsigned char vdp_detect(void) {
    unsigned char s0, s1;
    
    // Read status register twice - real VDP clears bit 7 (F flag) on first read
    s0 = z80_inp(VDP_STATUS);
    s1 = z80_inp(VDP_STATUS);
    
    // If readings are identical, likely no VDP (floating bus)
    if (s0 == s1) return 0;
    
    // Check if bit 7 changed between reads (VDP clears F flag)
    if ((s0 & 0x80) && !(s1 & 0x80)) return 1;
    
    return 0;
}

// Read VDP status register 1 (ID register)
unsigned char vdp_read_status1(void) {
    unsigned char id;
    
    // Select status register 1 (register 15)
    vdp_set_register(15, 1);
    
    // Read status register (now pointing to S#1)
    id = z80_inp(VDP_STATUS);
    
    // Reset back to status register 0
    vdp_set_register(15, 0);
    
    return id;
}

int main(void) {
    unsigned char chip_id, n;
    const char* label = "VDP Chip Identifier v0.1.0";
    const char *p;
	
    print(label); putchar('\r'); putchar('\n');
    for (p = label; *p; p++) putchar('=');
    print("\n\n(c)2025 Joao Miguel Duraes - released under MIT License\n\n");
    
    if (!vdp_detect()) {
        print("ERROR: No VDP detected at ports 0x98/0x99\n");
        print("Please check your hardware configuration.\n");
        return 1;
    }
    
    chip_id = vdp_read_status1();
    
    print("Status Register 1 value: 0x");
    puthex(chip_id);
    print(" (binary: ");
    for (n = 7; n != 255; n--) {
        putchar((chip_id & (1 << n)) ? '1' : '0');
    }
    print(")\n");
    print("Bit 1: ");
    putchar((chip_id & 0x02) ? '1' : '0');
    print(" Bit 2: ");
    putchar((chip_id & 0x04) ? '1' : '0');
    print("\n\n");
    
    // V9958 appears to set bit 2 (0x04) instead of bit 1 (0x02)
    if ((chip_id & 0x04) == 0x04) {
        print("Detected: V9958\n");
        print("Features:\n");
        print("- 512x212 max resolution\n");
        print("- YJK modes (19,268 colours)\n");
        print("- Horizontal scrolling\n");
        print("- Compatible with MSX2+/turboR\n");
    } else if ((chip_id & 0x02) == 0x02) {
        print("Detected: V9938 (or V9958 variant)\n");
        print("Features:\n");
        print("- 512x212 max resolution\n");
        print("- Compatible with MSX2\n");
    } else {
        print("Detected: V9938 or TMS9918A\n");
        print("Features:\n");
        print("- 512x212 max resolution\n");
        print("- No YJK colour modes\n");
        print("- Compatible with MSX2\n");
    }
    
    putchar('\r'); putchar('\n');
    return 0;
}
