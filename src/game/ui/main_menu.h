#pragma once
#include "game/types.h"
struct nk_context;

void main_menu_init(App *app);

void main_menu_draw(App *app, struct nk_context *ctx);