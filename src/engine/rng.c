#include "rng.h"

u32 rng_u32(pcg32_rng *rng) {
  u64 oldstate = rng->state;
  // Линейный конгруэнтный шаг (64-битный)
  rng->state = oldstate * 6364136223846793005ULL + rng->inc;
  // Перемешивание битов (XSH-RR) для высокого качества случайности
  u32 xorshifted = (u32)(((oldstate >> 18u) ^ oldstate) >> 27u);
  u32 rot = (u32)(oldstate >> 59u);
  return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}

void rng_seed(pcg32_rng *rng, u64 seed, u64 stream_id) {
  rng->state = 0U;
  rng->inc = (stream_id << 1u) | 1u;
  rng_u32(rng);
  rng->state += seed;
  rng_u32(rng);
}

i32 rng_range(pcg32_rng *rng, i32 min, i32 max) {
  if (min >= max) {
    return min;
  }
  u32 span = (u32)(max - min) + 1u;
  // Алгоритм Лемайра (Lemire's method) — быстрый диапазон без медленного
  // деления и bias
  u64 m = (u64)rng_u32(rng) * (u64)span;
  u32 l = (u32)m;
  if (l < span) {
    u32 t = -span % span;
    while (l < t) {
      m = (u64)rng_u32(rng) * (u64)span;
      l = (u32)m;
    }
  }
  return min + (i32)(m >> 32);
}

bool rng_chance(pcg32_rng *rng, u32 percent) {
  if (percent == 0)
    return false;
  if (percent >= 100)
    return true;
  return rng_range(rng, 1, 100) <= (i32)percent;
}
