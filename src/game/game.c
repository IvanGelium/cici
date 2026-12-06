#include "game.h"
#include <string.h> // memcpy
#include <string.h>

void game_init(GameState *state) {
  memset(state, 0, sizeof(GameState));
  state->player_x = 400;
  state->player_y = 300;
}

void game_tick(GameState *state, PlayerInput input) {
  const i32 speed = 4;

  if (input.move_left)
    state->player_x -= speed;
  if (input.move_right)
    state->player_x += speed;
  if (input.move_up)
    state->player_y -= speed;
  if (input.move_down)
    state->player_y += speed;

  // Проверка "кнопка нажата прямо в этом тике, а в прошлом была отпущена"
  bool fire_just_pressed = input.fire && !state->prev_input.fire;
  if (fire_just_pressed) {
    // Спавн пули в сторону input.aim_x, input.aim_y
  }

  state->prev_input = input;
  state->tick++;
}

void rollback_save(RollbackHistory *hist, const GameState *state,
                   PlayerInput input) {
  u32 slot = state->tick & HISTORY_MASK;
  hist->states[slot] = *state;
  hist->inputs[slot] = input;
}

void rollback_load(const RollbackHistory *hist, GameState *state,
                   u32 target_tick) {
  u32 slot = target_tick & HISTORY_MASK;
  *state = hist->states[slot];
}
