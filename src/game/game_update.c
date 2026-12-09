#include "game/game_update.h"
#include "engine/gamepad.h"
#include "engine/logger.h"
#include "game/game.h"
#include <stdio.h>
#include <string.h>

static PlayerInput gather_tick_input(App *app) {
  PlayerInput input = app->raw_input;
  for (int i = 0; i < ACTION_COUNT; i++) {
    input.actions[i] |= app->raw_input.latched[i];
  }

  memset(app->raw_input.latched, 0, sizeof(app->raw_input.latched));

  GamepadState pad = gamepad_poll(0);
  if (pad.connected) {
    input.actions[ACTION_MOVE_LEFT] |= pad.dpad_left || (pad.stick_lx < -300);
    input.actions[ACTION_MOVE_RIGHT] |= pad.dpad_right || (pad.stick_lx > 300);
    input.actions[ACTION_MOVE_UP] |= pad.dpad_up || (pad.stick_ly < -300);
    input.actions[ACTION_MOVE_DOWN] |= pad.dpad_down || (pad.stick_ly > 300);
    input.actions[ACTION_JUMP] |= pad.a;
    input.actions[ACTION_PRIMARY_ATTACK] |= pad.rb || (pad.trigger_r > 50);
    input.stick_lx = pad.stick_lx;
    input.stick_ly = pad.stick_ly;
  }

  return input;
}

void game_loop_update(App *app) {
  if (app->state == SCREEN_BOOT) {
    app->state_timer += (f32)app->window.raw_dt;
    if (app->state_timer >= 3.0f) {
      app->state = SCREEN_MAIN_MENU;
      app->state_timer = 0.0f;
    }
    return;
  }
  if (app->state != SCREEN_GAME) {
    memset(app->raw_input.latched, 0, sizeof(app->raw_input.latched));
    return;
  }

  PlayerSessionSlot *slot = &app->session.players[0];
  Room *room = &app->session.meta.current_dungeon.rooms[slot->current_room_idx];
  if (room->status != ROOM_STATUS_ACTIVE)
    return;

  app->accumulator += app->window.raw_dt;
  const double TICK_DT = 1.0 / 60.0;

  while (app->accumulator >= TICK_DT) {

    PlayerInput input = gather_tick_input(
        app); // Твоя функция объединения raw + latched + gamepad
    rollback_save(slot, room, input);
    room_tick(room, slot, input);

    app->accumulator -= TICK_DT;
    app->window.alpha = app->accumulator;
  }
}
