#include "game.h"
#include "input_handler.h"
#include "raylib.h"

void update_game(Game *game) {

  switch (game->currentScreen) {

  case SCREEN_MENU:

    if (IsKeyPressed(KEY_ENTER))
      game->currentScreen = SCREEN_GAME;

    if (IsKeyPressed(KEY_ESCAPE))
      game->currentScreen = SCREEN_EXIT;

    break;

  case SCREEN_GAME:

    handle_board_input(game);

    if (IsKeyPressed(KEY_ESCAPE))
      game->currentScreen = SCREEN_MENU;

    break;

  default:
    break;
  }
}
