#pragma once

#define _CRT_SECURE_NO_WARNINGS
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t u8;
typedef size_t usize;

typedef void bfi_func(const char *source, usize length, u8 *tape);

extern const char *calc_e, *factorize, *mandelbrot;
