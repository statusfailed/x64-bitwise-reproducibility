# minimal-bitwise-reproducibility

This repo demonstrates a floating-point SIMD instruction whose **numeric
behavior is valid** but whose **exact output bits can differ** across
CPUs/toolchains.

## Task

Find an instruction/input combination that is likely to produce bitwise differences on different platforms.

This project uses AVX `VDPPS` via `_mm256_dp_ps` with carefully chosen NaN inputs to trigger those differences.

`VDPPS` is the VEX-encoded AVX form of the dot-product instruction. In the 256-bit form, it computes two independent 128-bit dot products, one in each half of the `ymm` register. This repro reports the low 32-bit result from lane 0.

## Why this can differ bitwise

`VDPPS` computes dot products from lane-wise multiplies and adds. If any participating lane is NaN, the corresponding result lane becomes NaN.

For IEEE-754 NaNs, the standard allows implementation latitude:

- Which NaN operand "wins" when multiple NaNs are involved
- Whether signaling NaNs are quieted and how payload bits are transformed
- Whether a canonical NaN is produced instead of preserving payload/sign

So two compliant implementations can both return NaN, but with different payload/sign bits. That is exactly the kind of bitwise non-reproducibility this repo is built to expose.

## Files

- `main.c`: normal dynamically linked test program
- `static.c`: fully static, libc-free test program (`_start` + Linux syscalls)
- `Makefile`: builds both variants

## Build and run

Dynamic version:

```sh
make
./main
```

Static version:

```sh
make static
./main.static
```

Inspect linkage:

```sh
ldd ./main
ldd ./main.static
```

Expected:

- `main` is dynamically linked (typically shows `libc.so.6`)
- `main.static` is fully static (`not a dynamic executable`)

## What output means

Both binaries print:

```text
bits_of_vdpps(a, b) = 0xXXXXXXXX
```

`0xXXXXXXXX` is the raw 32-bit pattern of lane 0 after `VDPPS`.
Run on different platforms/CPUs and compare this hex value to detect bitwise differences.
