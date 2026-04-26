#pragma once
#include "blocks.cpp"
#include "grid.h"
#include <random>

class Game {
public:
  Game();
  Block GetRandomBlock();
  std::vector<Block> GetAllBlocks();
  void Draw();
  void HandleInput();
  void MoveBlockLeft();
  void MoveBlockRight();
  void MoveBlockDown();
  Grid grid;
  bool gameOver;

private:
  bool IsBlockOutside();
  void RotateBlock();
  void LockBlock();
  bool BlockFits();
  void Reset();
  std::vector<Block> blocks;
  Block currentBlock;
  Block nextBlock;
  std::mt19937 rng;
};
