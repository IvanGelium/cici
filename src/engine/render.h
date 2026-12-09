#pragma once

// clang-format off
#include "base.h"
#include "game/types.h"
#include "engine/dev_console.h"
#include "game/render/camera.h"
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
  sg_image cell_img;
  sg_view cell_view;
  sg_sampler smp;
  sg_pipeline pip;
  sg_bindings bind;
  bool has_world_frame;
  Cell visible_cells[MAX_ROOM_SIZE * MAX_ROOM_SIZE];
} WorldRender;

typedef struct {
  sg_image light_img;
  sg_view storage_view;
  sg_view texture_view;
  sg_pipeline cs_pip;
  sg_bindings cs_bind;
} LightSystem;

typedef struct {
  sg_buffer particle_buf;
  sg_view storage_view;
  sg_pipeline cs_pip;
  sg_bindings cs_bind;
  sg_pipeline draw_pip;
  sg_bindings draw_bind;
} ParticleSystem;

typedef struct {
  QuadInstance layers[LAYER_COUNT][MAX_QUADS_PER_LAYER];
  u32 layer_counts[LAYER_COUNT];
  QuadInstance flat_instances[MAX_QUADS];
  sg_buffer instance_buf;
  sg_pipeline pip;
  sg_bindings bind;
} QuadBatcher;

typedef struct {
  struct nk_context *ctx;
  struct nk_font_atlas font_atlas;
  snk_image_t snk_font_img;
  sg_image font_img;
  sg_sampler font_smp;
  sg_view font_view;
} NukData;

typedef struct {
  sg_buffer unit_quad_vbuf;
  sg_buffer unit_quad_ibuf;
  WorldRender world;
  LightSystem light;
  ParticleSystem particles;
  QuadBatcher quads;
  CameraView current_view;
  NukData nk;
  color_t clear_color;
} Renderer;

// typedef struct {
//   sg_pipeline world_pip;
//   sg_bindings world_bind;
//   sg_image world_img;
//   sg_view world_view;
//   sg_sampler world_smp;
//   bool has_world_frame;
//   CameraView current_view;
//   Cell visible_cells[MAX_ROOM_SIZE * MAX_ROOM_SIZE];
//   sg_pipeline pip;
//   sg_bindings bind;
//   color_t clear_color;
//   QuadInstance layers[LAYER_COUNT][MAX_QUADS_PER_LAYER];
//   u32 layer_counts[LAYER_COUNT];
//   QuadInstance flat_instances[MAX_QUADS];
//   struct nk_context *render_ctx;
//   struct nk_font_atlas font_atlas;
//   sg_image font_img;
//   sg_sampler font_smp;
//   sg_view font_view;
//   snk_image_t snk_font_img;
// } Renderer;

Renderer *get_global_renderer(void);

void render_init(App *app);
void render_shutdown(void);

void render_begin(color_t clear_color, RenderState *renderState);
void render_end();

void render_push_quad(QuadInstance qi, RenderLayer layer);
