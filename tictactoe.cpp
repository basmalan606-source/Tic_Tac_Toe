/*
 * Tic-Tac-Toe (X-O) Game - Team Template
 * Compile : g++ -std=c++11 -Wall -Wextra tictactoe.cpp -o ttt
 * ============================== TEAM SPLIT ==============================
 * main() is NOT part of the split (it is already written at the bottom).
 *
 * PERSON 1 : Board (all)  +  Game::checkGameEnd, Game::displayResult
 * PERSON 2 : Player + HumanPlayer (all)  +  Game::handleHumanMove,
 *            Game::switchPlayer, Game::reset
 * PERSON 3 : AIPlayer (all)  +  Game::handleAIMove
 * PERSON 4 : Game::Game, Game::~Game, Game::deletePlayers, Game::start,
 *            Game::playRound, Game::showMenu, Game::setupPvP, Game::setupPvC
 *
 * Sections A-C belong to the person in their title. Inside Section D (Game)
 * every function has a [PERSON N] tag above it - only touch yours.
 * =========================================================================
 *
 * RULES (do not deviate - see SRS Section 1.6):
 *  - Do NOT change any signature in the declarations below.
 *  - Only edit the function bodies inside YOUR section.
 *  - Empty cell is ' ' (space).  User input is 1-based, everything else 0-based.
 *  - Convert 1-based -> 0-based ONCE, in HumanPlayer::getMove.
 *  - Never write board1 = board2 (size is const). Copy-construct: Board copy = board;
 *  - Delete only player1 and player2. Never delete currentPlayer or winner.
 * =========================================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>

using namespace std;

enum Difficulty { EASY, HARD };

// ---------------------------- Board -------------------------------------
class Board {
private:
    vector<vector<char> > grid;   // size x size, empty cell = ' '
    const int size;               // set once in constructor

public:
    Board(int size = 3);
    void display() const;
    bool isValidMove(int row, int col) const;
    bool makeMove(int row, int col, char symbol);
    bool checkWin(char symbol) const;
    bool isFull() const;
    char getCell(int row, int col) const;
    void reset();
    int  getSize() const;
};

// ---------------------------- Player (abstract) -------------------------
class Player {
protected:
    string name;
    char   symbol;

public:
    Player(const string& name, char symbol);
    virtual ~Player() {}                       // MUST be virtual

    string getName() const;
    char   getSymbol() const;
    void   setName(const string& name);

    virtual void getMove(int& row, int& col) = 0;   // pure virtual, 0-based output
};

// ---------------------------- HumanPlayer -------------------------------
class HumanPlayer : public Player {
public:
    HumanPlayer(const string& name, char symbol);
    void getMove(int& row, int& col) override;
};

// ---------------------------- AIPlayer ----------------------------------
class AIPlayer : public Player {
private:
    Difficulty difficulty;

    int minimax(const Board& board, bool isMaximizing) const {
        int score = evaluateBoard(board);
        if (score == 10 || score == -10 || board.isFull()) return score;

        char aiSym = getSymbol();
        char oppSym = (aiSym == 'O') ? 'X' : 'O';
        int n = board.getSize();

        if (isMaximizing) {
            int best = -1000;
            for (int r = 0; r < n; ++r) {
                for (int c = 0; c < n; ++c) {
                    if (board.getCell(r, c) == ' ') {
                        Board copy = board;
                        copy.makeMove(r, c, aiSym);
                        int val = minimax(copy, false);
                        if (val > best) best = val;
                    }
                }
            }
            return best;
        }
        else {
            int best = 1000;
            for (int r = 0; r < n; ++r) {
                for (int c = 0; c < n; ++c) {
                    if (board.getCell(r, c) == ' ') {
                        Board copy = board;
                        copy.makeMove(r, c, oppSym);
                        int val = minimax(copy, true);
                        if (val < best) best = val;
                    }
                }
            }
            return best;
        }
    }

public:
    AIPlayer(const string& name, char symbol, Difficulty difficulty)
        : Player(name, symbol), difficulty(difficulty) {}

    Difficulty getDifficulty() const { return difficulty; }
    void setDifficulty(Difficulty newDifficulty) { difficulty = newDifficulty; }

    void getMove(int& row, int& col) override {
        row = -1;
        col = -1;
    }

    void getRandomMove(const Board& board, int& row, int& col) const {
        vector<pair<int, int>> emptyCells;
        int n = board.getSize();
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (board.getCell(r, c) == ' ') emptyCells.push_back({ r, c });
            }
        }
        if (emptyCells.empty()) {
            row = col = -1;
            return;
        }
        int idx = rand() % static_cast<int>(emptyCells.size());
        row = emptyCells[idx].first;
        col = emptyCells[idx].second;
    }

    int evaluateBoard(const Board& board) const {
        char aiSym = getSymbol();
        char oppSym = (aiSym == 'O') ? 'X' : 'O';
        if (board.checkWin(aiSym)) return 10;
        if (board.checkWin(oppSym)) return -10;
        return 0;
    }

    void getBestMove(Board& board, int& row, int& col) const {
        int bestScore = -1000;
        row = col = -1;
        char aiSym = getSymbol();
        int n = board.getSize();

        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (board.getCell(r, c) == ' ') {
                    Board copy = board;
                    copy.makeMove(r, c, aiSym);
                    int score = minimax(copy, false);
                    if (score > bestScore) {
                        bestScore = score;
                        row = r;
                        col = c;
                    }
                }
            }
        }
    }
};

// ---------------------------- Game --------------------------------------
class Game {
private:
    Board   board;
    Player* player1;        // OWNING
    Player* player2;        // OWNING
    Player* currentPlayer;  // non-owning alias (never delete)
    Player* winner;         // non-owning alias (never delete)
    bool    exitRequested;

    void playRound();       // private helper: runs ONE round (see SRS 6.1)
    void deletePlayers();   // private helper: delete + null player1/player2

public:
    Game();
    ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void start();
    void showMenu();
    void setupPvP();
    void setupPvC(Difficulty difficulty);
    void switchPlayer();
    void handleHumanMove(Player* player);
    void handleAIMove(AIPlayer* aiPlayer);
    bool checkGameEnd();
    void displayResult() const;
    void reset();
};

// ========================================================================
// ========================================================================
//  SECTION A  -  PERSON 1  -  Board
// ========================================================================
// ========================================================================

// SRS 3.1: store size in the member-initializer list, build grid of ' '.
Board::Board(int size) : grid(size, vector<char>(size, ' ')), size(size) {}

// SRS 4.1: EXACT format. Header: 4 spaces then column numbers separated by 3 spaces.
// Row line: row number, 3 spaces, cells separated by " | ".
// Between rows: 2 spaces then ---+---+---  (repeat pattern for N columns).
void Board::display() const {
    cout << "    ";

    for (int col = 1; col <= size; col++)
    {
        cout << col;
        if (col < size)
        {
            cout << "   ";
        }
    }
    cout << endl;

    for (int row = 0; row < size; row++)
    {
        cout << row + 1 << "   ";

        for (int col = 0; col < size; col++)
        {
            cout << grid[row][col];
            if (col < size - 1)
            {
                cout << " | ";
            }
        }
        cout << endl;
        if (row < size - 1)
        {
            cout << "  ";
            for (int col = 0; col < size; col++)
            {
                cout << "---";
                if (col < size - 1)
                {
                    cout << "+";
                }
            }
            cout << endl;
        }

    }
}

// SRS 4.2: check bounds FIRST, then grid[row][col] == ' '.
bool Board::isValidMove(int row, int col) const {
    (void)row; (void)col;
    if (row < 0 || row >= size || col < 0 || col >= size)
    {
        return false;
    }
    return grid[row][col] == ' ';
}

// SRS 4.3: reuse isValidMove(); return false and change nothing if invalid.
bool Board::makeMove(int row, int col, char symbol) {
    (void)row; (void)col; (void)symbol;
    if (!isValidMove(row, col))
    {
        return false;
    }
    grid[row][col] = symbol;
    return true;
}

// SRS 4.4: rows, columns, main diagonal, anti-diagonal.
// A line wins only if ALL cells == symbol. checkWin(' ') must NEVER return true.
bool Board::checkWin(char symbol) const {
    if (symbol == ' ')
    {
        return false;
    }

    for (int row = 0; row < size; row++)
    {
        bool winRow = true;
        for (int col = 0; col < size; col++)
        {
            if (grid[row][col] != symbol)
            {
                winRow = false;
            }
        }
        if (winRow)
        {
            return true;
        }
    }

    for (int col = 0; col < size; col++)
    {
        bool winCol = true;
        for (int row = 0; row < size; row++)
        {
            if (grid[row][col] != symbol)
            {
                winCol = false;
            }
        }
        if (winCol)
        {
            return true;
        }
    }

    bool winDiagonal = true;
    for (int i = 0; i < size; i++)
    {
        if (grid[i][i] != symbol)
        {
            winDiagonal = false;
        }
    }
    if (winDiagonal)
    {
        return true;
    }
    bool winAntiDiagonal = true;
    for (int i = 0; i < size; i++)
    {
        if (grid[i][size - 1 - i] != symbol)
        {
            winAntiDiagonal = false;
        }
    }

    return winAntiDiagonal;
}

// SRS 4.5: true when no cell equals ' '.
bool Board::isFull() const {
    for (int row = 0; row < size; row++)
    {
        for (int col = 0; col < size; col++)
        {
            if (grid[row][col] == ' ')
            {
                return false;
            }
        }
    }
    return true;
}

// SRS 4.6: out-of-range -> return ' ' (never read outside the vector).
char Board::getCell(int row, int col) const {
    (void)row; (void)col;
    if (row < 0 || row >= size || col < 0 || col >= size)
    {
        return ' ';
    }
    return grid[row][col];
}

// SRS 4.7: set every cell back to ' ' (do NOT reallocate / change size).
void Board::reset() {
    for (int row = 0; row < size; row++)
    {
        for (int col = 0; col < size; col++)
        {
            grid[row][col] = ' ';
        }
    }
}

// SRS 4.8
int Board::getSize() const {
    return size;
}

// ========================================================================
// ========================================================================
//  SECTION B  -  PERSON 2  -  Player + HumanPlayer
// ========================================================================
// ========================================================================

// SRS 3.2
Player::Player(const string& name, char symbol) : name(name), symbol(symbol) {}

string Player::getName() const {
    return name;
}

char Player::getSymbol() const {
    return symbol;
}

// The symbol can never change.
void Player::setName(const string& newName) {
    name = newName;
}

// SRS 3.2: simply forward to Player.
HumanPlayer::HumanPlayer(const string& name, char symbol) : Player(name, symbol) {}

// SRS 5.2:
//  - read ONE line with getline, parse EXACTLY two integers with istringstream
//  - subtract 1 from each (1-based -> 0-based) and store in row, col
//  - do NOT check if the cell is free (that is Game's job)
//  - bad format (not exactly two integers)  -> row = col = -1
//  - end-of-file (getline fails)            -> row = col = -1
void HumanPlayer::getMove(int& row, int& col) {
    row = -1;
    col = -1;

    string line;
    if (!getline(cin, line))
    {
        return;
    }

    istringstream input(line);
    int r, c;
    string extra;
    if (input >> r >> c && !(input >> extra))
    {
        row = r - 1;
        col = c - 1;
    }
}

// ========================================================================
// ========================================================================
//  SECTION C  -  PERSON 3  -  AIPlayer
//  (the whole AIPlayer class is written inside its declaration above)
// ========================================================================
// ========================================================================

// ========================================================================
// ========================================================================
//  SECTION D  -  Game (split between all 4 persons - see [PERSON N] tags)
// ========================================================================
// ========================================================================

// [PERSON 4]
// SRS 3.3: board default-constructed, pointers nullptr, exitRequested=false,
// [PERSON 4]
Game::Game() : board(), player1(nullptr), player2(nullptr),
currentPlayer(nullptr), winner(nullptr), exitRequested(false) {
    srand(static_cast<unsigned>(time(nullptr)));
}

// [PERSON 4]
Game::~Game() {
    deletePlayers();
}

// [PERSON 4]
void Game::deletePlayers() {
    delete player1;
    delete player2;
    player1 = nullptr;
    player2 = nullptr;
    currentPlayer = nullptr;
    winner = nullptr;
}

// [PERSON 4]
void Game::start() {
    while (true) {
        showMenu();
        if (exitRequested) {
            cout << "Thanks for playing. Goodbye!" << endl;
            return;
        }

        bool again = true;
        while (again) {
            playRound();
            if (exitRequested) {
                cout << "Thanks for playing. Goodbye!" << endl;
                return;
            }
            board.display();
            displayResult();

            while (true) {
                cout << "Play again? (y/n): ";
                string answer;
                if (!getline(cin, answer)) {
                    exitRequested = true;
                    cout << endl << "Thanks for playing. Goodbye!" << endl;
                    return;
                }
                if (answer == "y" || answer == "Y") break;
                if (answer == "n" || answer == "N") { again = false; break; }
            }
        }
    }
}

// [PERSON 4]
void Game::playRound() {
    reset();
    while (true) {
        board.display();

        AIPlayer* ai = dynamic_cast<AIPlayer*>(currentPlayer);
        if (ai != nullptr) handleAIMove(ai);
        else               handleHumanMove(currentPlayer);

        if (exitRequested) return;
        if (checkGameEnd()) return;
        switchPlayer();
    }
}

// [PERSON 4]
void Game::showMenu() {
    cout << "TIC-TAC-TOE GAME\n"
        << "================\n"
        << "1. Player vs Player\n"
        << "2. Player vs Computer (Easy)\n"
        << "3. Player vs Computer (Hard)\n"
        << "4. Exit\n\n";

    while (true) {
        cout << "Select game mode: ";
        string line;
        if (!getline(cin, line)) {
            exitRequested = true;
            return;
        }

        istringstream iss(line);
        int choice;
        string extra;
        if (!(iss >> choice) || (iss >> extra) || choice < 1 || choice > 4) {
            cout << "Invalid choice. Please select 1-4." << endl;
            continue;
        }

        deletePlayers();
        if (choice == 1) setupPvP();
        else if (choice == 2) setupPvC(EASY);
        else if (choice == 3) setupPvC(HARD);
        else                  exitRequested = true;
        return;
    }
}

// [PERSON 4]
void Game::setupPvP() {
    string name1, name2;
    cout << "Enter name for Player 1 (X): ";
    if (!getline(cin, name1)) { exitRequested = true; return; }
    cout << "Enter name for Player 2 (O): ";
    if (!getline(cin, name2)) { exitRequested = true; return; }

    if (name1.empty()) name1 = "Player 1";
    if (name2.empty()) name2 = "Player 2";

    player1 = new HumanPlayer(name1, 'X');
    player2 = new HumanPlayer(name2, 'O');
}

// [PERSON 4]
void Game::setupPvC(Difficulty difficulty) {
    string name;
    cout << "Enter your name (X): ";
    if (!getline(cin, name)) { exitRequested = true; return; }
    if (name.empty()) name = "Player 1";

    player1 = new HumanPlayer(name, 'X');
    player2 = new AIPlayer("Computer", 'O', difficulty);
}
// [PERSON 2]
// SRS 6.5: never allocates or deletes anything.
void Game::switchPlayer() {
    currentPlayer = (currentPlayer == player1) ? player2 : player1;
}

// [PERSON 2]
// SRS 6.6 / 6.7
void Game::handleHumanMove(Player* player) {
    while (true) {
        cout << player->getName() << " (" << player->getSymbol()
            << "), enter row and column (1-" << board.getSize() << "): ";

        int row, col;
        player->getMove(row, col);                     // already 0-based

        if (row == -1 && col == -1 && cin.eof()) {     // end of input
            exitRequested = true;
            return;
        }
        if (row < 0 || col < 0 || row >= board.getSize() || col >= board.getSize()) {
            cout << "Invalid input. Please enter two numbers between 1 and "
                << board.getSize() << "." << endl;
            continue;
        }
        if (!board.isValidMove(row, col)) {
            cout << "That cell is already taken. Try again." << endl;
            continue;
        }
        board.makeMove(row, col, player->getSymbol());
        return;
    }
}

// [PERSON 3]
// SRS 6.8
void Game::handleAIMove(AIPlayer* aiPlayer) {
    int row = -1, col = -1;
    if (aiPlayer->getDifficulty() == EASY) aiPlayer->getRandomMove(board, row, col);
    else                                   aiPlayer->getBestMove(board, row, col);

    board.makeMove(row, col, aiPlayer->getSymbol());   // must succeed
    cout << aiPlayer->getName() << " (" << aiPlayer->getSymbol()
        << ") plays row " << row + 1 << ", column " << col + 1 << endl;
}

// [PERSON 1]
// SRS 6.9: win check FIRST, then full board.
bool Game::checkGameEnd() {
    if (board.checkWin(currentPlayer->getSymbol())) {
        winner = currentPlayer;
        return true;
    }
    if (board.isFull()) {
        winner = nullptr;                              // draw
        return true;
    }
    return false;
}

// [PERSON 1]
// SRS 6.10
void Game::displayResult() const {
    if (winner == nullptr) {
        cout << "It's a draw!" << endl;
    }
    else if (dynamic_cast<AIPlayer*>(winner) != nullptr) {
        cout << winner->getName() << " (" << winner->getSymbol()
            << ") wins! Better luck next time." << endl;
    }
    else {
        cout << "Congratulations " << winner->getName() << " ("
            << winner->getSymbol() << ") wins!" << endl;
    }
}

// [PERSON 2]
// SRS 6.11
void Game::reset() {
    board.reset();
    winner = nullptr;
    currentPlayer = player1;
}

// ------------------------------------------------------------------------
//  main
// ------------------------------------------------------------------------

int main() {
    Game game;
    game.start();
    return 0;
}