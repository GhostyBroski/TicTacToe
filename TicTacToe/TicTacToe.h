#ifndef TICTACTOE_H
#define TICTACTOE_H

#include <vector>
#include <string>

class TicTacToe {
private:
    std::vector<char> board;
    char currentPlayer;
    int wins;
    int losses;
    int draws;

    // AI Minimax Helpers
    int minimax(std::vector<char>& b, int depth, bool isMax);

public:
    TicTacToe();

    // Game Actions
    void reset();
    bool makeMove(int index);
    void switchPlayer();
    char checkWinner();
    bool isFull();

    // Getters
    const std::vector<char>& getBoard() const { return board; }
    char getCurrentPlayer() const { return currentPlayer; }
    std::string getScoreString() const;

    // AI Logic
    int getBestMove(int difficulty);

    // File I/O
    void saveGame(std::string filename);
    bool loadGame(std::string filename);
    void saveScores();
    void loadScores();
    void resetScore();
    void addWin();
    void addLoss();
    void addDraw();
};

#endif