#pragma once

#include "game/types.h"
#include "sokol/sokol_app.h"

void handle_key(PlayerInput *raw, const sapp_event *event);
void handle_mouse_move(PlayerInput *raw, const sapp_event *event);
void handle_mouse_button(PlayerInput *raw, const sapp_event *event);
void handle_input(PlayerInput *raw, const sapp_event *event);