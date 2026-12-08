#pragma once
#include "sokol/sokol_app.h"
#include <stdbool.h>
struct nk_context;

void console_init(void);
bool console_handle_event(const sapp_event *ev);
void console_draw(struct nk_context *ctx);
bool console_is_open(void);
