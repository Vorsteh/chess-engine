
#ifndef GAME_H
#define GAME_H

#include "board.h"

typedef enum { SCREEN_MENU, SCREEN_GAME, SCREEN_EXIT } GameScreen;

typedef struct {
  GameScreen currentScreen;

  Board board;

  int selectedSquare;
} Game;

void update_game(Game *game);

#endif
