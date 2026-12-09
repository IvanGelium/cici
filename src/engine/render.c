// clang-format off
#include "render.h"
#include <stddef.h>
#include <stdio.h>

#include "engine/dev_console.h"
#include "ui.h"
#include "sokol/sokol_glue.h"

#include "assets/shaders/cellworld.glsl.h"
#include "assets/shaders/quad.glsl.h"
// clang-format on
static Renderer global_renderer = {0};

Renderer *get_global_renderer(void) { return &global_renderer; }

static void fonts_init(App *app, Renderer *r) {

  nk_font_atlas_init_default(&r->nk.font_atlas);
  nk_font_atlas_begin(&r->nk.font_atlas);

  const char *reg_font_path =
      "src/assets/fonts/bitcount/BitcountGridDouble-Regular.ttf";
  const char *bold_font_path =
      "src/assets/fonts/bitcount/BitcountGridDouble-Bold.ttf";

  app->render.fonts.font_regular = nk_font_atlas_add_from_file(
      &r->nk.font_atlas, reg_font_path, 18.0f, NULL);

  app->render.fonts.font_menu_bold = nk_font_atlas_add_from_file(
      &r->nk.font_atlas, bold_font_path, 34.0f, NULL);

  if (!app->render.fonts.font_regular) {
    printf("reg: Не загрузился: %s\n", reg_font_path);
    app->render.fonts.font_regular =
        nk_font_atlas_add_default(&r->nk.font_atlas, 16.0f, NULL);
  }
  if (!app->render.fonts.font_menu_bold) {
    printf("bold: Не загрузился: %s\n", bold_font_path);
    app->render.fonts.font_menu_bold = app->render.fonts.font_regular;
  }

  int img_w, img_h;
  const void *img_data = nk_font_atlas_bake(&r->nk.font_atlas, &img_w, &img_h,
                                            NK_FONT_ATLAS_RGBA32);

  r->nk.font_img = sg_make_image(&(sg_image_desc){
      .width = img_w,
      .height = img_h,
      .pixel_format = SG_PIXELFORMAT_RGBA8,
      .data = {.ptr = img_data, .size = (size_t)(img_w * img_h * 4)},
      .label = "nuklear-font-atlas"});

  r->nk.font_view = sg_make_view(&(sg_view_desc){
      .texture = {.image = r->nk.font_img}, .label = "nuklear-font-view"});

  r->nk.font_smp =
      sg_make_sampler(&(sg_sampler_desc){.min_filter = SG_FILTER_LINEAR,
                                         .mag_filter = SG_FILTER_LINEAR,
                                         .wrap_u = SG_WRAP_CLAMP_TO_EDGE,
                                         .wrap_v = SG_WRAP_CLAMP_TO_EDGE,
                                         .label = "nuklear-font-sampler"});

  r->nk.snk_font_img = snk_make_image(&(snk_image_desc_t){
      .texture_view = r->nk.font_view,
      .sampler = r->nk.font_smp,
  });

  nk_handle tex_handle = snk_nkhandle(r->nk.snk_font_img);
  nk_font_atlas_end(&r->nk.font_atlas, tex_handle, NULL);
}

static void init_base_quad_geometry_buffers(Renderer *g_r) {
  /*
* Подготавливаем вершины базового квадрата. Так как квадрат состоит из 2
треугольников 2 вершины которых пересекаются, мы можем использовать только 4
вершины, вместо 6, два треугольника будут иметь 2 общие вершины

* Передаем по порядку x0,y0,x1,y1 и т.д.
*/
  const f32 vertices[] = {
      0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
  };

  /*
* malloc для VRAM. Мы говорим видеокарте выделить память под data с названием
* label.
* SG_RANGE это макрос Sokol который разворачивается в указатель и размер
* По умолчанию буфер создается как вершинный и неизменяемый.
* Не изменяемый буфер означет, что больше мы уже никак не сможем
переиспользовать эту память в VRAM пока приложение не будет закрыто переданных
* Вершинный означает, что буффер попадет в вершинный шейдер???
* В результате, после вызова этой функции, у нас появляется новый вершинный
буффер в g_r->bind.vertex_buffers[0] данных.

*/
  g_r->quads.bind.vertex_buffers[0] = sg_make_buffer(
      &(sg_buffer_desc){.data = SG_RANGE(vertices), .label = "quad-vertices"});

  /*
* Выделяем еще один буффер, но в этот раз под индексы. Он перечисляет по порядку
индексы вершин из первого буффера, из котрых должны быть построены трегуольники
* Тут мы 2 раза указываем индекс 0 и индекс 2, а значит эти вершины будут
переиспользованы.
* Чтобы видеокарта понимала что это за данные, мы указываем конкретный
usage.index_buffer
* Буффер появляется в g_r->bind.index_buffer
*/
  const u16 indices[] = {0, 1, 2, 0, 2, 3};
  g_r->quads.bind.index_buffer =
      sg_make_buffer(&(sg_buffer_desc){.usage.index_buffer = true,
                                       .data = SG_RANGE(indices),
                                       .label = "quad-indices"});
}

