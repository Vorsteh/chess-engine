#ifndef RENDERER_H
#define RENDERER_H
#include "board.h"

#define CHESS_DARK (Color){38, 41, 66, 255}
#define CHESS_LIGHT (Color){250, 245, 240, 255}

void draw_board(void);
void draw_pieces(Board *board);
void draw_info(int turn);

#endif
