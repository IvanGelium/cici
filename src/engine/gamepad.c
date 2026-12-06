#include "gamepad.h"
#include <math.h> // fabsf

// Убираем дребезг стика в центре (мертвая зона ~15%)
[[maybe_unused]] static i16 apply_deadzone(f32 value) {
  const f32 deadzone = 0.15f;
  if (fabsf(value) < deadzone) {
    return 0;
  }
  // Плавно растягиваем оставшийся диапазон [0.15 .. 1.0] в [0 .. 1000]
  f32 sign = (value > 0.0f) ? 1.0f : -1.0f;
  f32 normalized = (fabsf(value) - deadzone) / (1.0f - deadzone);
  if (normalized > 1.0f)
    normalized = 1.0f;
  return (i16)(sign * normalized * 1000.0f);
}

#if defined(__EMSCRIPTEN__)
// --- РЕАЛИЗАЦИЯ ДЛЯ БРАУЗЕРА (WASM) ---
#include <emscripten/html5.h>

GamepadState gamepad_poll(u32 pad_index) {
  GamepadState out = {0};

  // В браузере обязательно нужно дернуть эту функцию, чтобы обновить снапшот
  if (emscripten_sample_gamepad_data() != EMSCRIPTEN_RESULT_SUCCESS) {
    return out;
  }

  EmscriptenGamepadEvent ge;
  if (emscripten_get_gamepad_status((int)pad_index, &ge) !=
          EMSCRIPTEN_RESULT_SUCCESS ||
      !ge.connected) {
    return out;
  }

  out.connected = true;
  // Стандартный маппинг W3C Standard Gamepad (подходит для Xbox, DualSense,
  // Switch Pro)
  if (ge.numButtons > 0)
    out.a = ge.digitalButton[0];
  if (ge.numButtons > 1)
    out.b = ge.digitalButton[1];
  if (ge.numButtons > 2)
    out.x = ge.digitalButton[2];
  if (ge.numButtons > 3)
    out.y = ge.digitalButton[3];
  if (ge.numButtons > 4)
    out.lb = ge.digitalButton[4];
  if (ge.numButtons > 5)
    out.rb = ge.digitalButton[5];
  if (ge.numButtons > 6)
    out.trigger_l = (u8)(ge.analogButton[6] * 255.0);
  if (ge.numButtons > 7)
    out.trigger_r = (u8)(ge.analogButton[7] * 255.0);
  if (ge.numButtons > 12)
    out.dpad_up = ge.digitalButton[12];
  if (ge.numButtons > 13)
    out.dpad_down = ge.digitalButton[13];
  if (ge.numButtons > 14)
    out.dpad_left = ge.digitalButton[14];
  if (ge.numButtons > 15)
    out.dpad_right = ge.digitalButton[15];

  if (ge.numAxes > 0)
    out.stick_lx = apply_deadzone((f32)ge.axis[0]);
  if (ge.numAxes > 1)
    out.stick_ly = apply_deadzone((f32)ge.axis[1]);
  if (ge.numAxes > 2)
    out.stick_rx = apply_deadzone((f32)ge.axis[2]);
  if (ge.numAxes > 3)
    out.stick_ry = apply_deadzone((f32)ge.axis[3]);

  return out;
}

#elif defined(_WIN32)
// --- РЕАЛИЗАЦИЯ ДЛЯ WINDOWS (XInput) ---
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <xinput.h>
#pragma comment(lib, "xinput.lib")

GamepadState gamepad_poll(u32 pad_index) {
  GamepadState out = {0};
  if (pad_index >= 4)
    return out;

  XINPUT_STATE state;
  if (XInputGetState(pad_index, &state) != ERROR_SUCCESS) {
    return out;
  }

  out.connected = true;
  WORD b = state.Gamepad.wButtons;
  out.a = (b & XINPUT_GAMEPAD_A) != 0;
  out.b = (b & XINPUT_GAMEPAD_B) != 0;
  out.x = (b & XINPUT_GAMEPAD_X) != 0;
  out.y = (b & XINPUT_GAMEPAD_Y) != 0;
  out.lb = (b & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0;
  out.rb = (b & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
  out.dpad_up = (b & XINPUT_GAMEPAD_DPAD_UP) != 0;
  out.dpad_down = (b & XINPUT_GAMEPAD_DPAD_DOWN) != 0;
  out.dpad_left = (b & XINPUT_GAMEPAD_DPAD_LEFT) != 0;
  out.dpad_right = (b & XINPUT_GAMEPAD_DPAD_RIGHT) != 0;

  out.trigger_l = state.Gamepad.bLeftTrigger;
  out.trigger_r = state.Gamepad.bRightTrigger;

  // Нормализуем [-32768 .. 32767] в [-1.0 .. 1.0] и применяем мертвую зону
  // На Windows ось Y у стика инвертирована (вверх = положительное),
  // переворачиваем под экранные координаты
  out.stick_lx = apply_deadzone((f32)state.Gamepad.sThumbLX / 32767.0f);
  out.stick_ly = apply_deadzone(-(f32)state.Gamepad.sThumbLY / 32767.0f);
  out.stick_rx = apply_deadzone((f32)state.Gamepad.sThumbRX / 32767.0f);
  out.stick_ry = apply_deadzone(-(f32)state.Gamepad.sThumbRY / 32767.0f);

  return out;
}

#else
// --- ЗАГЛУШКА ДЛЯ LINUX / MACOS (добавим при сборке под эти ОС) ---
GamepadState gamepad_poll(u32 pad_index) {
  (void)pad_index;
  return (GamepadState){0};
}
#endif
