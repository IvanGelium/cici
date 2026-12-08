#include "game/game.h"
#include "engine/logger.h"
#include "game/fixed.h"
#include <string.h>

void room_tick(Room *room, PlayerSessionSlot *player_slot, PlayerInput input) {
  const fixed_t speed = fp_from_int(240) / 60;
  if (input.actions[ACTION_MOVE_LEFT]) {
    player_slot->player_x -= speed;
  }
  if (input.actions[ACTION_MOVE_RIGHT]) {
    player_slot->player_x += speed;
  }
  if (input.actions[ACTION_MOVE_UP]) {
    player_slot->player_y -= speed;
  }
  if (input.actions[ACTION_MOVE_DOWN]) {
    player_slot->player_y += speed;
  }

  player_slot->prev_input = input;
  room->tick++;
}

void rollback_save(PlayerSessionSlot *slot, const Room *room,
                   PlayerInput input) {
  u32 idx = (u32)(room->tick & ROLLBACK_TICKS_MASK);
  RoomSnapshot *snap = &slot->rollback_ring[idx];

  snap->tick = room->tick;
  snap->room_id = room->id;
  snap->entity_count = room->entity_count;
  snap->inputs[0] = input;

  usize cells_bytes = sizeof(Cell) * (usize)room->width * (usize)room->height;
  memcpy(snap->cells, room->cells, cells_bytes);
  memcpy(snap->entities, room->entities, sizeof(Entity) * room->entity_count);
}

void rollback_load(const PlayerSessionSlot *slot, Room *room, u64 target_tick) {
  u32 idx = (u32)(target_tick & ROLLBACK_TICKS_MASK);
  const RoomSnapshot *snap = &slot->rollback_ring[idx];

  room->tick = snap->tick;
  room->entity_count = snap->entity_count;

  usize cells_bytes = sizeof(Cell) * (usize)room->width * (usize)room->height;
  memcpy(room->cells, snap->cells, cells_bytes);
  memcpy(room->entities, snap->entities, sizeof(Entity) * snap->entity_count);
}
