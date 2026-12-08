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
  RenderFonts fonts;
} RenderState;

typedef struct App {
  mem_arena *perm_arena;
  u64 last_time;
  f32 state_timer;
  double accumulator;
  bool rewind_held;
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
