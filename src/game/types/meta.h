// game/meta.h
#pragma once
#include "base.h"
#include "engine/arena.h"
#include "engine/rng.h"
#include "enums.h"
#include "game/fixed.h"
#include "macro_sim.h"

#define MAX_PLAYERS 4
#define MAX_DUNGEON_ROOMS 8 // TODO: Вернуть 64 для релиза
#define MAX_ENTITIES 4096
#define MAX_ROOM_SIZE 1024
#define CHUNK_SIZE 32
#define MAX_CHUNKS_PER_ROOM                                                    \
  ((MAX_ROOM_SIZE / CHUNK_SIZE) * (MAX_ROOM_SIZE / CHUNK_SIZE))
#define MAX_ENTRY_POINTS 16
#define ROLLBACK_TICKS 16
#define ROLLBACK_TICKS_MASK (ROLLBACK_TICKS - 1)
#define REWIND_KEYFRAMES 60
#define MAX_ACTIVE_WEAPONS_PER_PLAYER 2
#define MAX_WEAPON_GRID_SIZE 120
#define MAX_MACRO_SQUADS 256
#define MACRO_SQUAD_STRUCT_SIZE 64
#define MAX_META_INVENTORY 512
#define MAX_ARCHIVED_DUNGEONS 64
#define ARCHIVE_ENTRY_SIZE 256
#define ARENA_ALIGN 64
#define OS_PAGE_SIZE 4096

// ============================================================================
// 1. КЛЕТКА И ЧАНКИ (8 БАЙТ)
// ============================================================================

typedef struct {
  // Байт 0: Основной материал (MaterialID)
  u8 mat;

  // Байт 1: Статус обновления за тик (1 бит) + Время жизни / стадия (7 бит:
  // 0..127)
  u8 updated : 1;
  u8 life : 7;

  // Байт 2: Динамические флаги (4 бита) + Нагрузка / Сопромат (4 бита: 0..15)
  u8 is_burning : 1;   // Горит прямо сейчас
  u8 is_charred : 1;   // Обуглено / закалено / изменено температурой
  u8 is_free_fall : 1; // В свободном падении (пробуждает соседний песок)
  u8 is_wet : 1;       // Влажная клетка (защищает от возгорания)
  u8 load : 4; // Текущая нагрузка на блок (при превышении порога — обрушение)

  // Байт 3: Магия — 4 бита заряда (0..15) + 4 бита аспектов (стихий/свойств)
  u8 mag_charge : 4;   // Сила магического заряда
  u8 aspect_force : 1; // Аспект Силы (кинетика, толчок, разрушение)
  u8 aspect_mater : 1; // Аспект Материи (создание, уплотнение, трансмутация)
  u8 aspect_time : 1;  // Аспект Времени (ускорение, замедление, стазис)
  u8 aspect_soul : 1;  // Аспект Души (жизнь, разум, привязка к сущностям)

  // Байт 4: Нелинейная температура (-273°C .. +20000°C)
  u8 temp;

  // Байт 5: Инерция / Скорость по X и Y (-8 .. +7 клеток/тик)
  i8 vx : 4;
  i8 vy : 4;

  // Байт 6: Наложенный материал (пропитка жидкостью / газ в той же клетке)
  u8 overlay_mat;

  // Байт 7: Концентрация наложения (0..15) + Полярность магии + Служебные флаги
  u8 overlay_amount : 4;
  u8 mag_pol : 1;    // Полярность магии: Жизнь (1) / Смерть (0)
  u8 is_pinned : 1;  // Жестко закреплено (якорь для оружия и конструкций)
  u8 is_trigger : 1; // Активировано касанием сущности / рунный сенсор
  u8 reserv : 1;     // 1 бит в резерве
} Cell;
_Static_assert(sizeof(Cell) == 8, "Cell must be 8 bytes");

// Активная область чанка 32x32 (для пропуска спящих участков комнаты)
typedef struct {
  bool is_dirty;
  u8 min_x, min_y;
  u8 max_x, max_y;
} Chunk;