static void init_base_quad_instance_buffer(Renderer *g_r) {
  /*
* На экране может быть необходимо нарисовать тысячи, сотни тысяч и миллионы
квадов, чтобы не рисовать их каждый раз с нуля, мы заводим один эталонный
"базовый квад", и отрисовываем его много раз, модифицируя его вершины и цвет
* init_base_quad_geometry_buffers завел геометрию этого квада в буффер
vertex_buffers[0]
* init_base_quad_instance_buffer заводит буффер инстансов, также в
vertex_buffers по индексу [1]
* Сейчас поля .data нет, мы только объявляем пустой буффер. Потом мы будем
класть в него описание для каждого из инстансов этого кадра
* .write_transient включает потоковый режим.
* .vertex_buffer явно указываем тип буффера, так как не передали .data.
*/
  g_r->quads.bind.vertex_buffers[1] =
      sg_make_buffer(&(sg_buffer_desc){.size = sizeof(g_r->quads.layers),
                                       .usage =
                                           {
                                               .vertex_buffer = true,
                                               .write_transient = true,
                                           },
                                       .label = "quad-instances"});
}

static void init_base_quad_shaders_and_pipline(Renderer *g_r) {
  /*
  * sg_query_backend - возвращает текущий графический бэкенд
  (metal,d3d11,webgpu)
  * quad_shader_desc - функция созданная автоматическичерез инструмент для
  компиляции шейдеров от sokol: sokol-shdc
  * sg_make_shader - загружает шейдер в видеокарту.
  */

  sg_shader shd = sg_make_shader(quad_shader_desc(sg_query_backend()));

  /*
   * sg_make_pipeline - создает структуру конфига для настройки пайплайна
   */
  g_r->quads.pip = sg_make_pipeline(&(sg_pipeline_desc){
      /*
      * .shader = указываем какой шейдер использовать
      * .index_type = указываем как читать данные из массива
      индексов, в данном
      * случае как u16
      * .layout - структура которая описывает для шейдера как
      работать с переданными ему буффреами
      */
      .shader = shd,
      .index_type = SG_INDEXTYPE_UINT16,
      .layout =
          /*
          * .step_func = SG_VERTEXSTEP_PER_VERTEX : Для вершинного буффера
          указываем сдвигать указатель чтения буффера на каждой новой вершине
          */
      {.buffers[0].step_func = SG_VERTEXSTEP_PER_VERTEX,
       /*
       * .stride - размер одной структуры инстанса в
       байтах, чтобы gpu понимал сколько байт пропустить чтобы перейти к
       следующему инстансу
       * .step_func = SG_VERTEXSTEP_PER_INSTANCE : говорим брать данные для 4
       вершин из текущего инстанса, вместо того чтобы сдвигать инстанс после
       каждой вершины
       */
       .buffers[1] =
           {
               .stride = sizeof(QuadInstance),
               .step_func = SG_VERTEXSTEP_PER_INSTANCE,
           },
       /*
       * .attrs - привязываем конкретные поля C-структуры к переменным
       отправленным в шейдер
       * [ATTR_quad_pos] и т.д - константы сгенерированные sokol-shdc
       * .buffer_index - говорим из какого буффера читать
       * .offset - говорим с какого шага в буффере начинать чтение
       * .format - говорим как интерпертировать считанные данные
        */
       .attrs =
           {
               [ATTR_quad_pos] = {.buffer_index = 0,
                                  .offset = 0,
                                  .format = SG_VERTEXFORMAT_FLOAT2},
               [ATTR_quad_inst_pos] = {.buffer_index = 1,
                                       .offset = offsetof(QuadInstance, pos),
                                       .format = SG_VERTEXFORMAT_FLOAT2},
               [ATTR_quad_inst_size] = {.buffer_index = 1,
                                        .offset = offsetof(QuadInstance, size),
                                        .format = SG_VERTEXFORMAT_FLOAT2},
               [ATTR_quad_inst_color] = {.buffer_index = 1,
                                         .offset =
                                             offsetof(QuadInstance, color),
                                         .format = SG_VERTEXFORMAT_FLOAT4},
           }},
      /*
      * По умолчанию видеокарта просто перезаписывает старый пиксель новым,
      игнорируя альфа канал.
      * Здесь мы можем включить смешивание .enabled = true
      * src_factor_rgb = SG_BLENDFACTOR_SRC_ALPHA - берем цвет нового рисуемого
      пикселя и умножаем на его прозрачность
      * .dst_factor_rgb = SG_BLENDFACTOR_ONE_MINUS_SRC_ALPHA - берем цвет
      пикселя который уже был на экране и умноажем его на (1.0 - alpha)
      * Если alpha == 1.0, новый пиксель перекрывает старый, если 0.5, они
      смешиваются.
      */
      .colors[0].blend =
          {
              .enabled = true,
              .src_factor_rgb = SG_BLENDFACTOR_SRC_ALPHA,
              .dst_factor_rgb = SG_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
          },
      .label = "quad-pipeline"});
}

