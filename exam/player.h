#pragma once
#include "constants.h"

class Player {
    PlayerMode _mode;
public:
    Player() { _mode = MODE_MANUAL; }
    PlayerMode getMode() const { return _mode; }
    void setMode(PlayerMode m) { _mode = m; }
};