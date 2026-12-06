#ifndef RENDER_H
#define RENDER_H

#include "base.h" // f32, u32

typedef struct {
  f32 r, g, b, a;
} color_t;

// Инициализация рендера (создает буферы и пайплайн в video-памяти)
void render_init(void);
void render_shutdown(void);

// Начало и конец кадра (очистка экрана и отправка всех прямоугольников на GPU)
void render_begin(color_t clear_color);
void render_end(void);

// Добавить прямоугольник в очередь отрисовки текущего кадра
void render_quad(f32 x, f32 y, f32 w, f32 h, color_t color);

#endif // RENDER_H
