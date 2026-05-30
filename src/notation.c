#include "notation.h"
#include "board.h"

char piece_to_char(int piece) {

  switch (piece) {

  case WP:
    return 'P';
  case WN:
    return 'N';
  case WB:
    return 'B';
  case WR:
    return 'R';
  case WQ:
    return 'Q';
  case WK:
    return 'K';

  case BP:
    return 'p';
  case BN:
    return 'n';
  case BB:
    return 'b';
  case BR:
    return 'r';
  case BQ:
    return 'q';
  case BK:
    return 'k';

  default:
    return '.';
  }
}

int parse_square(const char *square) {

  int file = square[0] - 'a';
  int rank = square[1] - '0';

  return (8 - rank) * 8 + file;
}