// ============================================================================
// 2. КОМНАТА И ДАНЖ
// ============================================================================

// Точка входа / выхода (двери, порталы, шахты между комнатами)
typedef struct {
  u16 x;
  u16 y;
  u32 target_room_id; // Куда ведет этот переход
  bool isSideEntry;
} EntryPoint;

// Активная сущность внутри комнаты (игрок, враг, снаряд, летящий пиксель)
typedef struct {
  bool is_active;
  u8 owner_id;
  i32 x, y;
  i32 vx, vy;
  u16 hp;
} Entity;

// Комната подземелья (данные лежат в dungeon_arena)
typedef struct {
  u32 id;
  RoomStatus status;
  u16 width;
  u16 height;

  EntryPoint *entry_points;
  u32 entry_point_count;
  u64 tick;
  Entity *entities;
  u32 entity_count;

  RoomMacroData macro;

  Cell *cells;   // Массив размером width * height в dungeon_arena
  Chunk *chunks; // Массив размером (width / CHUNK_SIZE) * (height / CHUNK_SIZE)
} Room;

// Текущее подземелье (живет пока игроки находятся в рейде)
typedef struct {
  u64 seed;
  pcg32_rng dung_rng;
  mem_arena *dungeon_arena; // Хранит клетки, чанки и сущности всех комнат данжа
  mem_arena
      *macro_arena; // Хранит граф связей и данные глобальной симуляции данжа

  Room *rooms;
  u32 room_counter;
  u32 danger_level; // Глобальный показатель опасности данжа
} Dungeon;

// ============================================================================
// 3. МЕТА-ПРОГРЕССИЯ
// ============================================================================

typedef struct {
  u32 id;
} MetaItem;

typedef struct {
  MetaItem item;
  u32 count;
} MetaInventorySlot;

// Мета-прогрессия (лагерь, общие ресурсы, активный данж и архив пройденных
// данжей)
typedef struct {
  void *resources; // Заглушка: золото, провизия, материалы лагеря
  MetaInventorySlot *metaInventory; // Склад предметов в лагере
  u64 session_time;                 // Глобальное игровое время с начала сессии
  Dungeon current_dungeon;          // Активный данж в ОЗУ
  void *history; // Заглушка: архив посещенных данжей (ссылки на диск)
} MetaProgression;

// ============================================================================
// 4. СЕССИЯ
// ============================================================================

typedef struct {
  bool actions[ACTION_COUNT]; // Текущее состояние кнопок (held)
  bool latched[ACTION_COUNT]; // Защелка быстрых нажатий за кадр (just pressed)
  i16 stick_lx;               // -1000 .. +1000
  i16 stick_ly;               // -1000 .. +1000
  u8 trigger_r;               // 0 .. 255
  i32 aim_x;
  i32 aim_y;
} PlayerInput;

typedef struct {
  u64 tick;
  u32 room_id;
  Cell *cells;      // Указатель на клетки комнаты
  Entity *entities; // Указатель на сущности комнаты
  u32 entity_count;
  PlayerInput inputs[MAX_PLAYERS]; // Ввод игроков в этой комнате на данном тике
} RoomSnapshot;

typedef struct {
  u32 current_room_idx; // id комнаты где находится игрок
  fixed_t player_x;
  fixed_t player_y;
  PlayerInput prev_input;                     // Ввод прошлого тика
  RoomSnapshot rollback_ring[ROLLBACK_TICKS]; // Кольцевой буфер ролбэка
  RoomSnapshot rewind_ring[REWIND_KEYFRAMES]; // Ключевые кадры перемотки
} PlayerSessionSlot;

typedef struct {
  u64 seed;
  pcg32_rng meta_rng;
  u8 player_count;
  bool is_multiplayer;
  bool is_in_raid;
  mem_arena *meta_arena;
  MetaProgression meta;
  PlayerSessionSlot players[MAX_PLAYERS];
} Session;

usize align_up(usize size, usize alignment);