// game/enums.h
#pragma once

// ============================================================================
// 1. ВВОД И СОСТОЯНИЯ ПРИЛОЖЕНИЯ
// ============================================================================

// Абстрактные игровые действия (не зависят от конкретных клавиш)
typedef enum {
  ACTION_NONE = 0,
  ACTION_MOVE_LEFT,
  ACTION_MOVE_RIGHT,
  ACTION_MOVE_UP,
  ACTION_MOVE_DOWN,
  ACTION_JUMP,
  ACTION_PRIMARY_ATTACK,
  ACTION_SECONDARY_ATTACK,
  ACTION_ABILITY,
  ACTION_DASH,
  ACTION_COUNT
} GameAction;

// Глобальные экраны / состояния программы
typedef enum {
  SCREEN_NONE = 0,
  SCREEN_BOOT,
  SCREEN_MAIN_MENU,
  SCREEN_GAME,
  SCREEN_OVERWORLD,
  SCREEN_LOAD,
  SCREEN_PAUSE_MENU,
  SCREEN_COUNT,
} AppState;

// ============================================================================
// 2. КЛЕТОЧНЫЙ АВТОМАТ И МАТЕРИАЛЫ
// ============================================================================

// Идентификаторы материалов (1 байт: до 256 материалов)
typedef enum {
  MAT_EMPTY = 0,
  MAT_BEDROCK, // Неразрушимая порода (границы комнат)
  MAT_STONE,   // Камень (твердый, держит высокую нагрузку)
  MAT_DIRT,    // Земля (твердая, легко копается, слабая нагрузка)
  MAT_SAND,    // Песок (сыпучий, осыпается по диагонали)
  MAT_WATER,   // Вода (жидкость, растекается, тушит огонь)
  MAT_WOOD,    // Дерево (твердое, горит, обугливается)
  MAT_FIRE,    // Огонь (газ/частица, живет ограниченное число тиков)
  MAT_SMOKE,   // Дым (газ, поднимается вверх и рассеивается)
  MAT_STEAM,   // Пар (газ, образуется при кипении воды, конденсируется)
  MAT_COUNT
} MaterialID;

// Агрегатное состояние материала (определяет базовые правила движения)
typedef enum {
  STATE_EMPTY = 0,
  STATE_SOLID,  // Неподвижный блок (проверяет только сопромат/нагрузку)
  STATE_POWDER, // Сыпучее тело (падает вниз, скатывается по диагонали)
  STATE_LIQUID, // Жидкость (падает вниз, скатывается и растекается в стороны)
  STATE_GAS,    // Газ (поднимается вверх, сдувается ветром)
} MaterialState;

// Статические свойства материала (битовая маска для MaterialDef)
enum {
  MAT_FLAG_NONE = 0,
  MAT_FLAG_FLAMMABLE = 1 << 0,  // Может загореться при достижении температуры
  MAT_FLAG_EXTINGUISH = 1 << 1, // Тушит огонь и испаряется (вода)
  MAT_FLAG_INDESTRUCT = 1 << 2, // Не разрушается взрывами и кислотой
};

// ============================================================================
// 3. КОМНАТЫ И СИМУЛЯЦИЯ МИРА
// ============================================================================

// Режим активности комнаты (определяет частоту и глубину симуляции)
typedef enum {
  ROOM_STATUS_SLEEPING = 0, // Полностью спит (0% нагрузки на CPU)
  ROOM_STATUS_BACKGROUND,   // Фоновая (обновляется редко, упрощенная физика)
  ROOM_STATUS_SEMI_ACTIVE,  // Полуактивная (соседняя с игроком: догорает пожар,
                            // оседает песок)
  ROOM_STATUS_ACTIVE // Активная (внутри есть игрок: 60 Гц + Rollback + Rewind)
} RoomStatus;

typedef enum {
  LAYER_BG_0 = 0, // Дальний фон (параллакс / небо)
  LAYER_BG_1,     // Средний фон (стены, окружение)
  LAYER_BG_2,     // Ближний фон (пол, трава, тайлы)

  LYAER_WORLD,          // Клеточный мир
  LAYER_PROJECTILES,    // Снаряды / пули / заклинания
  LAYER_ENTITIES_BACK,  // Сущности позади игрока
  LAYER_PLAYER,         // Игрок
  LAYER_ENTITIES_FRONT, // Сущности перед игроком

  LAYER_FG_0, // Ближний передний план (частицы, эффекты)
  LAYER_FG_1, // Средний передний план (кроны деревьев, арки)
  LAYER_FG_2, // Самый верхний план (фейды экрана, логотип при запуске)

  LAYER_COUNT // Общее количество слоёв (10)
} RenderLayer;

// Идентификаторы независимых последовательностей (streams) для PCG32
typedef enum {
  RNG_STREAM_NONE = 0,

  RNG_STREAM_META_OVERWORLD = 1,
  RNG_STREAM_META_CAMP = 2,
  RNG_STREAM_DUNGEON_SEED = 3,

  RNG_STREAM_DNG_LAYOUT = 10,
  RNG_STREAM_DNG_MACRO = 11,

  RNG_STREAM_ROOM_GEN = 1000,
  RNG_STREAM_ROOM_LOOT = 2000,
  RNG_STREAM_ROOM_SIM = 3000,

  RNG_STREAM_COMBAT = 4000,
} RngStreamID;
