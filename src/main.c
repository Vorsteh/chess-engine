#include "assets.h"
#include "game.h"
#include "menu.h"
#include "raylib.h"
#include "renderer.h"

int main(void) {

  InitWindow(640, 700, "Chess Engine");

  load_pieces();

  Game game = {0};

  game.currentScreen = SCREEN_MENU;
  game.selectedSquare = -1;

  init_board(&game.board);

  while (!WindowShouldClose()) {

    update_game(&game);

    BeginDrawing();

    ClearBackground(BLACK);

    switch (game.currentScreen) {

    case SCREEN_MENU:
      draw_menu(640);
      break;

    case SCREEN_GAME:
      draw_board();
      draw_pieces(&game.board);
      draw_info(game.board.side_to_move);
      break;

    default:
      break;
    }

    EndDrawing();
  }

  CloseWindow();

  return 0;
}
