#pragma once
#include <iosfwd>
#include <random>
#include <string>

class TicTacToe {
public:
    // Places the current player's sign on cell 1-9 and passes the turn.
    // Returns false if the cell is taken, out of range, or the game is over.
    bool play(int cell);
    char turn() const { return turn_; }
    char winner() const;  // 'X', 'O', or ' ' if nobody has won
    bool finished() const;
    void print(std::ostream& out) const;

private:
    std::string cells_ = "123456789";
    char turn_ = 'X';
    int moves_ = 0;
};

constexpr int kGuessMax = 100;
constexpr int kGuessAttempts = 5;

void playTicTacToe(std::istream& in, std::ostream& out);
bool playGuessing(std::istream& in, std::ostream& out, int secret);  // true if the player wins
void runGames(std::istream& in, std::ostream& out, std::mt19937& random);
