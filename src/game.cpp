#include "game.h"

Game::Game() : rng(std::random_device{}()) {
    grid = Grid();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
}

Block Game::GetRandomBlock() {
    if (blocks.empty()) {
        blocks = GetAllBlocks();
    }
    std::uniform_int_distribution<size_t> dist(0, blocks.size() - 1);
    size_t randomIndex = dist(rng);
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
}

std::vector<Block> Game::GetAllBlocks() {
    return {IBlock(), JBlock(), LBlock(), OBlock(), SBlock(), TBlock(), ZBlock()};
}

void Game::Draw() {
    grid.Draw();
    currentBlock.Draw();
}

void Game::HandleInput() {
    int keyPressed = GetKeyPressed();
    switch (keyPressed) {
        case KEY_LEFT:
            MoveBlockLeft();
            break;
        case KEY_RIGHT:
            MoveBlockRight();
            break;
        case KEY_DOWN:
            MoveBlockDown();
            break;
    }
}

void Game::MoveBlockLeft() {
    currentBlock.Move(0, -1);
}

void Game::MoveBlockRight() {
    currentBlock.Move(0, 1);
}

void Game::MoveBlockDown() {
    currentBlock.Move(1, 0);
}
