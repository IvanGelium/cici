#pragma once
#include <stdint.h>

typedef int32_t fixed_t;
typedef int64_t fixed64_t;

fixed_t fp_from_int(int32_t v);

fixed_t fp_from_f32(float v);

int32_t fp_to_int(fixed_t v);

float fp_to_f32(fixed_t v);

fixed_t fp_mul(fixed_t a, fixed_t b);

fixed_t fp_div(fixed_t a, fixed_t b);