static void init_world_cell_texture(Renderer *g_r) {
  /*
  sg_make_image - создаем текстуру, которую мы будем использовать для хранения и
  передачи данных, вместо рисования.
  .pixel_format - указываем как будет закодирован каждый пиксель тектуры, в
  данном случае RG32UI, то есть Red и Green каналы, каждый по числу типа u32
  */

  g_r->world.cell_img = sg_make_image(&(sg_image_desc){
      .width = MAX_ROOM_SIZE,
      .height = MAX_ROOM_SIZE,
      .pixel_format = SG_PIXELFORMAT_RG32UI,
      .usage = {.write_transient = true},
      .label = "world-cells-img",
  });

  /*
  * Нам нужно явно указать видеокарте как будет использоваться конкретная
  текстура. Как текстура для чтения данных, как хранилище данных для записи
  или как холст для рисования
  * Мы указываем, что world_img это именно текстура.
  */

  g_r->world.cell_view = sg_make_view(&(sg_view_desc){
      .texture = {.image = g_r->world.cell_img},
      .label = "world-cells-view",
  });

  /*
  * Сэмплер управляет правилами чтения если данные попадают между пикселями
  * экрана .min_filter = SG_FILTER_NEAREST и .mag_filter = SG_FILTER_NEAREST
  отключают билинейную фильтрацию (размытие)
  * CLAMP отклюает враппинг текстуры, при выходе за края мы получаем последний
  доступный пиксель, вместо пикселя с другой стороны
  */
  g_r->world.smp = sg_make_sampler(&(sg_sampler_desc){
      .min_filter = SG_FILTER_NEAREST,
      .mag_filter = SG_FILTER_NEAREST,
      .wrap_u = SG_WRAP_CLAMP_TO_EDGE,
      .wrap_v = SG_WRAP_CLAMP_TO_EDGE,
      .label = "world-cells-smp",
  });
}

