#include "renderer.h"
#include "assets.h"
#include "board.h"
#include "raylib.h"
#include <stdio.h>

void draw_board(void) {

  int tileSize = 80;

  for (int row = 0; row < 8; row++) {

    for (int col = 0; col < 8; col++) {

      Color color;

      color = ((row + col) % 2 == 0) ? CHESS_LIGHT : CHESS_DARK;

      DrawRectangle(col * tileSize, row * tileSize, tileSize, tileSize, color);
    }
  }
}

void draw_pieces(Board *board) {
  for (int sq = 0; sq < 64; sq++) {
    int piece = board->squares[sq];

    if (piece == EMPTY)
      continue;

    int file = sq % 8;
    int rank = sq / 8;

    int x = file * 80;
    int y = rank * 80;

    DrawTexturePro(pieceTextures[piece],
                   (Rectangle){0, 0, pieceTextures[piece].width,
                               pieceTextures[piece].height},
                   (Rectangle){x + 5, y + 5, 70, 70}, (Vector2){0, 0}, 0,
                   WHITE);
  }
}

void draw_info(int turn) {
  char buffer[32];

  sprintf(buffer, "Turn: %s", (turn == TURN_WHITE) ? "White" : "Black");

  DrawText(buffer, 10, 650, 20, WHITE);
}
