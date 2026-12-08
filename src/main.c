
// #include "engine/gamepad.h"
// clang-format off
#include "base.h"
#include "engine/arena.c"
#include "engine/arena.h"

#include "engine/gamepad.c"
#include "engine/render.c"
#include "engine/render.h"
#include "game/game.c"
#include "game/logo.c"
#include "game/logo.h"
#include "game/game.h"
#include "game/game_update.c"
#include "game/game_update.h"
#include "game/keymap.c"
#include "game/meta.c"
#include "game/render_update.c"
#include "game/render_update.h"
#include "game/save_system.c"
#include "game/save_system.h"
#include "game/types.h"
#include "game/ui/main_menu.c"
#include "game/ui/main_menu.h"
#include "miniaudio/miniaudio.h"
#include "engine/logger.h"
#include "engine/logger.c"
// #include "sokol/sokol_app.h"
// #include "sokol/sokol_gfx.h"
#include "ui.h"

#include "sokol/sokol_glue.h"
#include "sokol/sokol_log.h"
#include "sokol/sokol_time.h"
#include "engine/dev_console.c"
#include "engine/dev_console.h"
// clang-format on

App app = {0};

// ============================================================================
// ТОЧКА ВХОДА ИНИЦИАЛИЗАЦИИ ПРИЛОЖЕНИЯ (Sokol init_cb)
// ============================================================================

void init(void) {
  app.state = SCREEN_BOOT;
  app.is_focused = true;

  stm_setup();
  sg_setup(&(sg_desc){
      .environment = sglue_environment(),
      .logger.func = slog_func,
  });
  snk_setup(&(snk_desc_t){
      .logger.func = slog_func,
  });
  // sapp_show_mouse(
  //     false);
  // TODO убирает ОС курсор, в будущем заменить на то чтобы убирал nuklear
  // курсор и отдавал OS картинку для курсора

  usize mem_size = calc_perm_arena_size();
  app.perm_arena = mem_arena_create(mem_size);

  render_init(&app);

  load_profile(&app);
  main_menu_init(&app);
}

void event(const sapp_event *event) {
  if (console_handle_event(event)) {
    return;
  }

  if (logo_handle_event(&app, event)) {
    return;
  }
  bool ui_consumed = snk_handle_event(event);
  if (console_is_open() || ui_consumed) {
    return;
  }

  handle_input(&app.raw_input, event);
}

static void frame(void) {
  double dt = stm_sec(stm_laptime(&app.last_time));
  if (dt > 0.1)
    dt = 0.1;

  game_loop_update(&app, dt);
  render_update(&app);
}

static void cleanup(void) {
  render_shutdown();
  sg_shutdown();
  mem_arena_destroy(app.perm_arena);
}

sapp_desc sokol_main(int argc, char **argv) {
  UNUSED(argc);
  UNUSED(argv);
  return (sapp_desc){
      .init_cb = init,
      .frame_cb = frame,
      .event_cb = event,
      .cleanup_cb = cleanup,
      .width = 1200,
      .height = 900,
      .window_title = "Hundred Procent Cici",
      .swap_interval = 1,
      .logger.func = slog_func,
  };
}