static void init_world_cell_shaders_and_pipline(Renderer *g_r) {
  sg_shader world_shd = sg_make_shader(world_shader_desc(sg_query_backend()));

  g_r->world.pip = sg_make_pipeline(&(sg_pipeline_desc){
      .shader = world_shd,
      .index_type = SG_INDEXTYPE_UINT16,
      .layout =
          {
              .buffers[0].step_func = SG_VERTEXSTEP_PER_VERTEX,
              .attrs =
                  {
                      [ATTR_world_pos] =
                          {
                              .buffer_index = 0,
                              .offset = 0,
                              .format = SG_VERTEXFORMAT_FLOAT2,
                          },
                  },
          },
      .colors[0].blend =
          {
              .enabled = true,
              .src_factor_rgb = SG_BLENDFACTOR_SRC_ALPHA,
              .dst_factor_rgb = SG_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
          },
      .label = "world-pipeline",
  });

  // Переиспользуем уже созданные вершины и индексы квадрата из основного
  // рендера
  g_r->world.bind.vertex_buffers[0] = g_r->quads.bind.vertex_buffers[0];
  g_r->world.bind.index_buffer = g_r->quads.bind.index_buffer;
  g_r->world.bind.views[VIEW_world_tex] = g_r->world.cell_view;
  g_r->world.bind.samplers[SMP_world_smp] = g_r->world.smp;
}

void render_init(App *app) {
  Renderer *g_r = get_global_renderer();
  fonts_init(app, g_r);

  init_base_quad_geometry_buffers(g_r);
  init_base_quad_instance_buffer(g_r);
  init_base_quad_shaders_and_pipline(g_r);

  init_world_cell_texture(g_r);
  init_world_cell_shaders_and_pipline(g_r);
}

void render_shutdown(void) {
  sg_destroy_pipeline(global_renderer.quads.pip);
  sg_destroy_buffer(global_renderer.quads.bind.vertex_buffers[0]);
  sg_destroy_buffer(global_renderer.quads.bind.vertex_buffers[1]);
  sg_destroy_buffer(global_renderer.quads.bind.index_buffer);

  snk_destroy_image(global_renderer.nk.snk_font_img);
  sg_destroy_sampler(global_renderer.nk.font_smp);
  sg_destroy_view(global_renderer.nk.font_view);
  sg_destroy_image(global_renderer.nk.font_img);
  // world
  sg_destroy_pipeline(global_renderer.world.pip);
  sg_destroy_sampler(global_renderer.world.smp);
  sg_destroy_view(global_renderer.world.cell_view);
  sg_destroy_image(global_renderer.world.cell_img);

  snk_shutdown();
}

void render_begin(color_t clear_color, RenderState *renderState) {

  global_renderer.world.has_world_frame = false;

  for (usize i = 0; i < LAYER_COUNT; i++) {
    global_renderer.quads.layer_counts[i] = 0;
  }
  global_renderer.clear_color = clear_color;
  struct nk_context *ctx = snk_new_frame();

  global_renderer.nk.ctx = ctx;
  nk_style_set_font(ctx, &renderState->fonts.font_regular->handle);
  nk_style_hide_cursor(ctx);
}

void render_push_quad(QuadInstance qi, RenderLayer layer) {
  if (layer >= LAYER_COUNT ||
      global_renderer.quads.layer_counts[layer] >= MAX_QUADS_PER_LAYER) {
    return;
  }
  global_renderer.quads
      .layers[layer][global_renderer.quads.layer_counts[layer]++] = qi;
}

static u32 pack_quads_into_gpu_buffer(Renderer *g_r) {
  /*
   * Мы в цикле пишем в буффер vram по одному слою инстансов за итерацию.
   * Возвращаем общее число инстансов которые отправили в vram в этом кадре
   */
  u32 total_instances = 0;
  usize byte_offset = 0;

  for (usize i = 0; i < LAYER_COUNT; i++) {
    u32 count = g_r->quads.layer_counts[i];
    if (count > 0) {
      usize chunk_size = count * sizeof(QuadInstance);
      sg_write_buffer_transient(&(sg_write_buffer_desc){
          .src = {.data = {.ptr = g_r->quads.layers[i], .size = chunk_size}},
          .dst = {.buffer = g_r->quads.bind.vertex_buffers[1],
                  .offset = byte_offset},
          .size = chunk_size,
      });
      byte_offset += chunk_size;
      total_instances += count;
    }
  }

  return total_instances;
};

