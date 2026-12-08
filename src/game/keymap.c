#include "game/keymap.h"
#include "engine/logger.h"
#include "sokol/sokol_app.h"

static GameAction key_map[512] = {
    [SAPP_KEYCODE_A] = ACTION_MOVE_LEFT,
    [SAPP_KEYCODE_LEFT] = ACTION_MOVE_LEFT,
    [SAPP_KEYCODE_D] = ACTION_MOVE_RIGHT,
    [SAPP_KEYCODE_RIGHT] = ACTION_MOVE_RIGHT,
    [SAPP_KEYCODE_W] = ACTION_MOVE_UP,
    [SAPP_KEYCODE_S] = ACTION_MOVE_DOWN,
    [SAPP_KEYCODE_SPACE] = ACTION_JUMP,
    [SAPP_KEYCODE_LEFT_SHIFT] = ACTION_DASH,
    [SAPP_KEYCODE_Q] = ACTION_ABILITY,

};

static GameAction mouse_map[8] = {
    [SAPP_MOUSEBUTTON_LEFT] = ACTION_PRIMARY_ATTACK,
    [SAPP_MOUSEBUTTON_RIGHT] = ACTION_SECONDARY_ATTACK,
};

void set_action(PlayerInput *raw, GameAction action, bool is_down) {
  if (action == ACTION_NONE)
    return;
  raw->actions[action] = is_down;
  if (is_down) {
    raw->latched[action] = true;
  }
}

void handle_key(PlayerInput *raw, const sapp_event *event) {
  if (event->key_repeat)
    return;
  bool is_down = (event->type == SAPP_EVENTTYPE_KEY_DOWN);
  GameAction action = key_map[event->key_code];
  set_action(raw, action, is_down);
}

void handle_mouse_move(PlayerInput *raw, const sapp_event *event) {
  raw->aim_x = (i32)event->mouse_x;
  raw->aim_y = (i32)event->mouse_y;
}

void handle_mouse_button(PlayerInput *raw, const sapp_event *event) {
  if (event->mouse_button == SAPP_MOUSEBUTTON_LEFT ||
      event->mouse_button == SAPP_MOUSEBUTTON_RIGHT) {
    bool is_down = (event->type == SAPP_EVENTTYPE_MOUSE_DOWN);
    GameAction action = mouse_map[event->mouse_button];
    raw->actions[action] = is_down;
    set_action(raw, action, is_down);
  }
}

void handle_input(PlayerInput *raw, const sapp_event *event) {
  switch (event->type) {
  case SAPP_EVENTTYPE_MOUSE_MOVE:
    handle_mouse_move(raw, event);
    break;
  case SAPP_EVENTTYPE_KEY_DOWN:
    handle_key(raw, event);
    break;
  case SAPP_EVENTTYPE_KEY_UP:
    handle_key(raw, event);
    break;
  case SAPP_EVENTTYPE_MOUSE_DOWN:
    handle_mouse_button(raw, event);
    break;
  case SAPP_EVENTTYPE_MOUSE_UP:
    handle_mouse_button(raw, event);
    break;

  default:
    return;
  }
}