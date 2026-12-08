#include "dev_console.h"
#include "engine/logger.h"
#include "ui.h"
#include <string.h>

#define INPUT_BUF_SIZE 256

static struct {
  bool is_open;
  char input_buf[INPUT_BUF_SIZE];
  int last_log_count;
  bool focus_input;
} ui = {0};

static void execute_command(const char *cmd) {
  if (cmd[0] == '\0')
    return;

  log_print("> %s", cmd);

  if (strcmp(cmd, "clear") == 0) {
    log_clear();
  } else if (strcmp(cmd, "help") == 0) {
    log_print("Available commands: help, clear");
  } else {
    log_print("Unknown command: '%s'", cmd);
  }
}

void console_init(void) {
  memset(&ui, 0, sizeof(ui));
  log_print("DevConsole initialized. Press '~' to toggle.");
}

bool console_is_open(void) { return ui.is_open; }

bool console_handle_event(const sapp_event *ev) {
  // 1. Перехват тильды (~) работает всегда (и когда открыта, и когда закрыта)
  if (ev->type == SAPP_EVENTTYPE_KEY_DOWN &&
      ev->key_code == SAPP_KEYCODE_GRAVE_ACCENT) {
    if (!ev->key_repeat) {
      ui.is_open = !ui.is_open;
      if (ui.is_open) {
        ui.focus_input = true;
      }
    }
    return true; // Блокируем тильду, чтобы она не напечаталась в поле ввода
  }

  if (ev->type == SAPP_EVENTTYPE_CHAR) {
    uint32_t c = ev->char_code;
    // '`' (96), '~' (126), 'ё' (1105), 'Ё' (1025)
    if (c == '`' || c == '~' || c == 1105 || c == 1025) {
      return true; // Поглощаем символ, чтобы он не попал в поле ввода Nuklear
    }
  }

  // 2. Если консоль закрыта, она больше ни на что не реагирует
  if (!ui.is_open) {
    return false;
  }

  // 3. Если консоль открыта — перехватываем только Enter для отправки команды
  if (ev->type == SAPP_EVENTTYPE_KEY_DOWN &&
      ev->key_code == SAPP_KEYCODE_ENTER) {
    execute_command(ui.input_buf);
    ui.input_buf[0] = '\0';
    ui.focus_input = true;
    return true;
  }

  // 4. Все остальные кнопки и клики мыши возвращают false,
  // чтобы они спокойно дошли до snk_handle_event(ev) в main.c!
  return false;
}
void console_draw(struct nk_context *ctx) {
  if (!ui.is_open) {
    return;
  }

  float w = (float)sapp_width();
  float h = (float)sapp_height() * 0.45f; // Консоль занимает верхние 45% экрана

  struct nk_rect bounds = nk_rect(0, 0, w, h);
  nk_flags flags = NK_WINDOW_BORDER | NK_WINDOW_TITLE | NK_WINDOW_NO_SCROLLBAR;

  if (nk_begin(ctx, "Developer Console", bounds, flags)) {
    // Вычисляем высоту области логов (высота окна минус шапка и поле ввода)
    float log_height = h - 75.0f;
    if (log_height < 50.0f)
      log_height = 50.0f;

    // Область вывода логов
    nk_layout_row_dynamic(ctx, log_height, 1);
    if (nk_group_begin(ctx, "LogHistory", NK_WINDOW_BORDER)) {
      int count = log_get_count();
      for (int i = 0; i < count; i++) {
        nk_layout_row_dynamic(ctx, 18, 1);
        nk_label(ctx, log_get_line(i), NK_TEXT_LEFT);
      }

      // Автопрокрутка вниз при появлении новых сообщений
      if (count != ui.last_log_count) {
        nk_group_set_scroll(ctx, "LogHistory", 0, 999999);
        ui.last_log_count = count;
      }
      nk_group_end(ctx);
    }

    // Поле ввода команды
    nk_layout_row_dynamic(ctx, 26, 1);
    if (ui.focus_input) {
      nk_edit_focus(ctx, NK_EDIT_DEFAULT);
      ui.focus_input = false;
    }
    nk_edit_string_zero_terminated(ctx, NK_EDIT_FIELD, ui.input_buf,
                                   INPUT_BUF_SIZE, nk_filter_default);
  }
  nk_end(ctx);
}
