#include "board.h"
#include <raylib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>

const char *pieceNames[] = {"EMPTY", "WP", "WN", "WB", "WR", "WQ", "WK",
                            "BP",    "BN", "BB", "BR", "BQ", "BK"};

Texture2D pieceTextures[BK + 1];

int load_pieces() {
  for (int i = WP; i <= BK; i++) {
    char path[64];

    snprintf(path, sizeof(path), "assets/pieces/%s.png", pieceNames[i]);

    pieceTextures[i] = LoadTexture(path);
  }

  return 0;
}

void unload_pieces() {}
