#include "game/render/camera.h"
#include "engine/render.h"
#include "game/fixed.h"
#include <math.h>
#include <string.h>

static inline void camera_smooth_approach(f32 *cur_x, f32 *cur_y, f32 target_x,
                                          f32 target_y, f32 sharpness,
                                          double dt) {
  f32 fdt = (f32)dt;
  f32 t = 1.0f - expf(-sharpness * fdt);

  *cur_x += (target_x - *cur_x) * t;
  *cur_y += (target_y - *cur_y) * t;
}

static CameraView camera_calc_view(const Camera *cam, const WindowState *win,
                                   u16 room_w, u16 room_h) {
  CameraView view = {0};

  f32 zoom = (cam->zoom > 0.1f) ? cam->zoom : 1.0f;
  view.cell_px = BASE_CELL_PIXEL_SIZE * zoom;

  // Сколько клеток помещается в экран
  f32 exact_vis_w = win->width_f / view.cell_px;
  f32 exact_vis_h = win->height_f / view.cell_px;

  // Левый верхний угол камеры в мировых клетках (с дробной частью)
  f32 left = (cam->anchor_x + cam->offset_x) - (exact_vis_w * 0.5f);
  f32 top = (cam->anchor_y + cam->offset_y) - (exact_vis_h * 0.5f);

  // Ограничиваем (clamp) камеру границами комнаты, чтобы не выйти за пределы
  // массива
  f32 max_left = (f32)room_w - exact_vis_w;
  f32 max_top = (f32)room_h - exact_vis_h;

  if (max_left < 0.0f)
    max_left = 0.0f;
  if (max_top < 0.0f)
    max_top = 0.0f;

  if (left < 0.0f)
    left = 0.0f;
  if (top < 0.0f)
    top = 0.0f;
  if (left > max_left)
    left = max_left;
  if (top > max_top)
    top = max_top;

  // Целая часть — индекс начальной клетки для memcpy
  view.start_x = (i32)left;
  view.start_y = (i32)top;

  // Дробная часть — сдвиг текстуры в экранных пикселях для плавного движения
  view.sub_px_x = (left - (f32)view.start_x) * view.cell_px;
  view.sub_px_y = (top - (f32)view.start_y) * view.cell_px;

  // Количество клеток для копирования (+2 клетки запаса на дробный сдвиг и
  // округление)
  view.vis_w = (i32)exact_vis_w + 2;
  view.vis_h = (i32)exact_vis_h + 2;

  // Гарантируем, что не вылезем за правый и нижний край комнаты при чтении
  if (view.start_x + view.vis_w > (i32)room_w) {
    view.vis_w = (i32)room_w - view.start_x;
  }
  if (view.start_y + view.vis_h > (i32)room_h) {
    view.vis_h = (i32)room_h - view.start_y;
  }

  // Защита от выхода за максимальный размер буфера текстуры (1024x1024)
  if (view.vis_w > MAX_ROOM_SIZE)
    view.vis_w = MAX_ROOM_SIZE;
  if (view.vis_h > MAX_ROOM_SIZE)
    view.vis_h = MAX_ROOM_SIZE;

  return view;
}

static void render_copy_visible_cells(const Room *room, const CameraView *view,
                                      Cell *dst_buffer, i32 dst_stride) {
  if (view->vis_w <= 0 || view->vis_h <= 0) {
    return;
  }

  usize row_bytes = (usize)view->vis_w * sizeof(Cell);

  for (i32 y = 0; y < view->vis_h; y++) {
    const Cell *src_row =
        &room->cells[(view->start_y + y) * room->width + view->start_x];
    Cell *dst_row = &dst_buffer[y * dst_stride];
    memcpy(dst_row, src_row, row_bytes);
  }
}

void update_camera(App *app) {
  if (app->state != SCREEN_GAME)
    return;

  Camera *cm = &app->render.camera;
  f32 fpx = fp_to_f32(app->session.players->player_x);
  f32 fpy = fp_to_f32(app->session.players->player_y);
  CameraTarget tg =
      app->render.camera.follow_player
          ? (CameraTarget){.x = fpx,
                           .y = fpy,
                           .room_idx = app->session.players->current_room_idx}
          : app->render.camera.target;

  f32 sharp = 10.0f;
  camera_smooth_approach(&cm->anchor_x, &cm->anchor_y, tg.x, tg.y, sharp,
                         app->window.render_dt);
  Room *rm = &app->session.meta.current_dungeon.rooms[tg.room_idx];
  if (!rm || !rm->cells)
    return;
  CameraView cv = camera_calc_view(cm, &app->window, rm->width, rm->height);

  u16 dst_stride = MAX_ROOM_SIZE;
  Renderer *g_r = get_global_renderer();
  render_copy_visible_cells(rm, &cv, g_r->world.visible_cells, dst_stride);
  g_r->current_view = cv;
  g_r->world.has_world_frame = true;
}
