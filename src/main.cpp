#include "colors.h"
#include "game.h"
#include <raylib.h>

double lastUpdateTime = 0;

bool EventTriggered(double interval) {
  double currentTime = GetTime();
  if (currentTime - lastUpdateTime >= interval) {
    lastUpdateTime = currentTime;
    return true;
  }
  return false;
}

int main() {
  InitWindow(500, 620, "raylib Tetris");
  SetTargetFPS(60);

  Font font = LoadFontEx("assets/fonts/font.ttf", 64, 0, 0);

  Game game = Game();

  while (WindowShouldClose() == false) {
    game.HandleInput();
    if (EventTriggered(0.02)) {
      game.MoveBlockDown();
    }
    BeginDrawing();
    ClearBackground(darkBlue);
    DrawTextEx(font, "Score", {350, 15}, 38, 2, WHITE);
    DrawTextEx(font, "Next", {360, 175}, 38, 2, WHITE);
    if (game.gameOver) {
      DrawTextEx(font, "GAME OVER", {320, 450}, 30, 2, WHITE);
    }
    DrawRectangleRounded({320, 55, 170, 60}, 0.3, 6, lightBlue);
    DrawRectangleRounded({320, 215, 170, 180}, 0.3, 6, lightBlue);
    game.Draw();
    EndDrawing();
  }

  CloseWindow();
}
