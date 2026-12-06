#ifndef GAME_H
#define GAME_H

#include "base.h" // u8, u16, u32, i32, bool

typedef struct {
  // Кнопки действий
  bool move_left;
  bool move_right;
  bool move_up;
  bool move_down;
  bool jump;
  bool fire;
  bool dash;

  // Стики и триггеры геймпада (на будущее, пока будут 0)
  i16 stick_lx; // -1000 .. +1000
  i16 stick_ly; // -1000 .. +1000
  u8 trigger_r; // 0 .. 255

  // Координаты прицела (мышь или правый стик)
  i32 aim_x;
  i32 aim_y;
} PlayerInput;

typedef struct {
  u32 tick;
  i32 player_x;
  i32 player_y;
  PlayerInput prev_input; // сохраняем весь ввод прошлого тика для проверки
                          // "только что нажал"
} GameState;

#define HISTORY_SIZE 16
#define HISTORY_MASK (HISTORY_SIZE - 1)

typedef struct {
  GameState states[HISTORY_SIZE];
  PlayerInput inputs[HISTORY_SIZE];
} RollbackHistory;

void game_init(GameState *state);
void game_tick(GameState *state, PlayerInput input);
void rollback_save(RollbackHistory *hist, const GameState *state,
                   PlayerInput input);
void rollback_load(const RollbackHistory *hist, GameState *state,
                   u32 target_tick);

#endif // GAME_H