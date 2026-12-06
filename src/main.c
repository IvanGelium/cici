// // clang-format off
// #include <stdbool.h>
// #include "sokol/sokol_app.h"
// #include "sokol/sokol_gfx.h"
// #include "sokol/sokol_glue.h"
// #include "ui.h"
// #include "miniaudio/miniaudio.h"
// // clang-format on

// static struct {
//   sg_pass_action pass_action;
//   ma_engine audio_engine;
//   ma_sound beep_sound;
//   ma_waveform sine_wave;
//   bool audio_ok;
//   bool is_playing;
//   float bg_color[3];
//   nk_bool show_demo_window;
// } state;

// static void init(void) {
//   sg_setup(&(sg_desc){
//       .environment = sglue_environment(),
//   });

//   // Инициализируем Nuklear (актуальный API без enable_clipboard)
//   snk_setup(&(snk_desc_t){0});

//   // Инициализируем звук (синусоида 440 Гц)
//   if (ma_engine_init(NULL, &state.audio_engine) == MA_SUCCESS) {
//     ma_waveform_config wave_cfg = ma_waveform_config_init(
//         ma_format_f32, 2, 48000, ma_waveform_type_sine, 0.2, 440.0);
//     if (ma_waveform_init(&wave_cfg, &state.sine_wave) == MA_SUCCESS) {
//       if (ma_sound_init_from_data_source(&state.audio_engine,
//       &state.sine_wave,
//                                          0, NULL,
//                                          &state.beep_sound) == MA_SUCCESS) {
//         state.audio_ok = true;
//       }
//     }
//   }

//   state.bg_color[0] = 0.10f;
//   state.bg_color[1] = 0.18f;
//   state.bg_color[2] = 0.28f;
//   state.show_demo_window = nk_true;

//   state.pass_action = (sg_pass_action){
//       .colors[0] = {.load_action = SG_LOADACTION_CLEAR,
//                     .clear_value = {state.bg_color[0], state.bg_color[1],
//                                     state.bg_color[2], 1.0f}}};
// }

// static void frame(void) {
//   // 1. Начинаем кадр UI
//   struct nk_context *ctx = snk_new_frame();

//   // 2. Рисуем панель управления
//   if (nk_begin(ctx, "Engine Debug Panel", nk_rect(30, 30, 280, 260),
//                NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_SCALABLE |
//                    NK_WINDOW_TITLE)) {

//     nk_layout_row_dynamic(ctx, 22, 1);
//     nk_label(ctx, "Background Color (RGB):", NK_TEXT_LEFT);

//     nk_layout_row_dynamic(ctx, 25, 1);
//     nk_property_float(ctx, "#R:", 0.0f, &state.bg_color[0], 1.0f, 0.01f,
//                       0.005f);
//     nk_property_float(ctx, "#G:", 0.0f, &state.bg_color[1], 1.0f, 0.01f,
//                       0.005f);
//     nk_property_float(ctx, "#B:", 0.0f, &state.bg_color[2], 1.0f, 0.01f,
//                       0.005f);

//     nk_layout_row_dynamic(ctx, 25, 1);
//     nk_checkbox_label(ctx, "Show extra info window",
//     &state.show_demo_window);

//     nk_layout_row_dynamic(ctx, 32, 2);
//     if (nk_button_label(ctx, "Play Beep")) {
//       if (state.audio_ok && !state.is_playing) {
//         ma_sound_start(&state.beep_sound);
//         state.is_playing = true;
//       }
//     }
//     if (nk_button_label(ctx, "Stop Beep")) {
//       if (state.audio_ok && state.is_playing) {
//         ma_sound_stop(&state.beep_sound);
//         state.is_playing = false;
//       }
//     }
//   }
//   nk_end(ctx);

//   // 3. Второе тестовое окно (включается чекбоксом)
//   if (state.show_demo_window) {
//     if (nk_begin(ctx, "Physics Stats", nk_rect(340, 30, 220, 120),
//                  NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_CLOSABLE |
//                      NK_WINDOW_TITLE)) {
//       nk_layout_row_dynamic(ctx, 22, 1);
//       nk_label(ctx, "Determinism: ON", NK_TEXT_LEFT);
//       nk_label(ctx, state.is_playing ? "Audio: PLAYING" : "Audio: STOPPED",
//                NK_TEXT_LEFT);
//     } else {
//       state.show_demo_window = nk_false;
//     }
//     nk_end(ctx);
//   }

