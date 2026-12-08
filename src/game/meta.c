
#include "game/types.h"

usize align_up(usize size, usize alignment) {
  return (size + (alignment - 1)) & ~(alignment - 1);
}

usize calc_perm_arena_size(void) {
  usize single_room =
      align_up(sizeof(Cell) * (MAX_ROOM_SIZE * MAX_ROOM_SIZE), ARENA_ALIGN) +
      align_up(sizeof(Chunk) * MAX_CHUNKS_PER_ROOM, ARENA_ALIGN) +
      align_up(sizeof(Entity) * MAX_ENTITIES, ARENA_ALIGN) +
      align_up(sizeof(EntryPoint) * MAX_ENTRY_POINTS, ARENA_ALIGN);

  usize dungeon_mem = align_up(sizeof(Room) * MAX_DUNGEON_ROOMS, ARENA_ALIGN) +
                      (single_room * MAX_DUNGEON_ROOMS);

  usize weapons_mem =
      align_up(sizeof(Cell) * (MAX_WEAPON_GRID_SIZE * MAX_WEAPON_GRID_SIZE),
               ARENA_ALIGN) *
      MAX_ACTIVE_WEAPONS_PER_PLAYER * MAX_PLAYERS;

  usize history_mem =
      single_room * (ROLLBACK_TICKS + REWIND_KEYFRAMES) * MAX_PLAYERS;

  usize macro_mem =
      align_up(sizeof(EntryPoint) * MAX_DUNGEON_ROOMS * MAX_ENTRY_POINTS,
               ARENA_ALIGN) +
      align_up(MACRO_SQUAD_STRUCT_SIZE * MAX_MACRO_SQUADS, ARENA_ALIGN);

  usize meta_mem =
      align_up(sizeof(MetaInventorySlot) * MAX_META_INVENTORY, ARENA_ALIGN) +
      align_up(ARCHIVE_ENTRY_SIZE * MAX_ARCHIVED_DUNGEONS, ARENA_ALIGN);

  usize total = dungeon_mem + weapons_mem + history_mem + macro_mem + meta_mem;
  return align_up(total, OS_PAGE_SIZE);
}
