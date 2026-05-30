#include "board.h"
#include <stdlib.h>

int get_file(int sq) { return sq % 8; }

int get_rank(int sq) { return sq / 8; }

int is_white_piece(int piece) { return piece >= WP && piece <= WK; }

int is_black_piece(int piece) { return piece >= BP && piece <= BK; }

void init_board(Board *board) {
  int start_position[64] = {

      BR,    BN,    BB,    BQ,    BK,    BB,    BN,    BR,
      BP,    BP,    BP,    BP,    BP,    BP,    BP,    BP,

      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,

      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,

      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,

      EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,

      WP,    WP,    WP,    WP,    WP,    WP,    WP,    WP,
      WR,    WN,    WB,    WQ,    WK,    WB,    WN,    WR};

  for (int i = 0; i < 64; i++) {
    board->squares[i] = start_position[i];
  }

  board->side_to_move = TURN_WHITE;

  board->whiteKingMoved = 0;
  board->blackKingMoved = 0;

  board->whiteKingsideRookMoved = 0;
  board->whiteQueensideRookMoved = 0;

  board->blackKingsideRookMoved = 0;
  board->blackQueensideRookMoved = 0;
}

int same_color(int p1, int p2) {
  if (p1 == EMPTY || p2 == EMPTY)
    return 0;

  return (is_white_piece(p1) && is_white_piece(p2)) ||
         (is_black_piece(p1) && is_black_piece(p2));
}

int is_clear_path(Board *board, int from, int to, int step) {

  for (int sq = from + step; sq != to; sq += step) {

    if (board->squares[sq] != EMPTY)
      return 0;
  }

  return 1;
}

int is_legal_move(Board *board, int from, int to) {

  if (from < 0 || from >= 64 || to < 0 || to >= 64)
    return 0;

  if (from == to)
    return 0;

  int piece = board->squares[from];
  int target = board->squares[to];

  if (piece == EMPTY)
    return 0;

  if (board->side_to_move == TURN_WHITE && is_black_piece(piece))
    return 0;

  if (board->side_to_move == TURN_BLACK && is_white_piece(piece))
    return 0;

  if (same_color(piece, target))
    return 0;

  int from_file = get_file(from);
  int to_file = get_file(to);

  int from_rank = get_rank(from);
  int to_rank = get_rank(to);

  int df = to_file - from_file;
  int dr = to_rank - from_rank;

  switch (piece) {

  case WP:

    if (df == 0 && dr == -1 && target == EMPTY)
      return 1;

    if (from_rank == 6 && df == 0 && dr == -2 && target == EMPTY &&
        board->squares[from - 8] == EMPTY)
      return 1;

    if (abs(df) == 1 && dr == -1 && target != EMPTY && is_black_piece(target))
      return 1;

    break;

  case BP:

    if (df == 0 && dr == 1 && target == EMPTY)
      return 1;

    if (from_rank == 1 && df == 0 && dr == 2 && target == EMPTY &&
        board->squares[from + 8] == EMPTY)
      return 1;

    if (abs(df) == 1 && dr == 1 && target != EMPTY && is_white_piece(target))
      return 1;

    break;

  case WN:
  case BN:

    if ((abs(df) == 2 && abs(dr) == 1) || (abs(df) == 1 && abs(dr) == 2))
      return 1;

    break;

  case WB:
  case BB:

    if (abs(df) == abs(dr)) {

      int step;

      if (df > 0 && dr > 0)
        step = 9;
      else if (df < 0 && dr > 0)
        step = 7;
      else if (df > 0 && dr < 0)
        step = -7;
      else
        step = -9;

      if (is_clear_path(board, from, to, step))
        return 1;
    }

    break;

  case WR:
  case BR:

    if (df == 0 || dr == 0) {

      int step;

      if (df > 0)
        step = 1;
      else if (df < 0)
        step = -1;
      else if (dr > 0)
        step = 8;
      else
        step = -8;

      if (is_clear_path(board, from, to, step))
        return 1;
    }

    break;

  case WQ:
  case BQ:

    if (abs(df) == abs(dr)) {

      int step;

      if (df > 0 && dr > 0)
        step = 9;
      else if (df < 0 && dr > 0)
        step = 7;
      else if (df > 0 && dr < 0)
        step = -7;
      else
        step = -9;

      if (is_clear_path(board, from, to, step))
        return 1;
    }

    if (df == 0 || dr == 0) {

      int step;

      if (df > 0)
        step = 1;
      else if (df < 0)
        step = -1;
      else if (dr > 0)
        step = 8;
      else
        step = -8;

      if (is_clear_path(board, from, to, step))
        return 1;
    }

    break;

  case WK:

    if (abs(df) <= 1 && abs(dr) <= 1)
      return 1;

    if (from == 60 && to == 62 && !board->whiteKingMoved &&
        !board->whiteKingsideRookMoved && board->squares[61] == EMPTY &&
        board->squares[62] == EMPTY)
      return 1;

    if (from == 60 && to == 58 && !board->whiteKingMoved &&
        !board->whiteQueensideRookMoved && board->squares[59] == EMPTY &&
        board->squares[58] == EMPTY && board->squares[57] == EMPTY)
      return 1;

    break;

  case BK:

    if (abs(df) <= 1 && abs(dr) <= 1)
      return 1;

    if (from == 4 && to == 6 && !board->blackKingMoved &&
        !board->blackKingsideRookMoved && board->squares[5] == EMPTY &&
        board->squares[6] == EMPTY)
      return 1;

    if (from == 4 && to == 2 && !board->blackKingMoved &&
        !board->blackQueensideRookMoved && board->squares[3] == EMPTY &&
        board->squares[2] == EMPTY && board->squares[1] == EMPTY)
      return 1;

    break;
  }

  return 0;
}

void move_piece(Board *board, int from, int to) {
  int piece = board->squares[from];

  if (piece == WK && from == 60 && to == 62) {
    board->squares[61] = WR;
    board->squares[63] = EMPTY;
  }

  else if (piece == WK && from == 60 && to == 58) {
    board->squares[59] = WR;
    board->squares[56] = EMPTY;
  }

  else if (piece == BK && from == 4 && to == 6) {
    board->squares[5] = BR;
    board->squares[7] = EMPTY;
  }

  else if (piece == BK && from == 4 && to == 2) {
    board->squares[3] = BR;
    board->squares[0] = EMPTY;
  }

  board->squares[to] = piece;
  board->squares[from] = EMPTY;

  if (piece == WK)
    board->whiteKingMoved = 1;

  if (piece == BK)
    board->blackKingMoved = 1;

  if (piece == WR) {
    if (from == 56)
      board->whiteQueensideRookMoved = 1;

    if (from == 63)
      board->whiteKingsideRookMoved = 1;
  }

  if (piece == BR) {
    if (from == 0)
      board->blackQueensideRookMoved = 1;

    if (from == 7)
      board->blackKingsideRookMoved = 1;
  }

  board->squares[to] = piece;
  board->squares[from] = EMPTY;

  board->side_to_move =
      (board->side_to_move == TURN_WHITE) ? TURN_BLACK : TURN_WHITE;
}
