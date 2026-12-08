// clang-format off
#include "render.h"
#include <stddef.h>
#include <stdio.h>

#include "engine/dev_console.h"
// #include "sokol/sokol_app.h"
// #include "sokol/sokol_gfx.h"
#include "ui.h"
#include "sokol/sokol_glue.h"

#include "assets/shaders/quad.glsl.h"
// clang-format on
static Renderer global_renderer = {0};

Renderer *get_global_renderer(void) { return &global_renderer; }

void fonts_init(App *app, Renderer *r) {

  nk_font_atlas_init_default(&r->font_atlas);
  nk_font_atlas_begin(&r->font_atlas);

  const char *reg_font_path =
      "src/assets/fonts/bitcount/BitcountGridDouble-Regular.ttf";
  const char *bold_font_path =
      "src/assets/fonts/bitcount/BitcountGridDouble-Bold.ttf";

  app->render.fonts.font_regular =
      nk_font_atlas_add_from_file(&r->font_atlas, reg_font_path, 18.0f, NULL);

  app->render.fonts.font_menu_bold =
      nk_font_atlas_add_from_file(&r->font_atlas, bold_font_path, 34.0f, NULL);

  if (!app->render.fonts.font_regular) {
    printf("reg: Не загрузился: %s\n", reg_font_path);
    app->render.fonts.font_regular =
        nk_font_atlas_add_default(&r->font_atlas, 16.0f, NULL);
  }
  if (!app->render.fonts.font_menu_bold) {
    printf("bold: Не загрузился: %s\n", bold_font_path);
    app->render.fonts.font_menu_bold = app->render.fonts.font_regular;
  }

  int img_w, img_h;
  const void *img_data =
      nk_font_atlas_bake(&r->font_atlas, &img_w, &img_h, NK_FONT_ATLAS_RGBA32);

  r->font_img = sg_make_image(&(sg_image_desc){
      .width = img_w,
      .height = img_h,
      .pixel_format = SG_PIXELFORMAT_RGBA8,
      .data = {.ptr = img_data, .size = (size_t)(img_w * img_h * 4)},
      .label = "nuklear-font-atlas"});

  r->font_view = sg_make_view(&(sg_view_desc){.texture = {.image = r->font_img},
                                              .label = "nuklear-font-view"});

  r->font_smp =
      sg_make_sampler(&(sg_sampler_desc){.min_filter = SG_FILTER_LINEAR,
                                         .mag_filter = SG_FILTER_LINEAR,
                                         .wrap_u = SG_WRAP_CLAMP_TO_EDGE,
                                         .wrap_v = SG_WRAP_CLAMP_TO_EDGE,
                                         .label = "nuklear-font-sampler"});

  r->snk_font_img = snk_make_image(&(snk_image_desc_t){
      .texture_view = r->font_view,
      .sampler = r->font_smp,
  });

  nk_handle tex_handle = snk_nkhandle(r->snk_font_img);
  nk_font_atlas_end(&r->font_atlas, tex_handle, NULL);
}

void render_init(App *app) {

  fonts_init(app, &global_renderer);

  // 1. Вершины единичного квадрата
  const f32 vertices[] = {
      0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
  };
  global_renderer.bind.vertex_buffers[0] = sg_make_buffer(
      &(sg_buffer_desc){.data = SG_RANGE(vertices), .label = "quad-vertices"});

  // 2. Индексы
  const u16 indices[] = {0, 1, 2, 0, 2, 3};
  global_renderer.bind.index_buffer =
      sg_make_buffer(&(sg_buffer_desc){.usage.index_buffer = true,
                                       .data = SG_RANGE(indices),
                                       .label = "quad-indices"});

  // 3. Буфер инстансов на весь объём всех слоёв
  global_renderer.bind.vertex_buffers[1] =
      sg_make_buffer(&(sg_buffer_desc){.size = sizeof(global_renderer.layers),
                                       .usage =
                                           {
                                               .vertex_buffer = true,
                                               .write_transient = true,
                                           },
                                       .label = "quad-instances"});

  // 4. Шейдер и пайплайн
  sg_shader shd = sg_make_shader(quad_shader_desc(sg_query_backend()));

  global_renderer.pip =
      sg_make_pipeline(
          &(sg_pipeline_desc){
              .shader = shd,
              .index_type = SG_INDEXTYPE_UINT16,
              .layout =
                  {.buffers[0].step_func = SG_VERTEXSTEP_PER_VERTEX,
                   .buffers[1] =
                       {
                           .stride = sizeof(QuadInstance),
                           .step_func = SG_VERTEXSTEP_PER_INSTANCE,
                       },
                   .attrs =
                       {
                           [ATTR_quad_pos] = {.buffer_index = 0,
                                              .offset = 0,
                                              .format = SG_VERTEXFORMAT_FLOAT2},
                           [ATTR_quad_inst_pos] =
                               {.buffer_index = 1,
                                .offset = offsetof(QuadInstance, pos),
                                .format = SG_VERTEXFORMAT_FLOAT2},
                           [ATTR_quad_inst_size] =
                               {.buffer_index = 1,
                                .offset = offsetof(QuadInstance, size),
                                .format = SG_VERTEXFORMAT_FLOAT2},
                           [ATTR_quad_inst_color] =
                               {.buffer_index = 1,
                                .offset = offsetof(QuadInstance, color),
                                .format = SG_VERTEXFORMAT_FLOAT4},
                       }},
              .colors[0].blend =
                  {
                      .enabled = true,
                      .src_factor_rgb = SG_BLENDFACTOR_SRC_ALPHA,
                      .dst_factor_rgb = SG_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
                  },
              .label = "quad-pipeline"});
}

