#pragma once
#include <vector>
#include "constants.h"
#include "position.h"

class Ship {
    ShipSize _size;
    Direction _dir;
    Position _start;
    int _hits;
public:
    Ship(ShipSize sz, Direction d, Position p) {
        _size = sz;
        _dir = d;
        _start = p;
        _hits = 0;
    }
    ShipSize getSize() const { return _size; }
    Direction getDir() const { return _dir; }
    Position getStart() const { return _start; }

    void setStart(Position p) { _start = p; }
    void changeDir() { _dir = (_dir == Horizontal) ? Vertical : Horizontal; }
    void hit() { _hits++; }
    bool isDestroyed() const { return _hits >= (int)_size; }

    std::vector<Position> getCells() const {
        std::vector<Position> cells;
        for (int i = 0; i < (int)_size; i++) {
            if (_dir == Horizontal) {
                cells.push_back(Position(_start.x + i, _start.y));
            }
            else {
                cells.push_back(Position(_start.x, _start.y + i));
            }
        }
        return cells;
    }
};