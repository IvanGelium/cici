#include "base.h"

[[maybe_unused]] static inline i32 temp_to_celsius(u8 t) {
  if (t < 40)
    return -273 + (i32)t * 7; // -273 .. -7 °C
  if (t <= 150)
    return -5 + ((i32)t - 40); // -5 .. +105 °C (шаг 1°C!)
  if (t <= 210)
    return 105 + ((i32)t - 150) * 20; // 125 .. 1305 °C (шаг 20°C)
  return 1305 + ((i32)t - 210) * 415; // 1720 .. 19980 °C (шаг 415°C)
}

[[maybe_unused]] static inline u8 celsius_to_temp(i32 c) {
  if (c <= -273)
    return 0;
  if (c < -5)
    return (u8)((c + 273) / 7);
  if (c <= 105)
    return (u8)(40 + (c + 5));
  if (c <= 1305)
    return (u8)(150 + (c - 105) / 20);
  if (c >= 19980)
    return 255;
  return (u8)(210 + (c - 1305) / 415);
}

// Удобные константы комнатной температуры
#define TEMP_BYTE_FREEZE 45 // 0 °C
#define TEMP_BYTE_ROOM 65   // 20 °C
#define TEMP_BYTE_BOIL 145  // 100 °C