#include "menu.h"
#include "raylib.h"

void draw_menu(int screenWidth) {

  const char *start_text = "Press ENTER to Start";
  const char *quit_text = "Press ESC to Quit";

  int fontSize = 30;

  int startWidth = MeasureText(start_text, fontSize);
  int quitWidth = MeasureText(quit_text, fontSize);

  DrawText(start_text, screenWidth / 2 - startWidth / 2, 320, fontSize,
           LIGHTGRAY);

  DrawText(quit_text, screenWidth / 2 - quitWidth / 2, 380, fontSize, GRAY);
}
