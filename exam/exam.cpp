#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <conio.h>    
#include <fstream>

using namespace std;

#include "constants.h"
#include "position.h"
#include "ship.h"
#include "board.h"
#include "player.h"
#include "game.h"

const char KEY_ESC = 27;

Board::Board() { reset(); }

void Board::reset() {
    _cnt1 = 4; _cnt2 = 3; _cnt3 = 2;
    _ships.clear();
    for (int y = 0; y < BOARD_H; y++) {
        for (int x = 0; x < BOARD_W; x++) {
            _grid[y][x] = EMPTY;
        }
    }
}

bool Board::hasShipsLeft() const {
    return _cnt1 > 0 || _cnt2 > 0 || _cnt3 > 0;
}

CellState Board::cellAt(int x, int y) const { return _grid[y][x]; }

int Board::aliveCount() const {
    int say = 0;
    for (int i = 0; i < (int)_ships.size(); i++) {
        if (!_ships[i].isDestroyed()) {
            say++;
        }
    }
    return say;
}

bool Board::isInside(int x, int y) const {
    return x >= 0 && x < BOARD_W && y >= 0 && y < BOARD_H;
}

bool Board::canPlace(const Ship& s) const {
    vector<Position> cells = s.getCells();
    for (int i = 0; i < (int)cells.size(); i++) {
        Position c = cells[i];
        if (!isInside(c.x, c.y)) return false;

        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                int nx = c.x + dx;
                int ny = c.y + dy;
                if (isInside(nx, ny) && _grid[ny][nx] == SHIP_CELL) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool Board::place(const Ship& s) {
    if (!canPlace(s)) return false;

    if (s.getSize() == one && _cnt1 == 0) return false;
    else if (s.getSize() == two && _cnt2 == 0) return false;
    else if (s.getSize() == three && _cnt3 == 0) return false;

    vector<Position> cells = s.getCells();
    for (int i = 0; i < (int)cells.size(); i++) {
        _grid[cells[i].y][cells[i].x] = SHIP_CELL;
    }

    if (s.getSize() == one)       _cnt1--;
    else if (s.getSize() == two)  _cnt2--;
    else if (s.getSize() == three)_cnt3--;

    _ships.push_back(s);
    return true;
}

void Board::autoPlace(ShipSize sz) {
    while (true) {
        Direction dir = Horizontal;
        if (rand() % 2 == 0) dir = Vertical;

        Position pos(rand() % BOARD_W, rand() % BOARD_H);
        Ship ship(sz, dir, pos);
        if (place(ship)) return;
    }
}

void Board::autoFill() {
    while (_cnt3 > 0) autoPlace(three);
    while (_cnt2 > 0) autoPlace(two);
    while (_cnt1 > 0) autoPlace(one);
}

Ship* Board::findShipAt(int x, int y) {
    for (int i = 0; i < (int)_ships.size(); i++) {
        vector<Position> cells = _ships[i].getCells();
        for (int j = 0; j < (int)cells.size(); j++) {
            if (cells[j].x == x && cells[j].y == y) return &_ships[i];
        }
    }
    return nullptr;
}

AttackResult Board::attack(int x, int y) {
    if (!isInside(x, y)) return ALREADY_ATK;

    if (_grid[y][x] == CELL_HIT || _grid[y][x] == CELL_MISS || _grid[y][x] == CELL_DESTROYED) {
        return ALREADY_ATK;
    }

    if (_grid[y][x] == SHIP_CELL) {
        Ship* s = findShipAt(x, y);
        if (s != nullptr) {
            s->hit();
            if (s->isDestroyed()) {
                vector<Position> cells = s->getCells();
                for (int i = 0; i < (int)cells.size(); i++) {
                    _grid[cells[i].y][cells[i].x] = CELL_DESTROYED;
                }
                return ATK_DESTROYED;
            }
            _grid[y][x] = CELL_HIT;
            return ATK_HIT;
        }
    }
    _grid[y][x] = CELL_MISS;
    return ATK_MISS;
}

vector<string> Board::getLines(int hx, int hy, bool hideShips, bool isPlacing, int shipSz, int shipDir) const {
    vector<string> xetler;
    vector<Position> buildCells;
    bool buildValid = false;
    if (isPlacing) {
        Ship tempShip((ShipSize)shipSz, (Direction)shipDir, Position(hx, hy));
        buildCells = tempShip.getCells();
        buildValid = canPlace(tempShip);
    }

    for (int y = 0; y < BOARD_H; y++) {
        string setir_metni = "";
        for (int x = 0; x < BOARD_W; x++) {
            bool isShipPart = false;
            if (isPlacing) {
                for (int i = 0; i < (int)buildCells.size(); i++) {
                    if (buildCells[i].x == x && buildCells[i].y == y) {
                        isShipPart = true;
                        break;
                    }
                }
            }

            if (isPlacing && isShipPart) {
                if (buildValid) setir_metni = setir_metni + BG_CYN + FG_WHT + BOLD + "#" + RST + "  ";
                else            setir_metni = setir_metni + BG_RED + FG_WHT + BOLD + "#" + RST + "  ";
            }
            else if (!isPlacing && x == hx && y == hy) {
                setir_metni = setir_metni + FG_MGT + BOLD + "+" + RST + "  ";
            }
            else {
                if (_grid[y][x] == EMPTY) {
                    setir_metni = setir_metni + FG_GRY + "-" + RST + "  ";
                }
                else if (_grid[y][x] == SHIP_CELL) {
                    if (hideShips) setir_metni = setir_metni + FG_GRY + "-" + RST + "  ";
                    else           setir_metni = setir_metni + FG_GRN + BOLD + "#" + RST + "  ";
                }
                else if (_grid[y][x] == CELL_HIT) {
                    setir_metni = setir_metni + FG_RED + BOLD + "X" + RST + "  ";
                }
                else if (_grid[y][x] == CELL_MISS) {
                    setir_metni = setir_metni + FG_BLU + "O" + RST + "  ";
                }
                else if (_grid[y][x] == CELL_DESTROYED) {
                    setir_metni = setir_metni + BG_RED + FG_WHT + BOLD + "*" + RST + "  ";
                }
            }
        }
        xetler.push_back(setir_metni);
    }
    return xetler;
}

void Board::draw(int hx, int hy, bool hideShips, bool isPlacing, int shipSz, int shipDir) const {
    cout << "    ";
    for (int x = 0; x < BOARD_W; x++) cout << FG_CYN << BOLD << (char)('A' + x) << RST << "  ";
    cout << "\n";
    vector<string> lines = getLines(hx, hy, hideShips, isPlacing, shipSz, shipDir);
    for (int y = 0; y < BOARD_H; y++) {
        cout << FG_CYN;
        if (y + 1 < 10) cout << " ";
        cout << (y + 1) << RST << "  " << lines[y] << "\n";
    }
}

char getKey() {
    int c = _getch();
    if (c == 0 || c == 224) {
        c = _getch();
        if (c == 72) return 'U';
        if (c == 80) return 'D';
        if (c == 77) return 'R';
        if (c == 75) return 'L';
    }
    return (char)c;
}

void ekrani_temizle() {
    system("cls");
}

void uiLine(int w, char c) {
    cout << FG_CYN;
    for (int i = 0; i < w; i++) cout << c;
    cout << RST << "\n";
}

void gosterMenuSetir(int indeks, int secim, string metn, string reng) {
    if (indeks == secim) cout << reng << BOLD << "   -> [ " << metn << " ]\n" << RST;
    else                 cout << FG_WHT << "      [ " << metn << " ]\n" << RST;
}

void ana_menyu(int secim) {
    ekrani_temizle();
    uiLine(54, '=');
    cout << FG_MGT << BOLD << "   BATTLESHIP\n" << RST;
    uiLine(54, '=');
    cout << "\n";
    gosterMenuSetir(0, secim, "Yeni Oyun", FG_GRN);
    gosterMenuSetir(1, secim, "Kohne Oyunu Ac", FG_YLW);
    gosterMenuSetir(2, secim, "Oyun Qaydalari", FG_CYN);
    gosterMenuSetir(3, secim, "Cixis", FG_RED);
}

void Game::saveGameToJSON(int turn, int hx1, int hy1, int hx2, int hy2) {
    ofstream file("gamesave.json");
    if (!file.is_open()) return;

    file << "{\n";
    file << "  \"turn\": " << turn << ",\n";
    file << "  \"hx1\": " << hx1 << ", \"hy1\": " << hy1 << ",\n";
    file << "  \"hx2\": " << hx2 << ", \"hy2\": " << hy2 << ",\n";
    file << "  \"p1_mode\": " << (int)_p1.getMode() << ",\n";
    file << "  \"p2_mode\": " << (int)_p2.getMode() << ",\n";

    file << "  \"board1\": [\n";
    for (int y = 0; y < BOARD_H; y++) {
        file << "    [";
        for (int x = 0; x < BOARD_W; x++) {
            file << (int)_b1.cellAt(x, y);
            if (x < BOARD_W - 1) file << ",";
        }
        file << "]" << (y < BOARD_H - 1 ? ",\n" : "\n");
    }
    file << "  ],\n";

    file << "  \"board2\": [\n";
    for (int y = 0; y < BOARD_H; y++) {
        file << "    [";
        for (int x = 0; x < BOARD_W; x++) {
            file << (int)_b2.cellAt(x, y);
            if (x < BOARD_W - 1) file << ",";
        }
        file << "]" << (y < BOARD_H - 1 ? ",\n" : "\n");
    }
    file << "  ]\n";
    file << "}";

    file.close();
    cout << FG_GRN << "\n   Oyun veziyyeti gamesave.json faylina yadda saxlanildi!\n" << RST;
    getKey();
}

void Game::saveHistoryToJSON(string winner, string mode) {
    ofstream file("game_history.json", ios::app); 
    if (!file.is_open()) return;

    file << "{\n";
    file << "  \"game_mode\": \"" << mode << "\",\n";
    file << "  \"winner\": \"" << winner << "\",\n";
    file << "  \"status\": \"Finished\"\n";
    file << "}\n";
    file.close();
}

bool Game::loadGameFromJSON(int& turn, int& hx1, int& hy1, int& hx2, int& hy2) {
    ifstream file("gamesave.json");
    if (!file.is_open()) return false;

    string jsonStr((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

    auto parseValue = [&](string key) {
        size_t pos = jsonStr.find("\"" + key + "\"");
        if (pos == string::npos) return 0;
        size_t colon = jsonStr.find(":", pos);
        return stoi(jsonStr.substr(colon + 1));
        };

    turn = parseValue("turn");
    hx1 = parseValue("hx1"); hy1 = parseValue("hy1");
    hx2 = parseValue("hx2"); hy2 = parseValue("hy2");
    _p1.setMode((PlayerMode)parseValue("p1_mode"));
    _p2.setMode((PlayerMode)parseValue("p2_mode"));

    _b1.reset();
    size_t b1Pos = jsonStr.find("\"board1\"");
    size_t start1 = jsonStr.find("[", b1Pos + 8);
    int x = 0, y = 0;
    for (size_t i = start1 + 1; i < jsonStr.size(); i++) {
        if (jsonStr[i] == ']') {
            if (jsonStr[i + 1] == ']') break;
            continue;
        }
        if (isdigit(jsonStr[i])) {
            _b1.setCell(x, y, (CellState)(jsonStr[i] - '0'));
            x++;
            if (x >= BOARD_W) { x = 0; y++; }
            if (y >= BOARD_H) break;
        }
    }

    _b2.reset();
    size_t b2Pos = jsonStr.find("\"board2\"");
    size_t start2 = jsonStr.find("[", b2Pos + 8);
    x = 0; y = 0;
    for (size_t i = start2 + 1; i < jsonStr.size(); i++) {
        if (jsonStr[i] == ']') {
            if (jsonStr[i + 1] == ']') break;
            continue;
        }
        if (isdigit(jsonStr[i])) {
            _b2.setCell(x, y, (CellState)(jsonStr[i] - '0'));
            x++;
            if (x >= BOARD_W) { x = 0; y++; }
            if (y >= BOARD_H) break;
        }
    }
    return true;
}

bool showExitSubMenu(Game* g, int turn, int hx1, int hy1, int hx2, int hy2) {
    int subSelection = 0;
    while (true) {
        ekrani_temizle();
        uiLine(54, '=');
        cout << FG_RED << BOLD << "              OYUNU DAYANDIRMAQ\n" << RST;
        uiLine(54, '=');
        cout << "\n   Oyunu yarida buraxmaq isteyirsiniz?\n\n";
        gosterMenuSetir(0, subSelection, "Oyunu Save et və Çıx (JSON)", FG_YLW);
        gosterMenuSetir(1, subSelection, "Oyundan Tam Cix (Yadda saxlamadan)", FG_RED);
        gosterMenuSetir(2, subSelection, "Oyuna Davam Et", FG_GRN);

        char k = getKey();
        if (k == 'U' && subSelection > 0) subSelection--;
        else if (k == 'D' && subSelection < 2) subSelection++;
        else if (k == '\n' || k == '\r') {
            if (subSelection == 0) {
                g->saveGameToJSON(turn, hx1, hy1, hx2, hy2);
                exit(0);
            }
            else if (subSelection == 1) exit(0);
            else if (subSelection == 2) return false;
        }
    }
}

void uiAbout() {
    ekrani_temizle();
    uiLine(60, '=');
    cout << FG_CYN << BOLD << "                 OYUN QAYDALARI\n" << RST;
    uiLine(60, '=');
    cout << "\n   XERITE SIMVOLLARI:\n"
        << "   - [ " << FG_GRY << "-" << RST << " ] : Ates olunmamis namelum, bos su sahesi.\n"
        << "   - [ " << FG_BLU << "O" << RST << " ] : Bosa getmis ates (Hedef yayinib).\n"
        << "   - [ " << FG_RED << "X" << RST << " ] : Yaralanmis gemi (Geminin bir hissesi vurulub).\n"
        << "   - [ " << BG_RED << FG_WHT << BOLD << "*" << RST << " ] : Tamamile mehv edilmis ve batirilmis gemi.\n"
        << "   - [ " << FG_GRN << "#" << RST << " ] : Sizin oz sag gemileriniz (Reqibden gizledilir).\n\n"
        << "   IDAREETME:\n"
        << "   - Ox isareleri: Kursorun hereketi\n"
        << "   - [ r ] duymesi: Gemini yerlesdirerken firlatma\n"
        << "   - [ ENTER ]    : Secim tesdiqi / Ates acmaq\n"
        << "   - [ ESC ]      : Oyunu dayandirmaq və Save menyusu\n";
    uiLine(60, '-');
    cout << "   Geri qayitmaq ucun her hansi bir duymeye basin...";
    getKey();
}

void drawBattleState(Board& b1, Board& b2, const string& p1Label, const string& p2Label, int turn, int hx, int hy) {
    cout << "   " << FG_GRN << "Oyuncu 1 (" << p1Label << ")" << "         " << FG_RED << "Oyuncu 2 (" << p2Label << ")" << "\n";
    cout << "    A  B  C  D  E  F  G  H  I  J       A  B  C  D  E  F  G  H  I  J\n";

    vector<string> l1 = b1.getLines((turn == 2 ? hx : -1), (turn == 2 ? hy : -1), (turn == 2));
    vector<string> l2 = b2.getLines((turn == 1 ? hx : -1), (turn == 1 ? hy : -1), (turn == 1));

    for (int y = 0; y < BOARD_H; y++) {
        cout << FG_CYN << (y + 1 < 10 ? " " : "") << (y + 1) << RST << "  " << l1[y] << "     ";
        cout << FG_CYN << (y + 1 < 10 ? " " : "") << (y + 1) << RST << "  " << l2[y] << "\n";
    }
}

bool BotAI::isValid(Board& b, int x, int y) const {
    if (!b.isInside(x, y)) return false;
    CellState s = b.cellAt(x, y);
    return !(s == CELL_HIT || s == CELL_MISS || s == CELL_DESTROYED);
}

Position BotAI::makeMove(Board& enemy) {
    if (!_hedefler.empty()) {
        Position p = _hedefler.back();
        _hedefler.pop_back();
        if (isValid(enemy, p.x, p.y)) return p;
    }
    while (true) {
        int x = rand() % BOARD_W;
        int y = rand() % BOARD_H;
        if (isValid(enemy, x, y)) return Position(x, y);
    }
}

void BotAI::process(Board& b, Position pos, AttackResult res) {
    if (res == ATK_HIT) {
        if (isValid(b, pos.x + 1, pos.y)) _hedefler.push_back(Position(pos.x + 1, pos.y));
        if (isValid(b, pos.x - 1, pos.y)) _hedefler.push_back(Position(pos.x - 1, pos.y));
        if (isValid(b, pos.x, pos.y + 1)) _hedefler.push_back(Position(pos.x, pos.y + 1));
        if (isValid(b, pos.x, pos.y - 1)) _hedefler.push_back(Position(pos.x, pos.y - 1));
    }
    else if (res == ATK_DESTROYED) {
        _hedefler.clear();
    }
}

void Game::selectPlayers() {
    int cursor = 0;
    while (true) {
        ekrani_temizle();
        uiLine(54, '=');
        cout << FG_MGT << BOLD << "              OYUNCU REJIMLERINI SECIN\n" << RST;
        uiLine(54, '=');
        cout << "\n";

        string mode1 = (_p1.getMode() == MODE_MANUAL) ? "Manual" : ((_p1.getMode() == MODE_BOT) ? "Bot" : "Auto");
        string mode2 = (_p2.getMode() == MODE_MANUAL) ? "Manual" : ((_p2.getMode() == MODE_BOT) ? "Bot" : "Auto");

        if (cursor == 0) cout << "   -> " << BOLD << "Oyuncu 1 Modu: [ " << FG_GRN << mode1 << RST << BOLD << " ]\n";
        else             cout << "      Oyuncu 1 Modu: [ " << mode1 << " ]\n";

        if (cursor == 1) cout << "   -> " << BOLD << "Oyuncu 2 Modu: [ " << FG_RED << mode2 << RST << BOLD << " ]\n";
        else             cout << "      Oyuncu 2 Modu: [ " << mode2 << " ]\n";

        cout << "\n";
        uiLine(54, '-');
        cout << "   [Sol/Sag ox]: Modu deyis | [Yuxari/Asagi]: Secimi deyis\n" << "   Davam etmek ucun ENTER duymesine basin...\n";

        char k = getKey();
        if (k == 'U' && cursor > 0) cursor--;
        else if (k == 'D' && cursor < 1) cursor++;
        else if (k == 'R' || k == 'L') {
            Player& activePlayer = (cursor == 0) ? _p1 : _p2;
            if (activePlayer.getMode() == MODE_MANUAL) activePlayer.setMode(MODE_AUTO);
            else if (activePlayer.getMode() == MODE_AUTO) activePlayer.setMode(MODE_BOT);
            else activePlayer.setMode(MODE_MANUAL);
        }
        else if (k == '\n' || k == '\r') break;
    }
}

void gosterGemiSetir(int indeks, int olcu, int say, int hansi_indeks) {
    string ulduzlar = "";
    for (int i = 0; i < olcu; i++) ulduzlar += "#";
    if (indeks == hansi_indeks) cout << FG_YLW << "  -> [" << ulduzlar << "] qaldi: " << say << RST << "\n";
    else                        cout << FG_WHT << "     [" << ulduzlar << "] qaldi: " << say << RST << "\n";
}

bool Game::doPlacement(int num, Player& pl, Board& board) {
    if (pl.getMode() == MODE_BOT || pl.getMode() == MODE_AUTO) {
        board.autoFill();
        return true;
    }
    int currentSizeIdx = 2;
    while (board.hasShipsLeft()) {
        int currentCount = 0;
        if (currentSizeIdx == 0) currentCount = board.cnt1();
        else if (currentSizeIdx == 1) currentCount = board.cnt2();
        else if (currentSizeIdx == 2) currentCount = board.cnt3();

        if (currentCount == 0 && board.hasShipsLeft()) {
            if (board.cnt3() > 0)      currentSizeIdx = 2;
            else if (board.cnt2() > 0) currentSizeIdx = 1;
            else if (board.cnt1() > 0) currentSizeIdx = 0;
        }

        bool choosingShipType = true; int ix = 4, iy = 4;
        while (choosingShipType) {
            ekrani_temizle();
            uiLine(54, '=');
            cout << FG_GRN << BOLD << "   Oyuncu " << num << " - Gemi Novunu Secin\n" << RST;
            uiLine(54, '='); cout << "\n";
            board.draw(-1, -1, false); cout << "\n";
            gosterGemiSetir(0, 1, board.cnt1(), currentSizeIdx);
            gosterGemiSetir(1, 2, board.cnt2(), currentSizeIdx);
            gosterGemiSetir(2, 3, board.cnt3(), currentSizeIdx);
            cout << "\n   [Yuxari/Asagi Ox]: Siyahi | [ENTER]: Sec | [ESC]: Cixis\n";

            char k = getKey();
            if (k == 'U' && currentSizeIdx > 0) currentSizeIdx--;
            else if (k == 'D' && currentSizeIdx < 2) currentSizeIdx++;
            else if (k == KEY_ESC) { if (showExitSubMenu(this, 1, 4, 4, 4, 4)) return false; }
            else if (k == '\n' || k == '\r') {
                int checkCount = 0;
                if (currentSizeIdx == 0) checkCount = board.cnt1();
                else if (currentSizeIdx == 1) checkCount = board.cnt2();
                else if (currentSizeIdx == 2) checkCount = board.cnt3();
                if (checkCount > 0) choosingShipType = false;
            }
        }

        bool placingOnBoard = true;
        int currentSize = 1;
        if (currentSizeIdx == 1) currentSize = 2;
        else if (currentSizeIdx == 2) currentSize = 3;

        int currentDir = 0;

        while (placingOnBoard) {
            ekrani_temizle();
            uiLine(54, '=');
            cout << FG_GRN << BOLD << "   Oyuncu " << num << " - Gemini Xeritede Qur\n" << RST;
            uiLine(54, '='); cout << "\n";

            board.draw(ix, iy, false, true, currentSize, currentDir); cout << "\n";
            gosterGemiSetir(0, 1, board.cnt1(), currentSizeIdx);
            gosterGemiSetir(1, 2, board.cnt2(), currentSizeIdx);
            gosterGemiSetir(2, 3, board.cnt3(), currentSizeIdx);

            cout << "\n";

            Ship tempShip((ShipSize)currentSize, (Direction)currentDir, Position(ix, iy));
            bool spaceCheck = true;
            vector<Position> cells = tempShip.getCells();
            for (int i = 0; i < (int)cells.size(); i++) {
                if (!board.isInside(cells[i].x, cells[i].y)) { spaceCheck = false; break; }
            }

            if (!spaceCheck) cout << FG_RED << BOLD << "   [Xeta: Gemi xeriteden kenara cixir!]" << RST << "\n";
            else if (!board.canPlace(tempShip)) cout << FG_RED << BOLD << "   [Xeta: Gemiler yan-yanasi dayana bilmez!]" << RST << "\n";
            else cout << FG_GRN << BOLD << "   [Yerlesdirme: ELA]" << RST << "\n";

            cout << "   [Oxlar]: Hereket | [r]: Firlat | [ENTER]: Yerlesdir | [BACKSPACE]: Geri | [ESC]: Cixis\n";

            char k = getKey();
            if (k == 'U' && iy > 0) iy--;
            else if (k == 'D' && iy < 9) iy++;
            else if (k == 'L' && ix > 0) ix--;
            else if (k == 'R' && ix < 9) ix++;
            else if (k == 'r' || k == 'R') currentDir = (currentDir == 0) ? 1 : 0;
            else if (k == KEY_ESC) { if (showExitSubMenu(this, 1, 4, 4, 4, 4)) return false; }
            else if (k == 8) placingOnBoard = false;
            else if (k == '\n' || k == '\r') { if (board.place(tempShip)) placingOnBoard = false; }
        }
    }

    ekrani_temizle();
    uiLine(54, '=');
    cout << FG_GRN << BOLD << "   Oyuncu " << num << " butun gemilerini ugurla yerlesdirdi!\n" << RST;
    uiLine(54, '=');
    cout << "\n   Novbeti merheleye kecmek ucun her hansi bir duymeye basin...";
    getKey();
    return true;
}

void Game::placementPhase() {
    _b1.reset(); _b2.reset();
    if (!doPlacement(1, _p1, _b1)) return;
    if (!doPlacement(2, _p2, _b2)) return;
    battlePhase(1, 4, 4, 4, 4);
}

void Game::battlePhase(int startTurn, int sx1, int sy1, int sx2, int sy2) {
    int turn = startTurn;
    int hx1 = sx1, hy1 = sy1;
    int hx2 = sx2, hy2 = sy2;

    string lbl1 = (_p1.getMode() == MODE_MANUAL) ? "Manual" : ((_p1.getMode() == MODE_BOT) ? "Bot" : "Auto");
    string lbl2 = (_p2.getMode() == MODE_MANUAL) ? "Manual" : ((_p2.getMode() == MODE_BOT) ? "Bot" : "Auto");
    string rezim_adi = lbl1 + "_vs_" + lbl2;

    while (true) {
        if (_b1.aliveCount() == 0) {
            ekrani_temizle(); cout << FG_RED << BOLD << "\n   OYUN BITDI! OYUNCU 2 QALIB GELDI!\n\n" << RST;
            saveHistoryToJSON("Player_2", rezim_adi);
            cout << "   Davam etmek ucun bir duymeye basin..."; getKey(); break;
        }
        if (_b2.aliveCount() == 0) {
            ekrani_temizle(); cout << FG_GRN << BOLD << "\n   OYUN BITDI! OYUNCU 1 QALIB GELDI!\n\n" << RST;
            saveHistoryToJSON("Player_1", rezim_adi);
            cout << "   Davam etmek ucun bir duymeye basin..."; getKey(); break;
        }

        ekrani_temizle();
        uiLine(70, '='); cout << "   " << BOLD << "DOYUS MERHELESI | Sira Oyuncu " << turn << "-dedir\n" << RST;
        uiLine(70, '='); cout << "\n";

        if (turn == 1) {
            if (_p1.getMode() == MODE_BOT) {
                drawBattleState(_b1, _b2, lbl1, lbl2, 1, hx1, hy1);
                Position mv = _bot1.makeMove(_b2);
                hx1 = mv.x; hy1 = mv.y;

                AttackResult res = _b2.attack(mv.x, mv.y);
                _bot1.process(_b2, mv, res);

                for (int i = 0; i < 30000000; ++i) {
                    int temp = i % 2;
                }
                if (res == ATK_MISS || res == ALREADY_ATK) turn = 2;
            }
            else {
                drawBattleState(_b1, _b2, lbl1, lbl2, 1, hx1, hy1);
                cout << "\n   [Oxlar]: Kursor | [ENTER]: Ates ac | [ESC]: Oyunu Saxla\n";
                char k = getKey();
                if (k == 'U' && hy1 > 0) hy1--;
                else if (k == 'D' && hy1 < 9) hy1++;
                else if (k == 'L' && hx1 > 0) hx1--;
                else if (k == 'R' && hx1 < 9) hx1++;
                else if (k == KEY_ESC) { if (showExitSubMenu(this, turn, hx1, hy1, hx2, hy2)) return; }
                else if (k == '\n' || k == '\r') {
                    AttackResult res = _b2.attack(hx1, hy1);
                    if (res == ATK_MISS) turn = 2;
                }
            }
        }
        else {
            if (_p2.getMode() == MODE_BOT) {
                drawBattleState(_b1, _b2, lbl1, lbl2, 2, hx2, hy2);
                Position mv = _bot2.makeMove(_b1);
                hx2 = mv.x; hy2 = mv.y;

                AttackResult res = _b1.attack(mv.x, mv.y);
                _bot2.process(_b1, mv, res);

                for (int i = 0; i < 30000000; ++i) {
                    int temp = i % 2;
                }
                if (res == ATK_MISS || res == ALREADY_ATK) turn = 1;
            }
            else {
                drawBattleState(_b1, _b2, lbl1, lbl2, 2, hx2, hy2);
                cout << "\n   [Oxlar]: Kursor | [ENTER]: Ates ac | [ESC]: Oyunu Saxla\n";
                char k = getKey();
                if (k == 'U' && hy2 > 0) hy2--;
                else if (k == 'D' && hy2 < 9) hy2++;
                else if (k == 'L' && hx2 > 0) hx2--;
                else if (k == 'R' && hx2 < 9) hx2++;
                else if (k == KEY_ESC) { if (showExitSubMenu(this, turn, hx1, hy1, hx2, hy2)) return; }
                else if (k == '\n' || k == '\r') {
                    AttackResult res = _b1.attack(hx2, hy2);
                    if (res == ATK_MISS) turn = 1;
                }
            }
        }
    }
}

void Game::run() {
    int menusecim = 0;
    while (true) {
        ana_menyu(menusecim);
        char choice = getKey();
        if (choice == 'U' && menusecim > 0) menusecim--;
        else if (choice == 'D' && menusecim < 3) menusecim++;
        else if (choice == '\n' || choice == '\r') {
            if (menusecim == 0) { selectPlayers(); placementPhase(); }
            else if (menusecim == 1) {
                int loadedTurn, lhx1, lhy1, lhx2, lhy2;
                if (loadGameFromJSON(loadedTurn, lhx1, lhy1, lhx2, lhy2)) {
                    ekrani_temizle();
                    cout << FG_GRN << "\n   Kohnə oyun JSON faylindan yuklendi!\n" << RST;
                    cout << "   Davam etmek ucun bir duymeye basin..."; getKey();
                    battlePhase(loadedTurn, lhx1, lhy1, lhx2, lhy2);
                }
                else {
                    ekrani_temizle();
                    cout << FG_RED << "\n   [Xeta: gamesave.json fayli tapilmadi!]\n" << RST;
                    cout << "   Geri qayitmaq ucun bir duymeye basin..."; getKey();
                }
            }
            else if (menusecim == 2) uiAbout();
            else if (menusecim == 3) break;
        }
    }
}

void Board::setCell(int x, int y, CellState state) {
    if (isInside(x, y)) {
        _grid[y][x] = state;
    }
}

int main() {
    srand((unsigned)time(nullptr));
    Game game;
    game.run();
}