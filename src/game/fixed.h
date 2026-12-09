#pragma once
#include "base.h"
#include <stdint.h>

typedef i32 fixed_t;
typedef i64 fixed64_t;

fixed_t fp_from_int(i32 v);

fixed_t fp_from_f32(float v);

int32_t fp_to_int(fixed_t v);

float fp_to_f32(fixed_t v);

fixed_t fp_mul(fixed_t a, fixed_t b);

fixed_t fp_div(fixed_t a, fixed_t b);
