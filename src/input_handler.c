
#include "input_handler.h"
#include "raylib.h"

void handle_board_input(Game *game) {

  if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    return;

  Vector2 mouse = GetMousePosition();

  int file = mouse.x / 80;
  int rank = mouse.y / 80;

  if (file < 0 || file > 7 || rank < 0 || rank > 7)
    return;

  int square = rank * 8 + file;
  if (game->selectedSquare == -1) {
    if (game->board.squares[square] != EMPTY)
      game->selectedSquare = square;
  } else {

    if (is_legal_move(&game->board, game->selectedSquare, square)) {
      move_piece(&game->board, game->selectedSquare, square);
    }

    game->selectedSquare = -1;
  }
}