//   // 4. Обновляем цвет фона и рендерим сцену + UI
//   state.pass_action.colors[0].clear_value.r = state.bg_color[0];
//   state.pass_action.colors[0].clear_value.g = state.bg_color[1];
//   state.pass_action.colors[0].clear_value.b = state.bg_color[2];

//   sg_begin_pass(
//       &(sg_pass){.action = state.pass_action, .swapchain =
//       sglue_swapchain()});
//   snk_render(sapp_width(), sapp_height());
//   sg_end_pass();
//   sg_commit();
// }

// static void event(const sapp_event *ev) {
//   // Передаем ввод в Nuklear; если кликнули по UI — блокируем передачу дальше
//   в
//   // игру
//   if (snk_handle_event(ev)) {
//     return;
//   }

//   if (ev->type == SAPP_EVENTTYPE_KEY_DOWN &&
//       ev->key_code == SAPP_KEYCODE_ESCAPE) {
//     sapp_request_quit();
//   }
// }

// static void cleanup(void) {
//   if (state.audio_ok) {
//     ma_sound_uninit(&state.beep_sound);
//     ma_waveform_uninit(&state.sine_wave);
//     ma_engine_uninit(&state.audio_engine);
//   }
//   snk_shutdown();
//   sg_shutdown();
// }

// sapp_desc sokol_main(int argc, char *argv[]) {
//   (void)argc;
//   (void)argv;

//   return (sapp_desc){
//       .init_cb = init,
//       .frame_cb = frame,
//       .cleanup_cb = cleanup,
//       .event_cb = event,
//       .width = 800,
//       .height = 600,
//       .window_title = "Cici Engine",
//   };
// }

#include "base.h"

#include "base.h"
#include "engine/arena.c"
#include "engine/arena.h"
#include "engine/gamepad.c"
#include "engine/gamepad.h"
#include "engine/render.c"
#include "engine/render.h"
#include "game/game.c"
#include "game/game.h"
#include "sokol/sokol_app.h"
#include "sokol/sokol_gfx.h"
#include "sokol/sokol_glue.h"
#include "sokol/sokol_log.h"
#include "sokol/sokol_time.h"

static struct {
  mem_arena *perm_arena;
  GameState *state;
  RollbackHistory *history;

  PlayerInput raw_input;
  PlayerInput latched_input;
  bool rewind_held; // тестовая перемотка назад на клавишу R

  u64 last_time;
  double accumulator;
} app;

static void init(void) {
  stm_setup();
  sg_setup(&(sg_desc){
      .environment = sglue_environment(),
      .logger.func = slog_func,
  });

  render_init();

  usize total_mem =
      sizeof(GameState) + sizeof(RollbackHistory) + (16 * 1024 * 1024);
  app.perm_arena = mem_arena_create(total_mem);
  app.state = (GameState *)mem_arena_push(app.perm_arena, sizeof(GameState));
  app.history = (RollbackHistory *)mem_arena_push(app.perm_arena,
                                                  sizeof(RollbackHistory));

  game_init(app.state);
}

static void set_action_state(bool *raw_field, bool *latched_field,
                             bool is_down) {
  *raw_field = is_down;
  if (is_down) {
    *latched_field = true;
  }
}

static void handle_key(sapp_keycode key, bool is_down) {
  switch (key) {
  case SAPP_KEYCODE_A:
  case SAPP_KEYCODE_LEFT:
    set_action_state(&app.raw_input.move_left, &app.latched_input.move_left,
                     is_down);
    break;
  case SAPP_KEYCODE_D:
  case SAPP_KEYCODE_RIGHT:
    set_action_state(&app.raw_input.move_right, &app.latched_input.move_right,
                     is_down);
    break;
  case SAPP_KEYCODE_W:
  case SAPP_KEYCODE_UP:
    set_action_state(&app.raw_input.move_up, &app.latched_input.move_up,
                     is_down);
    break;
  case SAPP_KEYCODE_S:
  case SAPP_KEYCODE_DOWN:
    set_action_state(&app.raw_input.move_down, &app.latched_input.move_down,
                     is_down);
    break;
  case SAPP_KEYCODE_SPACE:
    set_action_state(&app.raw_input.jump, &app.latched_input.jump, is_down);
    break;
  case SAPP_KEYCODE_R:
    app.rewind_held = is_down;
    break;
  default:
    break;
  }
}