static void pack_cell_world_into_gpu_buffer(Renderer *g_r) {
  if (g_r->world.has_world_frame) {
    sg_write_image_transient(&(sg_write_image_desc){
        .src = {.data = {.ptr = g_r->world.visible_cells,
                         .size = sizeof(g_r->world.visible_cells)}},
        .dst = {.image = g_r->world.cell_img},
    });
  }
}

static void open_render_pass(Renderer *g_r) {
  /*
  * render_pass это сеанс рисования кадра. Все команды sg_draw вызываются
     только между вызовами открытия и закрытия render_pass. По сути открытие и
  закрытие разграничивает разные сеансы рисования в рамках одного кадра.
  * .swapchain - это набор из буфферов окна, пока первый кадр отображается не
  переднем буффере, следущий кадр рисуется в задний буффер. Это нужно, так как
  изображение на мониторе напрямую формируется из этого буффера, и если бы он
  был один, на доли секунды пока рисовался бы новый кадр, это было бы видно на
  экране
  * sglue_swapchain() - Просто говорит выполнить ротацию буфферов.
  * .action - настройки что мы хотим сделать перед началом сеанса рисования
  * .load_action = SG_LOADACTION_CLEAR : перед началом рисования залить экран
  переданным .clear_value
  * SG_LOADACTION_LOAD загрузить в этом сеансе данные с прошлого буффера, чтобы
  продолжить рисовать поверх них (например второй рендер пасс за кадр чтобы
  наложить поверх первого что-то)
  * SG_LOADACTION_DONTCARE ничего не делает, максимально быстрый вариант, но в
  текущий буффер попадет цифровой мусор. Можно использовать только если в этом
  сеансе рисования 100% окна будет перерисовано
     */
  sg_begin_pass(
      &(sg_pass){.action = {.colors[0] = {.load_action = SG_LOADACTION_CLEAR,
                                          .clear_value = {g_r->clear_color.r,
                                                          g_r->clear_color.g,
                                                          g_r->clear_color.b,
                                                          g_r->clear_color.a}}},
                 .swapchain = sglue_swapchain()});
  /*
  По сути сейчас это единственный render_pass и он рисует сразу напрямую в
  экран. В будущем сначала нужно будет рисовать базовую картинку в текстуру, и
  запускать новый рендер пасс который добавит освещение на нее и отправит в
  буффер экрана.
  */
}

static void draw_quads(Renderer *g_r, u32 total_instances) {
  if (total_instances <= 0)
    return;
  sg_apply_pipeline(g_r->quads.pip);
  sg_apply_bindings(&g_r->quads.bind);
  /*
  Определяем данные для unifrom-полей шейдера, которые будут доступны всем
  вершинам и фрагментам при рисование
  */
  vs_params_t vs_params = {
      .screen_size = {(f32)sapp_width(), (f32)sapp_height()}};
  sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));
  /*
  Говорим рисовать с 0 элемента, по 6 вершин на инстанс, total_instances раз
  */
  sg_draw(0, 6, (int)total_instances);
}

static void draw_cell_world(Renderer *g_r) {
  if (g_r->world.has_world_frame) {
    sg_apply_pipeline(g_r->world.pip);
    sg_apply_bindings(&g_r->world.bind);

    f32 tex_px_size = (f32)MAX_ROOM_SIZE * g_r->current_view.cell_px;
    world_vs_params_t world_params = {
        .screen_size = {(f32)sapp_width(), (f32)sapp_height()},
        .quad_pos = {-g_r->current_view.sub_px_x, -g_r->current_view.sub_px_y},
        .quad_size = {tex_px_size, tex_px_size},
    };
    sg_apply_uniforms(UB_world_vs_params, &SG_RANGE(world_params));

    sg_draw(0, 6, 1);
  }
}

void render_end(void) {
  Renderer *g_r = get_global_renderer();
  u32 total_instances = pack_quads_into_gpu_buffer(g_r);
  pack_cell_world_into_gpu_buffer(g_r);
  open_render_pass(g_r); // TODO переработать в 2 рендер пасса

  draw_quads(g_r, total_instances);
  draw_cell_world(g_r);
  snk_render(sapp_width(), sapp_height());

  sg_end_pass();
  sg_commit();
}
