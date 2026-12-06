// clang-format off
#include "render.h"
#include "sokol/sokol_app.h"
#include "sokol/sokol_gfx.h"
#include "sokol/sokol_glue.h"
#include "assets/shaders/quad.glsl.h"
// clang-format on

#define MAX_QUADS 4096

typedef struct {
  f32 pos[2];
  f32 size[2];
  color_t color;
} QuadInstance;

static struct {
  sg_pipeline pip;
  sg_bindings bind;
  color_t clear_color;
  QuadInstance instances[MAX_QUADS];
  u32 instance_count;
} r;

void render_init(void) {
  // 1. Вершины единичного квадрата (по умолчанию это неизменяемый
  // vertex_buffer)
  const f32 vertices[] = {
      0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
  };
  r.bind.vertex_buffers[0] = sg_make_buffer(
      &(sg_buffer_desc){.data = SG_RANGE(vertices), .label = "quad-vertices"});

  // 2. Индексы (новый синтаксис через .usage.index_buffer = true)
  const u16 indices[] = {0, 1, 2, 0, 2, 3};
  r.bind.index_buffer =
      sg_make_buffer(&(sg_buffer_desc){.usage.index_buffer = true,
                                       .data = SG_RANGE(indices),
                                       .label = "quad-indices"});

  // 3. Буфер инстансов, обновляемый каждый кадр (.usage.write_transient = true)
  r.bind.vertex_buffers[1] =
      sg_make_buffer(&(sg_buffer_desc){.size = sizeof(r.instances),
                                       .usage =
                                           {
                                               .vertex_buffer = true,
                                               .write_transient = true,
                                           },
                                       .label = "quad-instances"});

  // 4. Шейдер и пайплайн
  sg_shader shd = sg_make_shader(quad_shader_desc(sg_query_backend()));

  r.pip = sg_make_pipeline(&(sg_pipeline_desc){
      .shader = shd,
      .index_type = SG_INDEXTYPE_UINT16,
      .layout =
          {.buffers[0].step_func = SG_VERTEXSTEP_PER_VERTEX,
           .buffers[1].step_func = SG_VERTEXSTEP_PER_INSTANCE,
           .attrs =
               {
                   [ATTR_quad_pos] = {.buffer_index = 0,
                                      .format = SG_VERTEXFORMAT_FLOAT2},
                   [ATTR_quad_inst_pos] = {.buffer_index = 1,
                                           .format = SG_VERTEXFORMAT_FLOAT2},
                   [ATTR_quad_inst_size] = {.buffer_index = 1,
                                            .format = SG_VERTEXFORMAT_FLOAT2},
                   [ATTR_quad_inst_color] = {.buffer_index = 1,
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
  sg_destroy_pipeline(r.pip);
  sg_destroy_buffer(r.bind.vertex_buffers[0]);
  sg_destroy_buffer(r.bind.vertex_buffers[1]);
  sg_destroy_buffer(r.bind.index_buffer);
}

void render_begin(color_t clear_color) {
  r.instance_count = 0;
  r.clear_color = clear_color;
}

void render_quad(f32 x, f32 y, f32 w, f32 h, color_t color) {
  if (r.instance_count >= MAX_QUADS) {
    return;
  }
  QuadInstance *inst = &r.instances[r.instance_count++];
  inst->pos[0] = x;
  inst->pos[1] = y;
  inst->size[0] = w;
  inst->size[1] = h;
  inst->color = color;
}

void render_end(void) {
  // 1. Загружаем данные на GPU ДО начала рендер-пасса (требование нового Sokol
  // API)
  if (r.instance_count > 0) {
    sg_write_buffer_transient(&(sg_write_buffer_desc){
        .src = {.data = {.ptr = r.instances,
                         .size = r.instance_count * sizeof(QuadInstance)}},
        .dst = {.buffer = r.bind.vertex_buffers[1]}});
  }

  // 2. Открываем проход рендера и рисуем
  sg_begin_pass(&(sg_pass){
      .action = {.colors[0] = {.load_action = SG_LOADACTION_CLEAR,
                               .clear_value = {r.clear_color.r, r.clear_color.g,
                                               r.clear_color.b,
                                               r.clear_color.a}}},
      .swapchain = sglue_swapchain()});

  if (r.instance_count > 0) {
    sg_apply_pipeline(r.pip);
    sg_apply_bindings(&r.bind);

    vs_params_t vs_params = {
        .screen_size = {(f32)sapp_width(), (f32)sapp_height()}};
    sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));

    sg_draw(0, 6, (int)r.instance_count);
  }

  sg_end_pass();
  sg_commit();
}