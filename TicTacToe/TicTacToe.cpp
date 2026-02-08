#include "TicTacToe.h"
#include <fstream>
#include <algorithm>
#include <ctime>

TicTacToe::TicTacToe() {
    wins = 0; losses = 0; draws = 0;
    reset();
}

void TicTacToe::reset() {
    board = std::vector<char>(9, ' ');
    currentPlayer = 'X';
}

bool TicTacToe::makeMove(int index) {
    if (index < 0 || index > 8 || board[index] != ' ') return false;
    board[index] = currentPlayer;
    return true;
}

void TicTacToe::switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

char TicTacToe::checkWinner() {
    int wins_coord[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8}, // Rows
        {0,3,6}, {1,4,7}, {2,5,8}, // Cols
        {0,4,8}, {2,4,6}             // Diagonals
    };
    for (auto& c : wins_coord) {
        if (board[c[0]] != ' ' && board[c[0]] == board[c[1]] && board[c[1]] == board[c[2]])
            return board[c[0]];
    }
    return ' ';
}

bool TicTacToe::isFull() {
    for (char c : board) if (c == ' ') return false;
    return true;
}

int TicTacToe::getBestMove(int difficulty) {
    if (difficulty == 1) { // Easy: Random
        std::vector<int> available;
        for (int i = 0; i < 9; i++) if (board[i] == ' ') available.push_back(i);
        return available[rand() % available.size()];
    }

    if (difficulty == 2) { // Medium: 50/50 Chance
        if (rand() % 2 == 0) return getBestMove(3);
        else return getBestMove(1);
    }

    // Hard: Minimax
    int bestVal = -1000;
    int bestMove = -1;
    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            board[i] = 'O';
            int moveVal = minimax(board, 0, false);
            board[i] = ' ';
            if (moveVal > bestVal) {
                bestMove = i;
                bestVal = moveVal;
            }
        }
    }
    return bestMove;
}

int TicTacToe::minimax(std::vector<char>& b, int depth, bool isMax) {
    char winner = checkWinner();
    if (winner == 'O') return 10 - depth;
    if (winner == 'X') return depth - 10;
    if (isFull()) return 0;

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < 9; i++) {
            if (b[i] == ' ') {
                b[i] = 'O';
                best = std::max(best, minimax(b, depth + 1, false));
                b[i] = ' ';
            }
        }
        return best;
    }
    else {
        int best = 1000;
        for (int i = 0; i < 9; i++) {
            if (b[i] == ' ') {
                b[i] = 'X';
                best = std::min(best, minimax(b, depth + 1, true));
                b[i] = ' ';
            }
        }
        return best;
    }
}

void TicTacToe::saveGame(std::string filename) {
    std::ofstream ofs(filename);
    if (ofs.is_open()) {
        ofs << currentPlayer << "\n";
        for (char c : board) ofs << (c == ' ' ? '_' : c);
        ofs.close();
    }
}

bool TicTacToe::loadGame(std::string filename) {
    std::ifstream ifs(filename);
    if (!ifs.is_open()) return false;
    ifs >> currentPlayer;
    std::string bStr;
    ifs >> bStr;
    for (int i = 0; i < 9; i++) {
        board[i] = (bStr[i] == '_' ? ' ' : bStr[i]);
    }
    return true;
}

void TicTacToe::saveScores() {
    std::ofstream ofs("scores.dat");
    ofs << wins << " " << losses << " " << draws;
}

void TicTacToe::loadScores() {
    std::ifstream ifs("scores.dat");
    if (ifs >> wins >> losses >> draws) {}
    else { wins = 0; losses = 0; draws = 0; }
}

void TicTacToe::resetScore() { wins = 0; losses = 0; draws = 0; saveScores(); }
void TicTacToe::addWin() { wins++; saveScores(); }
void TicTacToe::addLoss() { losses++; saveScores(); }
void TicTacToe::addDraw() { draws++; saveScores(); }
std::string TicTacToe::getScoreString() const {
    return "W: " + std::to_string(wins) + "  L: " + std::to_string(losses) + "  D: " + std::to_string(draws);
}