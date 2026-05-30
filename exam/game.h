#pragma once
#include <vector>
#include <string>
#include "constants.h"
#include "board.h"
#include "player.h"
#include "position.h"

class BotAI {
    std::vector<Position> _hedefler;
public:
    bool isValid(Board& b, int x, int y) const;
    Position makeMove(Board& enemy);
    void process(Board& b, Position pos, AttackResult res);
};

class Game {
    Board _b1;
    Board _b2;
    Player _p1;
    Player _p2;
    BotAI _bot1;
    BotAI _bot2;

    void selectPlayers();
    bool doPlacement(int num, Player& pl, Board& board);
    void placementPhase();

    void battlePhase(int startTurn = 1, int sx1 = 4, int sy1 = 4, int sx2 = 4, int sy2 = 4);

public:
    void run();

    void saveGameToJSON(int turn, int hx1, int hy1, int hx2, int hy2);
    void saveHistoryToJSON(std::string winner, std::string mode);
    bool loadGameFromJSON(int& turn, int& hx1, int& hy1, int& hx2, int& hy2);
};