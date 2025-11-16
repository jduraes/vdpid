# VDPID - VDP Chip Identifier for RC2014/CP/M

VDPID is a small utility for RC2014 and other CP/M systems that detects and identifies the Video Display Processor (VDP) chip installed in the system. It currently supports detection of V9938, V9958, and TMS9918A-compatible chips using a VDP mapped at the standard MSX-like I/O ports.

## Features

- Detects presence of a VDP on I/O ports `0x98` (data) and `0x99` (control)
- Identifies common VDP chips:
  - Yamaha V9938
  - Yamaha V9958
  - Texas Instruments TMS9918A (and compatible clones)
- Displays chip capabilities and features
- Runs under CP/M on RC2014 and similar Z80-based systems
- Built with [z88dk](https://github.com/z88dk/z88dk) targeting CP/M

## Hardware Requirements

- RC2014 or compatible Z80-based system capable of running CP/M
- VDP card or module with its I/O ports mapped as:
  - Data port: `0x98`
  - Control port: `0x99`
- A CP/M-compatible console/terminal to view the program output

## Build Instructions

### Prerequisites

- [z88dk](https://github.com/z88dk/z88dk) installed and available in your `PATH`
- A host system capable of building CP/M binaries with z88dk

### Building with Make

From the project directory:

```sh
make
```

This will produce a CP/M executable `vdpid.com` suitable for transfer to your RC2014/CP/M system.

### Building manually with z88dk

If you prefer to build without `make`, you can run:

```sh
zcc +cpm -SO3 --opt-code-size -create-app vdpid.c -o vdpid
```

The resulting file will be named `vdpid.com`.

## Usage

1. Copy `vdpid.com` to your CP/M system.
2. At the CP/M prompt, run:

```text
A>vdpid
```

3. The program will:
   - Probe the VDP control and data ports (`0x99` and `0x98`)
   - Display whether a VDP was detected
   - Show the detected VDP type (V9938, V9958, or TMS9918A)
   - List the features supported by the detected chip

### Example Output

```text
VDP Chip Identifier v0.1.0
===========================

(c)2025 Joao Miguel Duraes - released under MIT License

Status Register 1 value: 0x02 (binary: 00000010)
Bit 1: 1 Bit 2: 0

Detected: V9938 (or V9958 variant)
Features:
- 512x212 max resolution
- Compatible with MSX2
```

### Exit Codes

- `0` – VDP successfully detected and identified
- `1` – No VDP detected (error)

## License

This project is licensed under the [MIT License](LICENSE).

Copyright (c) 2025 Joao Miguel Duraes
