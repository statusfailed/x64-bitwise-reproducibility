# x64 bitwise reproducibility

This repository demonstrates x64 floating-point instructions which do not have
bitwise identical results across different CPUs.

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
