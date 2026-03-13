# x64 bitwise reproducibility

This repository **does not** demonstrate x64 floating-point instructions which do not have
bitwise identical results across different CPUs.

(this was the author being dumb, and compiling with -O2. Fixing this now...)

# Examples

## Example 1: Inf Subtraction

The simplest example is

    inf - inf

In the [IEEE 754 spec](https://www.ime.unicamp.br/~biloti/download/ieee_754-1985.pdf)
this is only specified to be "A quiet NaN".
However, multiple encodings of quiet NaNs exist, so the exact bit
representation of this value can vary across platforms.


## Example 2: AVX Inf Subtraction

The second example is a fancier version of the first, but done with AVX addition of `inf` and `-inf` using `_mm_add_ps`.

# Results

On an **AMD EPYC**:

    >cat /proc/cpuinfo | head
    ⋯ snip⋯
    model name      : AMD EPYC 7713 64-Core Processor
    ⋯ snip⋯

    >./main
    Inf Subtraction: 0x7fc00000
    AVX Inf Addition: 0x7fc00000 0x7fc00000 0x7fc00000 0x7fc00000

On an **AI MAX+ PRO 395**

    >cat /proc/cpuinfo | head
    ⋯ snip⋯
    model name      : AMD RYZEN AI MAX+ PRO 395 w/ Radeon 8060S
    ⋯ snip⋯

    >./main
    Inf Subtraction: 0xffc00000
    AVX Inf Addition: 0xffc00000 0xffc00000 0xffc00000 0xffc00000
