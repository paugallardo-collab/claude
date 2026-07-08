#include "platform.h"

#include <cstdio>

#ifdef _WIN32

#include <conio.h>
#include <windows.h>

namespace platform {

static DWORD g_originalMode = 0;
static HANDLE g_hOut = nullptr;

void init() {
    g_hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleMode(g_hOut, &g_originalMode);
    SetConsoleMode(g_hOut, g_originalMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

void shutdown() {
    SetConsoleMode(g_hOut, g_originalMode);
}

bool kbhit() {
    return _kbhit() != 0;
}

int getch() {
    int c = _getch();
    if (c == 0 || c == 224) {
        int c2 = _getch();
        switch (c2) {
            case 72: return Up;
            case 80: return Down;
            case 75: return Left;
            case 77: return Right;
        }
        return None;
    }
    if (c == 'w' || c == 'W') return Up;
    if (c == 's' || c == 'S') return Down;
    if (c == 'a' || c == 'A') return Left;
    if (c == 'd' || c == 'D') return Right;
    if (c == 'q' || c == 'Q') return Quit;
    return None;
}

void moveCursorHome() { std::fwrite("\x1b[H", 1, 3, stdout); std::fflush(stdout); }
void clearScreen()    { std::fwrite("\x1b[2J\x1b[H", 1, 7, stdout); std::fflush(stdout); }

} // namespace platform

#else

#include <termios.h>
#include <unistd.h>
#include <sys/select.h>

namespace platform {

static termios g_origTermios;

void init() {
    tcgetattr(STDIN_FILENO, &g_origTermios);
    termios raw = g_origTermios;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

void shutdown() {
    tcsetattr(STDIN_FILENO, TCSANOW, &g_origTermios);
}

bool kbhit() {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    timeval tv{0, 0};
    return select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv) > 0;
}

int getch() {
    char c;
    if (read(STDIN_FILENO, &c, 1) != 1) return None;

    if (c == 27) {
        char seq[2];
        if (read(STDIN_FILENO, &seq[0], 1) != 1) return None;
        if (read(STDIN_FILENO, &seq[1], 1) != 1) return None;
        if (seq[0] == '[') {
            switch (seq[1]) {
                case 'A': return Up;
                case 'B': return Down;
                case 'C': return Right;
                case 'D': return Left;
            }
        }
        return None;
    }
    if (c == 'w' || c == 'W') return Up;
    if (c == 's' || c == 'S') return Down;
    if (c == 'a' || c == 'A') return Left;
    if (c == 'd' || c == 'D') return Right;
    if (c == 'q' || c == 'Q') return Quit;
    return None;
}

void moveCursorHome() { write(STDOUT_FILENO, "\x1b[H", 3); }
void clearScreen()    { write(STDOUT_FILENO, "\x1b[2J\x1b[H", 7); }

} // namespace platform

#endif
