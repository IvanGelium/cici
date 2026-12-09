#include "game/render/logo.h"
#include "engine/logger.h"
#include "engine/render.h"

void render_push_logo(App *app) {

  const f32 total_duration = 3.0f;
  const f32 fade_duration = 1.0f; // 1 сек фейд-ин, 1 сек пауза, 1 сек фейд-аут

  if (app->state_timer >= total_duration) {
    app->state = SCREEN_MAIN_MENU;
    app->state_timer = 0.0;
    return;
  }

  f32 t = (f32)app->state_timer;
  f32 alpha = 1.0f;

  if (t < fade_duration) {
    // Фаза 1: Fade In (от 0.0 до 1.0)
    alpha = t / fade_duration;
  } else if (t > (total_duration - fade_duration)) {
    // Фаза 3: Fade Out (от 1.0 до 0.0)
    alpha = (total_duration - t) / fade_duration;
  }

  // Защита от выхода за границы [0.0f ... 1.0f]
  if (alpha < 0.0f)
    alpha = 0.0f;
  if (alpha > 1.0f)
    alpha = 1.0f;

  // Плавность (smoothstep), чтобы анимация не выглядела
  // линейно-роботизированной
  alpha = alpha * alpha * (3.0f - 2.0f * alpha);

  f32 screen_w = (f32)sapp_width();
  f32 screen_h = (f32)sapp_height();

  // 1. Чёрный фон во весь экран
  render_push_quad(
      (QuadInstance){
          .pos = {0.0f, 0.0f},
          .size = {screen_w, screen_h},
          .uv = {0.0f, 0.0f, 1.0f, 1.0f},
          .color = {0.0f, 0.0f, 0.0f, 1.0f},
      },
      LAYER_FG_2);

  // 2. Жёлтый квадрат по центру с текущей прозрачностью
  f32 logo_size = 128.0f;
  render_push_quad(
      (QuadInstance){
          .pos = {(screen_w - logo_size) * 0.5f, (screen_h - logo_size) * 0.5f},
          .size = {logo_size, logo_size},
          .uv = {0.0f, 0.0f, 1.0f, 1.0f},
          .color = {1.0f, 0.85f, 0.1f, alpha},
      },
      LAYER_FG_2);
}

bool logo_handle_event(App *app, const sapp_event *event) {
  if (app->state != SCREEN_BOOT)
    return false;
  if (event->type != SAPP_EVENTTYPE_KEY_DOWN) {
    return false;
  }
  if (event->char_code == 102 || event->char_code == 1072) {
    log_lazy("Начать процесс быстрого запуска геймлпея сразу с лого"); // TODO
    return true;
  }
  app->state = SCREEN_MAIN_MENU;
  return true;
}