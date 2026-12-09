#include "game/save_system.h"
#include <stdio.h>
#include <string.h>
// TODO: Загрузка профиля игрока, настроек (AppConfig) и списка сейвов с диска
static void alloc_room_snapshot(mem_arena *arena, RoomSnapshot *snap) {
  snap->cells = (Cell *)mem_arena_push(arena, sizeof(Cell) * MAX_ROOM_SIZE *
                                                  MAX_ROOM_SIZE);
  snap->entities =
      (Entity *)mem_arena_push(arena, sizeof(Entity) * MAX_ENTITIES);
}

// Создает новую сессию в ОЗУ (пока на 1 игрока) и резервирует всю память в
// perm_arena
static void session_create_default(App *app) {
  Session *s = &app->session;
  memset(s, 0, sizeof(Session));

  app->session.seed = generate_session_seed();
  pcg32_rng meta_rng = {0};
  rng_seed(&meta_rng, app->session.seed, RNG_STREAM_META_OVERWORLD);
  app->session.meta_rng = meta_rng;

  s->player_count = 1;
  s->is_in_raid = true; // Пока стартуем сразу в режиме рейда
  s->meta_arena = app->perm_arena;

  // 1. Выделяем память под мета-инвентарь лагеря
  MetaProgression *meta = &s->meta;
  meta->metaInventory = (MetaInventorySlot *)mem_arena_push(
      s->meta_arena, sizeof(MetaInventorySlot) * MAX_META_INVENTORY);

  // 2. Резервируем пул комнат для текущего данжа (пока без генерации самой
  // карты!)
  pcg32_rng dung_rng = {0};
  u64 dung_seed = rng_u32(&app->session.meta_rng);
  rng_seed(&dung_rng, dung_seed, RNG_STREAM_DUNGEON_SEED);
  Dungeon *d = &meta->current_dungeon;
  d->seed = dung_seed;
  d->dung_rng = dung_rng;
  d->dungeon_arena = app->perm_arena;
  d->macro_arena = app->perm_arena;
  d->room_counter = 0;
  d->rooms = (Room *)mem_arena_push(d->dungeon_arena,
                                    sizeof(Room) * MAX_DUNGEON_ROOMS);

  for (u32 i = 0; i < MAX_DUNGEON_ROOMS; i++) {
    Room *r = &d->rooms[i];
    r->id = i;
    r->status = ROOM_STATUS_SLEEPING;
    r->cells = (Cell *)mem_arena_push(
        d->dungeon_arena, sizeof(Cell) * MAX_ROOM_SIZE * MAX_ROOM_SIZE);
    r->chunks = (Chunk *)mem_arena_push(d->dungeon_arena,
                                        sizeof(Chunk) * MAX_CHUNKS_PER_ROOM);
    r->entities = (Entity *)mem_arena_push(d->dungeon_arena,
                                           sizeof(Entity) * MAX_ENTITIES);
    r->entry_points = (EntryPoint *)mem_arena_push(
        d->dungeon_arena, sizeof(EntryPoint) * MAX_ENTRY_POINTS);
  }

  // 3. Резервируем буферы Rollback и перемотки времени для активных игроков
  for (u8 p = 0; p < s->player_count; p++) {
    PlayerSessionSlot *slot = &s->players[p];
    slot->current_room_idx = 0;

    for (u32 t = 0; t < ROLLBACK_TICKS; t++) {
      alloc_room_snapshot(s->meta_arena, &slot->rollback_ring[t]);
    }
    // WIP: Когда вернемся к перемотке времени, раскомментируем выделение
    // rewind_ring: for (u32 k = 0; k < REWIND_KEYFRAMES; k++) {
    //     alloc_room_snapshot(s->meta_arena, &slot->rewind_ring[k]);
    // }
  }
}

static void save_write_session(const Session *session) {
  UNUSED(session);
  // WIP: Сериализация Session и MetaProgression на диск
  printf("[SaveSystem] Запись дефолтной сессии на диск (заглушка).\n");
}

void load_profile(App *app) {
  memset(&app->profile, 0, sizeof(SaveProfile));
  memset(&app->config, 0, sizeof(AppConfig));

  // WIP: Попытка прочитать файл сохранения с диска
  bool save_found = false;

  if (!save_found) {
    printf(
        "[SaveSystem] Сейв не найден. Инициализируем новую сессию в ОЗУ...\n");
    session_create_default(app);
    save_write_session(&app->session);
  }
}

void load_session(App *app) {
  app->session.players[0].current_room_idx = 1;
  app->session.meta.current_dungeon.rooms[1].status = ROOM_STATUS_ACTIVE;
  app->session.players[0].player_x = 200;
  app->session.players[0].player_y = 200;
  u16 x = 600;
  u16 y = 400;
  app->session.meta.current_dungeon.rooms[1].width = x;
  app->session.meta.current_dungeon.rooms[1].height = y;
  pcg32_rng rng = app->session.meta.current_dungeon.dung_rng;
  for (usize i = 0; i < x * y; i++) {

    if (rng_chance(&rng, 33)) {
      app->session.meta.current_dungeon.rooms[1].cells[i] =
          (Cell){.mat = MAT_BEDROCK};
    } else if (rng_chance(&rng, 33)) {
      app->session.meta.current_dungeon.rooms[1].cells[i] =
          (Cell){.mat = MAT_SAND};
    }
  }

  printf("%s\n", "Система загрузки (save_system.c) пока не добавлена.");
  app->state = SCREEN_GAME;
  app->render.camera.follow_player = true;
}