#pragma once

#include "base.h"
#include "game/types.h"

void room_tick(Room *room, PlayerSessionSlot *player_slot, PlayerInput input);
void rollback_save(PlayerSessionSlot *slot, const Room *room,
                   PlayerInput input);
void rollback_load(const PlayerSessionSlot *slot, Room *room, u64 target_tick);