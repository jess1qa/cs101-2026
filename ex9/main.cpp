#include <chrono>
#include <iostream>
#include <string>
#include <thread>

using namespace std;

class TicTacToe {
public:
    TicTacToe();
    void play();

private:
    static const int kWidth = 3;
    static const int kCellCount = kWidth * kWidth;
    static const int kLineCount = 8;
    static const int kLines[kLineCount][kWidth];

    char board_[kCellCount];
    int current_player_;
    int move_count_;

    void clearScreen() const;
    void drawBoard() const;
    void printBlockRow() const;
    void printMarkRow(int row) const;
    bool readMove(int &position);
    bool parseMove(const string &input, int &position) const;
    bool isEmptyCell(int position) const;
    bool hasWinner() const;
    char currentMark() const;
    void switchPlayer();
};

const int TicTacToe::kLines[TicTacToe::kLineCount][TicTacToe::kWidth] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};

TicTacToe::TicTacToe() : current_player_(1), move_count_(0) {
    for (int i = 0; i < kCellCount; ++i) {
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
    int first = row * kWidth;
    cout << "  " << board_[first] << "  █  " << board_[first + 1]
         << "  █  " << board_[first + 2] << endl;
}

void TicTacToe::drawBoard() const {
    clearScreen();
    cout << "-- Tic Tac Toe -- CSIE@CGU" << endl;
    cout << "Player 1 (X)  -  Player 2 (O)" << endl;
    cout << endl;

    for (int row = 0; row < kWidth; ++row) {
        printBlockRow();
        printMarkRow(row);
        printBlockRow();
        if (row < kWidth - 1) {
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

bool TicTacToe::isEmptyCell(int position) const {
    char cell = board_[position - 1];
    return cell != 'X' && cell != 'O';
}

// 只接受單一個 1~9 的數字（前後空白可忽略），例如 "5abc"、"9 9" 都視為錯誤
bool TicTacToe::parseMove(const string &input, int &position) const {
    size_t begin = input.find_first_not_of(" \t\r");
    if (begin == string::npos) {
        return false;
    }
    size_t end = input.find_last_not_of(" \t\r");
    if (end != begin) {
        return false;
    }

    char digit = input[begin];
    if (digit < '1' || digit > '9') {
        return false;
    }
    position = digit - '0';
    return isEmptyCell(position);
}

// 讀取目前玩家的下一步；輸入結束 (EOF) 時回傳 false
bool TicTacToe::readMove(int &position) {
    while (true) {
        drawBoard();
        cout << "Player " << current_player_ << ", 請輸入『1~9』的數字：";

        string input;
        if (!getline(cin, input)) {
            cout << endl;
            return false;
        }
        if (parseMove(input, position)) {
            return true;
        }

        cout << "請重新輸入下一步" << endl;
        this_thread::sleep_for(chrono::seconds(1));
    }
}

bool TicTacToe::hasWinner() const {
    for (int i = 0; i < kLineCount; ++i) {
        char first = board_[kLines[i][0]];
        if (first == board_[kLines[i][1]] && first == board_[kLines[i][2]]) {
            return true;
        }
    }
    return false;
}

void TicTacToe::play() {
    int position = 0;
    while (readMove(position)) {
        board_[position - 1] = currentMark();
        ++move_count_;

        if (hasWinner()) {
            drawBoard();
            cout << "==>Player " << current_player_ << " win" << endl;
            return;
        }
        if (move_count_ == kCellCount) {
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
