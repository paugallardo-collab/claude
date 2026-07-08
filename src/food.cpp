#include "food.h"

#include <algorithm>
#include <random>

void Food::respawn(int width, int height, const std::deque<Point>& occupied) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> distX(0, width - 1);
    std::uniform_int_distribution<int> distY(0, height - 1);

    Point candidate;
    do {
        candidate = {distX(rng), distY(rng)};
    } while (std::find(occupied.begin(), occupied.end(), candidate) != occupied.end());

    pos = candidate;
}
