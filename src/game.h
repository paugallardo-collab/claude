#pragma once

#include "food.h"
#include "platform.h"
#include "snake.h"
#include "types.h"

class Game {
public:
    explicit Game(GameConfig cfg);

    void handleKey(int key);
    void update();
    void render() const;

    bool isGameOver() const { return state_ == GameState::GameOver; }
    int score() const { return score_; }
    int tickMs() const { return cfg_.tickMs; }

private:
    GameConfig cfg_;
    Snake snake_;
    Food food_;
    GameState state_ = GameState::Running;
    int score_ = 0;
};
