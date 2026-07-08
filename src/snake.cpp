#include "snake.h"

namespace {

Direction opposite(Direction d) {
    switch (d) {
        case Direction::Up: return Direction::Down;
        case Direction::Down: return Direction::Up;
        case Direction::Left: return Direction::Right;
        case Direction::Right: return Direction::Left;
    }
    return d;
}

} // namespace

Snake::Snake(Point start, Direction dir) : dir_(dir), pendingDir_(dir) {
    body_.push_front(start);
}

void Snake::setDirection(Direction d) {
    if (d == opposite(dir_)) return;
    pendingDir_ = d;
}

void Snake::advance(bool grow) {
    dir_ = pendingDir_;

    Point next = head();
    switch (dir_) {
        case Direction::Up: next.y -= 1; break;
        case Direction::Down: next.y += 1; break;
        case Direction::Left: next.x -= 1; break;
        case Direction::Right: next.x += 1; break;
    }

    body_.push_front(next);
    if (!grow) {
        body_.pop_back();
    }
}

bool Snake::collidesWithSelf() const {
    const Point& h = head();
    for (size_t i = 1; i < body_.size(); ++i) {
        if (body_[i] == h) return true;
    }
    return false;
}