static void event(const sapp_event *ev) {
  if (ev->type == SAPP_EVENTTYPE_KEY_DOWN && !ev->key_repeat) {
    handle_key(ev->key_code, true);
  } else if (ev->type == SAPP_EVENTTYPE_KEY_UP) {
    handle_key(ev->key_code, false);
  } else if (ev->type == SAPP_EVENTTYPE_MOUSE_MOVE) {
    app.raw_input.aim_x = (i32)ev->mouse_x;
    app.raw_input.aim_y = (i32)ev->mouse_y;
  } else if (ev->type == SAPP_EVENTTYPE_MOUSE_DOWN &&
             ev->mouse_button == SAPP_MOUSEBUTTON_LEFT) {
    set_action_state(&app.raw_input.fire, &app.latched_input.fire, true);
  } else if (ev->type == SAPP_EVENTTYPE_MOUSE_UP &&
             ev->mouse_button == SAPP_MOUSEBUTTON_LEFT) {
    set_action_state(&app.raw_input.fire, &app.latched_input.fire, false);
  }
}

static void frame(void) {
  double dt = stm_sec(stm_laptime(&app.last_time));
  if (dt > 0.1)
    dt = 0.1;

  app.accumulator += dt;
  const double TICK_DT = 1.0 / 60.0;

  while (app.accumulator >= TICK_DT) {
    if (app.rewind_held && app.state->tick > 0) {
      // Тест Rollback: откатываемся на 1 тик назад из истории
      rollback_load(app.history, app.state, app.state->tick - 1);
    } else {
      // 1. Объединяем клавиатуру, быстрые защелки и геймпад
      PlayerInput input = app.raw_input;
      input.move_left |= app.latched_input.move_left;
      input.move_right |= app.latched_input.move_right;
      input.move_up |= app.latched_input.move_up;
      input.move_down |= app.latched_input.move_down;
      input.jump |= app.latched_input.jump;
      input.fire |= app.latched_input.fire;

      GamepadState pad = gamepad_poll(0);
      if (pad.connected) {
        input.move_left |= pad.dpad_left || (pad.stick_lx < -300);
        input.move_right |= pad.dpad_right || (pad.stick_lx > 300);
        input.move_up |= pad.dpad_up || (pad.stick_ly < -300);
        input.move_down |= pad.dpad_down || (pad.stick_ly > 300);
        input.jump |= pad.a;
        input.fire |= pad.rb || (pad.trigger_r > 50);
        input.stick_lx = pad.stick_lx;
        input.stick_ly = pad.stick_ly;
      }

      memset(&app.latched_input, 0, sizeof(PlayerInput));

      // 2. Сохраняем снимок кадра в буфер истории ролбэка
      rollback_save(app.history, app.state, input);

      // 3. Делаем шаг симуляции
      game_tick(app.state, input);
    }

    app.accumulator -= TICK_DT;
  }

  // 4. Отрисовка кадра через ваш рендер
  render_begin((color_t){0.10f, 0.12f, 0.15f, 1.0f});

  // Рисуем игрока (зеленый квадрат 32x32)
  render_quad((f32)app.state->player_x, (f32)app.state->player_y, 32.0f, 32.0f,
              (color_t){0.25f, 0.85f, 0.40f, 1.0f});

  render_end();
}

static void cleanup(void) {
  render_shutdown();
  sg_shutdown();
  mem_arena_destroy(app.perm_arena);
}

sapp_desc sokol_main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;
  return (sapp_desc){
      .init_cb = init,
      .frame_cb = frame,
      .event_cb = event,
      .cleanup_cb = cleanup,
      .width = 800,
      .height = 600,
      .window_title = "Hundred Procent Cici",
      .swap_interval = 1,
      .logger.func = slog_func,
  };
}