void render_shutdown(void) {
  sg_destroy_pipeline(global_renderer.pip);
  sg_destroy_buffer(global_renderer.bind.vertex_buffers[0]);
  sg_destroy_buffer(global_renderer.bind.vertex_buffers[1]);
  sg_destroy_buffer(global_renderer.bind.index_buffer);

  snk_destroy_image(global_renderer.snk_font_img);
  sg_destroy_sampler(global_renderer.font_smp);
  sg_destroy_view(global_renderer.font_view);
  sg_destroy_image(global_renderer.font_img);
  snk_shutdown();
}

void render_begin(color_t clear_color, RenderState *renderState) {
  for (usize i = 0; i < LAYER_COUNT; i++) {
    global_renderer.layer_counts[i] = 0;
  }
  global_renderer.clear_color = clear_color;
  struct nk_context *ctx = snk_new_frame();

  global_renderer.render_ctx = ctx;
  nk_style_set_font(ctx, &renderState->fonts.font_regular->handle);
  nk_style_hide_cursor(ctx);
}

void render_push_quad(QuadInstance qi, RenderLayer layer) {
  if (layer >= LAYER_COUNT ||
      global_renderer.layer_counts[layer] >= MAX_QUADS_PER_LAYER) {
    return;
  }
  global_renderer.layers[layer][global_renderer.layer_counts[layer]++] = qi;
}

void render_end(void) {
  u32 total_instances = 0;
  usize byte_offset = 0;

  // Загружаем каждый непустой слой в GPU-буфер подряд со смещением
  for (usize i = 0; i < LAYER_COUNT; i++) {
    u32 count = global_renderer.layer_counts[i];
    if (count > 0) {
      usize chunk_size = count * sizeof(QuadInstance);
      sg_write_buffer_transient(&(sg_write_buffer_desc){
          .src = {.data = {.ptr = global_renderer.layers[i],
                           .size = chunk_size}},
          .dst = {.buffer = global_renderer.bind.vertex_buffers[1],
                  .offset = byte_offset},
          .size = chunk_size,
      });
      byte_offset += chunk_size;
      total_instances += count;
    }
  }

  // Открываем проход рендера и рисуем
  sg_begin_pass(&(sg_pass){
      .action = {.colors[0] = {.load_action = SG_LOADACTION_CLEAR,
                               .clear_value = {global_renderer.clear_color.r,
                                               global_renderer.clear_color.g,
                                               global_renderer.clear_color.b,
                                               global_renderer.clear_color.a}}},
      .swapchain = sglue_swapchain()});

  if (total_instances > 0) {
    sg_apply_pipeline(global_renderer.pip);
    sg_apply_bindings(&global_renderer.bind);

    vs_params_t vs_params = {
        .screen_size = {(f32)sapp_width(), (f32)sapp_height()}};
    sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));

    sg_draw(0, 6, (int)total_instances);
  }

  console_draw(global_renderer.render_ctx);
  snk_render(sapp_width(), sapp_height());

  sg_end_pass();
  sg_commit();
}
