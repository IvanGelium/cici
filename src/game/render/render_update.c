
#include "game/render/render_update.h"
#include "engine/render.h"
#include "game/fixed.c"
#include "game/render/camera.h"
#include "game/render/logo.h"
#include "game/ui/main_menu.h"

void render_update(App *app) {
  Renderer *g_r = get_global_renderer();

  render_begin((color_t){0.10f, 0.12f, 0.15f, 1.0f}, &app->render);

  if (app->state == SCREEN_BOOT) {
    render_push_logo(app);
  } else if (app->state == SCREEN_MAIN_MENU) {
    main_menu_draw(app, g_r->nk.ctx);
  } else {

    update_camera(app);
    QuadInstance qi = {.color = (color_t){0.25f, 0.85f, 0.40f, 1.0f},
                       .size = {32.0f, 32.0f},
                       .uv = {0.0f, 0.0f, 1.0f, 1.0f},
                       .pos = {
                           fp_to_f32(app->session.players[0].player_x),
                           fp_to_f32(app->session.players[0].player_y),
                       }};

    render_push_quad(qi, LAYER_PLAYER);
  }
  console_draw(g_r->nk.ctx);

  render_end();
}
