// game/types.h
#pragma once
#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include "base.h"
#include "engine/arena.h"
// #include "sokol/sokol_gfx.h"
#include "types/enums.h"
#include "types/macro_sim.h"
#include "types/meta.h"
#include "ui.h"

// Статическое описание материала (лежит в константной таблице MATERIAL_DEFS)
typedef struct {
  const char *name;
  MaterialState state;
  u8 density;      // Плотность (0..255): песок тонет в воде, дым всплывает
  u8 flammability; // Шанс возгорания (0..255)
  u32 flags;       // Битовые флаги (MAT_FLAG_*)
  u32 base_color;  // Базовый цвет RGBA (0xAABBGGRR)
} MaterialDef;

// ============================================================================
// 2. ПОДСИСТЕМЫ И КОРНЕВОЙ APP
// ============================================================================

typedef struct {
  int placeholder;
} AppConfig;

typedef struct {
  int placeholder;
} SaveProfile;

typedef struct {
  struct nk_font *font_regular;   // Обычный текст интерфейса
  struct nk_font *font_menu_bold; // Жирный крупный шрифт для меню и лого
} RenderFonts;

typedef struct {
  u32 room_idx;
  f32 x;
  f32 y;
} CameraTarget;

typedef struct {
  CameraTarget target;
  bool follow_player;
  f32 anchor_x;
  f32 anchor_y;
  f32 offset_x;
  f32 offset_y;
  f32 zoom;
} Camera;

typedef struct {
  RenderFonts fonts;
  Camera camera;
} RenderState;

typedef struct {
  i32 width;
  i32 height;    // sapp_height()
  f32 width_f;   // sapp_widthf() (удобно для рендера, чтобы не кастить каждый
                 // раз)
  f32 height_f;  // sapp_heightf()
  f32 dpi_scale; // sapp_dpi_scale()
  double raw_dt; // Реальное время кадра с ограничением (clamp до 0.1f)
  double render_dt; // Сглаженное время кадра из sapp
  double alpha;     // Остаток аккумулятора для интерполяции рендера
  u64 frame_count; // Счётчик отрендеренных кадров (для шейдеров, мерцания огня)
} WindowState;

typedef struct App {
  mem_arena *perm_arena;
  u64 last_time;
  f32 state_timer;
  double accumulator;
  bool rewind_held;
  WindowState window;
  AppState state;
  bool is_focused;

  PlayerInput raw_input;

  // Основные подсистемы
  AppConfig config;    // Настройки (клавиши, звук, видео)
  SaveProfile profile; // Прогресс игрока / сейв
  Session session;     // Текущая игровая сессия -> мета -> данж -> комнаты
  RenderState render;  // Ресурсы рендера (шейдеры, текстуры, камера)
} App;

#endif
