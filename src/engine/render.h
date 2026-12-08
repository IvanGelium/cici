#pragma once

// clang-format off
#include "base.h"
#include "game/types.h"
#include "engine/dev_console.h"
// #include "sokol/sokol_app.h"
// #include "sokol/sokol_gfx.h"
#include "ui.h"
#include "sokol/sokol_glue.h"
#include "assets/shaders/quad.glsl.h"
// clang-format on

#define MAX_QUADS_PER_LAYER 4096
#define MAX_QUADS (MAX_QUADS_PER_LAYER * LAYER_COUNT)

typedef struct {
  f32 r, g, b, a;
} color_t;

typedef struct {
  f32 pos[2];
  f32 size[2];
  f32 uv[4];
  color_t color;
} QuadInstance;

typedef struct {
  sg_pipeline pip;
  sg_bindings bind;
  color_t clear_color;
  QuadInstance layers[LAYER_COUNT][MAX_QUADS_PER_LAYER];
  u32 layer_counts[LAYER_COUNT];
  QuadInstance flat_instances[MAX_QUADS];
  struct nk_context *render_ctx;
  struct nk_font_atlas font_atlas;
  sg_image font_img;
  sg_sampler font_smp;
  sg_view font_view;
  snk_image_t snk_font_img;
} Renderer;

Renderer *get_global_renderer(void);

void fonts_init(App *app, Renderer *r);

void render_init(App *app);
void render_shutdown(void);

void render_begin(color_t clear_color, RenderState *renderState);
void render_end();

void render_push_quad(QuadInstance qi, RenderLayer layer);
