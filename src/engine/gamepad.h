#ifndef GAMEPAD_H
#define GAMEPAD_H

#include "base.h"

typedef struct {
  bool connected;

  // Кнопки (раскладка Xbox / PlayStation)
  bool a;  // Крест / A (обычно прыжок)
  bool b;  // Круг / B (обычно рывок)
  bool x;  // Квадрат / X
  bool y;  // Треугольник / Y
  bool lb; // L1
  bool rb; // R1
  bool dpad_up;
  bool dpad_down;
  bool dpad_left;
  bool dpad_right;

  // Стики (уже с мертвой зоной, диапазон -1000 .. +1000)
  i16 stick_lx;
  i16 stick_ly;
  i16 stick_rx;
  i16 stick_ry;

  // Триггеры (0 .. 255)
  u8 trigger_l;
  u8 trigger_r;
} GamepadState;

// Опросить геймпад под индексом 0..3
GamepadState gamepad_poll(u32 pad_index);

#endif // GAMEPAD_H
