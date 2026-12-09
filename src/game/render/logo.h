#pragma once
#include "game/types.h"
#include "sokol/sokol_app.h"
void render_push_logo(App *app);

bool logo_handle_event(App *app, const sapp_event *event);