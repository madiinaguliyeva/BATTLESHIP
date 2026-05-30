#pragma once

struct Position {
    int x;
    int y;
    Position() {
        x = 0;
        y = 0;
    }
    Position(int px, int py) {
        x = px;
        y = py;
    }
};