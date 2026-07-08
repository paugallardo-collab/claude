#pragma once

namespace platform {

enum Key : int { Up = 1000, Down, Left, Right, Quit = 'q', None = -1 };

// Pone la consola/terminal en el modo necesario para lectura no bloqueante.
void init();

// Restaura el estado original de la consola/terminal.
void shutdown();

// true si hay una tecla disponible para leer, sin bloquear ni consumirla.
bool kbhit();

// Lee y normaliza una tecla. Solo debe llamarse si kbhit() devolvio true.
int getch();

// Limpia toda la pantalla y mueve el cursor al origen.
void clearScreen();

// Mueve el cursor al origen sin limpiar (evita parpadeo al redibujar cada frame).
void moveCursorHome();

} // namespace platform

// RAII: garantiza que shutdown() se llame incluso ante return temprano.
struct TerminalGuard {
    TerminalGuard() { platform::init(); }
    ~TerminalGuard() { platform::shutdown(); }
};
