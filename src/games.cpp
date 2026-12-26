#include "games.h"

#include "input.h"

bool TicTacToe::play(int cell) {
    if (finished() || cell < 1 || cell > 9) return false;
    char& target = cells_[static_cast<std::size_t>(cell - 1)];
    if (target == 'X' || target == 'O') return false;
    target = turn_;
    turn_ = turn_ == 'X' ? 'O' : 'X';
    ++moves_;
    return true;
}

char TicTacToe::winner() const {
    static const int lines[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6},
                                    {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};
    for (const auto& line : lines) {
        const char first = cells_[static_cast<std::size_t>(line[0])];
        if (first == cells_[static_cast<std::size_t>(line[1])] && first == cells_[static_cast<std::size_t>(line[2])])
            return first;
    }
    return ' ';
}

bool TicTacToe::finished() const { return winner() != ' ' || moves_ == 9; }

void TicTacToe::print(std::ostream& out) const {
    out << "\n";
    for (std::size_t row = 0; row < 3; ++row) {
        out << "   " << cells_[row * 3] << " | " << cells_[row * 3 + 1] << " | " << cells_[row * 3 + 2] << "\n";
        if (row < 2) out << "  ---+---+---\n";
    }
    out << "\n";
}

void playTicTacToe(std::istream& in, std::ostream& out) {
    TicTacToe game;
    while (!game.finished()) {
        game.print(out);
        const std::string prompt = std::string("Player ") + game.turn() + ", choose a cell: ";
        while (!game.play(readInt(in, out, prompt, 1, 9))) out << "  That cell is taken.\n";
    }
    game.print(out);
    if (game.winner() == ' ')
        out << "It's a draw.\n";
    else
        out << "Player " << game.winner() << " wins!\n";
}

bool playGuessing(std::istream& in, std::ostream& out, int secret) {
    out << "\nI picked a number from 1 to " << kGuessMax << ".\n";
    for (int left = kGuessAttempts; left > 0; --left) {
        const int guess = readInt(in, out, "Guess (" + std::to_string(left) + " left): ", 1, kGuessMax);
        if (guess == secret) {
            out << "Correct, you win!\n";
            return true;
        }
        out << (guess < secret ? "Too low.\n" : "Too high.\n");
    }
    out << "You lost. The number was " << secret << ".\n";
    return false;
}

void runGames(std::istream& in, std::ostream& out, std::mt19937& random) {
    while (true) {
        out << "\n=== Game Center ===\n1. Tic-Tac-Toe (two players)\n2. Number guessing\n0. Back\n";
        const int choice = readInt(in, out, "Choice: ", 0, 2);
        if (choice == 0) return;
        if (choice == 1)
            playTicTacToe(in, out);
        else
            playGuessing(in, out, std::uniform_int_distribution<int>(1, kGuessMax)(random));
    }
}
