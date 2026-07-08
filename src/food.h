#pragma once

#include <deque>

#include "types.h"

struct Food {
    Point pos;

    void respawn(int width, int height, const std::deque<Point>& occupied);
};
