#pragma once
#include "game/types.h"
#define BASE_CELL_PIXEL_SIZE 4.0f

typedef struct {
  i32 start_x; // Левая верхняя клетка в массиве room->cells
  i32 start_y;
  i32 vis_w;    // Сколько клеток копировать по ширине (с запасом под сдвиг)
  i32 vis_h;    // Сколько клеток копировать по высоте
  f32 sub_px_x; // Дробный сдвиг в экранных пикселях (0.0 .. cell_px) для
                // плавности
  f32 sub_px_y;
  f32 cell_px; // Итоговый размер 1 клетки на экране в пикселях (4.0f * zoom)
} CameraView;

void update_camera(App *app);