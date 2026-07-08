#pragma once

#include <deque>

#include "types.h"

class Snake {
public:
    Snake(Point start, Direction dir);

    // Ignora el cambio si es exactamente la direccion opuesta a la actual
    // (evita que la serpiente gire 180 grados sobre si misma en un tick).
    void setDirection(Direction d);

    // Mueve la cabeza en la direccion pendiente. Si grow es true, no se
    // recorta la cola (la serpiente crece un segmento).
    void advance(bool grow);

    bool collidesWithSelf() const;

    const std::deque<Point>& body() const { return body_; }
    Point head() const { return body_.front(); }
    Direction direction() const { return dir_; }

private:
    std::deque<Point> body_;
    Direction dir_;
    Direction pendingDir_;
};
