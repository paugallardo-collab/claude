#include <chrono>
#include <csignal>
#include <cstdlib>
#include <iostream>
#include <thread>

#include "game.h"
#include "platform.h"

namespace {

extern "C" void onSigint(int) {
    platform::shutdown();
    std::exit(0);
}

} // namespace

int main() {
    TerminalGuard guard;
    std::signal(SIGINT, onSigint);

    platform::clearScreen();

    Game game(GameConfig{});
    bool quit = false;

    auto lastTick = std::chrono::steady_clock::now();

    while (!game.isGameOver() && !quit) {
        while (platform::kbhit()) {
            int key = platform::getch();
            if (key == platform::Quit) {
                quit = true;
                break;
            }
            game.handleKey(key);
        }

        auto now = std::chrono::steady_clock::now();
        if (now - lastTick >= std::chrono::milliseconds(game.tickMs())) {
            game.update();
            game.render();
            lastTick = now;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    platform::clearScreen();
    std::cout << "Game Over. Puntaje final: " << game.score() << "\n";
    return 0;
}
