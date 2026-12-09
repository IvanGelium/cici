#pragma once

#include "base.h" // u32, u64, i32

// Состояние генератора (всего 16 байт, кладется прямо в GameState)
typedef struct {
  u64 state;
  u64 inc;
} pcg32_rng;

// Инициализация генератора по сиду и номеру потока (stream_id, обычно 1)
void rng_seed(pcg32_rng *rng, u64 seed, u64 stream_id);

// Случайное число u32 от 0 до UINT32_MAX
u32 rng_u32(pcg32_rng *rng);

// Случайное целое число в диапазоне [min, max] включительно (без перекосов!)
i32 rng_range(pcg32_rng *rng, i32 min, i32 max);

// Случайный шанс в процентах (например, rng_chance(&rng, 25) вернет true в 25%
// случаев)
bool rng_chance(pcg32_rng *rng, u32 percent);

u64 generate_session_seed(void);
