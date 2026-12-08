// clang-format off

#include "ui.h"
#include "game/ui/main_menu.h"
#include "sokol/sokol_app.h"
#include "game/save_system.h"
#include <stdio.h>


void main_menu_init(App *app) {
  UNUSED(app);
  // TODO: Подготовить структуру состояния меню (выбранный слот сейва,
  // UI-состояние)
}

void main_menu_draw(App *app, struct nk_context *ctx) {

  // Центрируем окно меню по экрану
  float w = 320.0f;
  float h = sapp_heightf()-100.0f;
  float x =  2.0f;
  float y = 100.0f;


  nk_style_push_style_item(ctx, &ctx->style.window.fixed_background, nk_style_item_color(nk_rgba(0, 0, 0, 0)));
  nk_style_push_color(ctx, &ctx->style.window.background, nk_rgba(0, 0, 0, 0));

  nk_style_push_font(ctx, &app->render.fonts.font_menu_bold->handle);

  nk_style_push_flags(ctx, &ctx->style.button.text_alignment, NK_TEXT_LEFT);

  nk_style_push_float(ctx, &ctx->style.window.border, 0.0f);

  
  if (nk_begin(ctx, "MAIN MENU", nk_rect(x, y, w, h), NK_WINDOW_NO_SCROLLBAR)) {

    nk_layout_row_dynamic(ctx, 50, 1);
    nk_label(ctx, "CICI", NK_TEXT_LEFT);

    nk_layout_row_dynamic(ctx, 45, 1);
    if (nk_button_label(ctx, "PLAY")) {
        app->state = SCREEN_LOAD;
        load_session(app);
    }
   if (nk_button_label(ctx, "EXIT")) {
      sapp_request_quit();
    }
}
nk_end(ctx);

nk_style_pop_float(ctx);
nk_style_pop_flags(ctx);
nk_style_pop_font(ctx);
nk_style_pop_color(ctx);
nk_style_pop_style_item(ctx);
}