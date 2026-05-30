#pragma once
#include <vector>
#include <string>
#include "constants.h"
#include "ship.h"

class Board {
    CellState _grid[BOARD_H][BOARD_W];
    std::vector<Ship> _ships;
    int _cnt1;
    int _cnt2;
    int _cnt3;
public:
    Board();
    void reset();
    bool hasShipsLeft() const;
    void setCell(int x, int y, CellState state);
    CellState cellAt(int x, int y) const;
    int aliveCount() const;
    bool isInside(int x, int y) const;
    bool canPlace(const Ship& s) const;
    bool place(const Ship& s);
    void autoPlace(ShipSize sz);
    void autoFill();
    Ship* findShipAt(int x, int y);
    AttackResult attack(int x, int y);

    std::vector<std::string> getLines(int hx, int hy, bool hideShips, bool isPlacing = false, int shipSz = 0, int shipDir = 0) const;
    void draw(int hx, int hy, bool hideShips, bool isPlacing = false, int shipSz = 0, int shipDir = 0) const;

    int cnt1() const { return _cnt1; }
    int cnt2() const { return _cnt2; }
    int cnt3() const { return _cnt3; }
};