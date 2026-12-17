#include <chrono>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include <thread>

using namespace std;

class TicTacToe {
public:
    TicTacToe();
    void play();

private:
    static const int kSize = 9;

    char board_[kSize];
    int current_player_;
    int move_count_;

    void clearScreen() const;
    void drawBoard() const;
    void printBlockRow() const;
    void printMarkRow(int row) const;
    int readMove();
    bool isValidMove(int position) const;
    bool hasWinner() const;
    char currentMark() const;
    void switchPlayer();
};

TicTacToe::TicTacToe() : current_player_(1), move_count_(0) {
    for (int i = 0; i < kSize; ++i) {
        board_[i] = static_cast<char>('1' + i);
    }
}

void TicTacToe::clearScreen() const {
    cout << "\033[2J\033[1;1H";
}

void TicTacToe::printBlockRow() const {
    cout << "     █     █" << endl;
}

void TicTacToe::printMarkRow(int row) const {
    cout << "  " << board_[row * 3] << "  █  " << board_[row * 3 + 1]
         << "  █  " << board_[row * 3 + 2] << endl;
}

void TicTacToe::drawBoard() const {
    clearScreen();
    cout << "-- Tic Tac Toe -- CSIE@CGU" << endl;
    cout << "Player 1 (X)  -  Player 2 (O)" << endl;
    cout << endl;

    for (int row = 0; row < 3; ++row) {
        printBlockRow();
        printMarkRow(row);
        printBlockRow();
        if (row < 2) {
            cout << "█████████████████" << endl;
        }
    }
    cout << endl;
}

char TicTacToe::currentMark() const {
    return (current_player_ == 1) ? 'X' : 'O';
}

void TicTacToe::switchPlayer() {
    current_player_ = (current_player_ == 1) ? 2 : 1;
}

bool TicTacToe::isValidMove(int position) const {
    if (position < 1 || position > kSize) {
        return false;
    }
    char cell = board_[position - 1];
    return cell != 'X' && cell != 'O';
}

int TicTacToe::readMove() {
    while (true) {
        drawBoard();
        cout << "Player " << current_player_ << ", 請輸入『1~9』的數字：";

        int position = 0;
        if (cin >> position && isValidMove(position)) {
            return position;
        }

        if (cin.eof()) {
            exit(0);
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "請重新輸入下一步" << endl;
        this_thread::sleep_for(chrono::seconds(1));
    }
}

bool TicTacToe::hasWinner() const {
    static const int kLines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };

    for (int i = 0; i < 8; ++i) {
        if (board_[kLines[i][0]] == board_[kLines[i][1]] &&
            board_[kLines[i][1]] == board_[kLines[i][2]]) {
            return true;
        }
    }
    return false;
}

void TicTacToe::play() {
    while (true) {
        int position = readMove();
        board_[position - 1] = currentMark();
        ++move_count_;

        if (hasWinner()) {
            drawBoard();
            cout << "==>Player " << current_player_ << " win" << endl;
            return;
        }
        if (move_count_ == kSize) {
            drawBoard();
            cout << "==>Game draw" << endl;
            return;
        }
        switchPlayer();
    }
}

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
