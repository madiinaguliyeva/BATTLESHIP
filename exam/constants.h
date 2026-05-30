#pragma once
#include <string>

const int BOARD_W = 10;
const int BOARD_H = 10;

enum CellState { EMPTY, SHIP_CELL, CELL_HIT, CELL_MISS, CELL_DESTROYED };
enum ShipSize { one = 1, two = 2, three = 3 };
enum Direction { Horizontal, Vertical };
enum AttackResult { ATK_MISS, ATK_HIT, ATK_DESTROYED, ALREADY_ATK };
enum PlayerMode { MODE_MANUAL, MODE_BOT, MODE_AUTO };

const std::string RST = "\033[0m";
const std::string BOLD = "\033[1m";
const std::string FG_RED = "\033[31m";
const std::string FG_GRN = "\033[32m";
const std::string FG_YLW = "\033[33m";
const std::string FG_BLU = "\033[34m";
const std::string FG_MGT = "\033[35m";
const std::string FG_CYN = "\033[36m";
const std::string FG_WHT = "\033[37m";
const std::string FG_GRY = "\033[90m";
const std::string BG_RED = "\033[41m";
const std::string BG_MGT = "\033[45m";
const std::string BG_CYN = "\033[46m";