#include "game.h"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

Game::Game(GameConfig cfg)
    : cfg_(cfg), snake_(Point{cfg.width / 2, cfg.height / 2}, Direction::Right) {
    food_.respawn(cfg_.width, cfg_.height, snake_.body());
}

void Game::handleKey(int key) {
    switch (key) {
        case platform::Up: snake_.setDirection(Direction::Up); break;
        case platform::Down: snake_.setDirection(Direction::Down); break;
        case platform::Left: snake_.setDirection(Direction::Left); break;
        case platform::Right: snake_.setDirection(Direction::Right); break;
        default: break;
    }
}

void Game::update() {
    if (state_ == GameState::GameOver) return;

    bool ateFood = snake_.head() == food_.pos;
    // Se calcula la próxima cabeza antes de avanzar para poder chequear
    // colisiones con pared usando el estado actual de dirección pendiente.
    snake_.advance(ateFood);

    const Point& h = snake_.head();
    if (h.x < 0 || h.x >= cfg_.width || h.y < 0 || h.y >= cfg_.height ||
        snake_.collidesWithSelf()) {
        state_ = GameState::GameOver;
        return;
    }

    if (ateFood) {
        score_ += 10;
        food_.respawn(cfg_.width, cfg_.height, snake_.body());
    }
}

void Game::render() const {
    std::ostringstream out;
    out << "\x1b[H";

    std::vector<std::string> grid(cfg_.height, std::string(cfg_.width, '.'));

    const auto& body = snake_.body();
    for (size_t i = 0; i < body.size(); ++i) {
        const Point& p = body[i];
        if (p.y >= 0 && p.y < cfg_.height && p.x >= 0 && p.x < cfg_.width) {
            grid[p.y][p.x] = (i == 0) ? '@' : 'O';
        }
    }
    if (food_.pos.y >= 0 && food_.pos.y < cfg_.height &&
        food_.pos.x >= 0 && food_.pos.x < cfg_.width) {
        grid[food_.pos.y][food_.pos.x] = '*';
    }

    out << "Score: " << score_ << "   (WASD/flechas, q para salir)\n";
    out << '+' << std::string(cfg_.width, '-') << "+\n";
    for (const auto& row : grid) {
        out << '|' << row << "|\n";
    }
    out << '+' << std::string(cfg_.width, '-') << "+\n";

    std::cout << out.str() << std::flush;
}
