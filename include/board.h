#ifndef BOARD_H
#define BOARD_H

typedef enum {
  EMPTY,

  WP,
  WN,
  WB,
  WR,
  WQ,
  WK,
  BP,
  BN,
  BB,
  BR,
  BQ,
  BK

} Piece;

typedef enum { TURN_WHITE, TURN_BLACK } Turn;

typedef struct {
  int squares[64];
  Turn side_to_move;

  int whiteKingMoved;
  int blackKingMoved;

  int whiteKingInCheck;
  int blackKingInCheck;

  int whiteKingsideRookMoved;
  int whiteQueensideRookMoved;

  int blackKingsideRookMoved;
  int blackQueensideRookMoved;
} Board;

void init_board(Board *board);

int is_white_piece(int piece);
int is_black_piece(int piece);

int is_legal_move(Board *board, int from, int to);

void move_piece(Board *board, int from, int to);

#endif
