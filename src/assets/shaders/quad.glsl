@vs vs
// Данные, общие для всего кадра (размер экрана)
layout(binding=0) uniform vs_params {
    vec2 screen_size;
};

// Базовые вершины единичного квадрата (0..1)
layout(location=0) in vec2 pos;

// Данные конкретного прямоугольника (Instance data)
layout(location=1) in vec2 inst_pos;
layout(location=2) in vec2 inst_size;
layout(location=3) in vec4 inst_color;

out vec4 color;

void main() {
    // 1. Вычисляем позицию вершины в пикселях экрана
    vec2 pixel_pos = inst_pos + pos * inst_size;

    // 2. Переводим пиксели (0 .. screen_size) в стандартные координаты GPU (-1 .. +1)
    vec2 ndc = (pixel_pos / screen_size) * 2.0 - 1.0;

    // 3. Переворачиваем ось Y, чтобы (0, 0) был в левом ВЕРХНЕМ углу (как в 2D-играх)
    gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
    color = inst_color;
}
@end

@fs fs
in vec4 color;
out vec4 frag_color;

void main() {
    // Просто красим пиксель в переданный цвет
    frag_color = color;
}
@end

@program quad vs fs
