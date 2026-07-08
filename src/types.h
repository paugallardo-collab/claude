#pragma once

struct Point {
    int x = 0;
    int y = 0;
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

enum class Direction { Up, Down, Left, Right };

struct GameConfig {
    int width = 20;
    int height = 20;
    int tickMs = 150;
};

enum class GameState { Running, GameOver };
