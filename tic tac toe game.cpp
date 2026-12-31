#include <iostream>
#include <limits>

using namespace std;

const int SIZE = 3;

void resetBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            board[i][j] = ' ';
        }
    }
}

void printBoard(const char board[SIZE][SIZE]) {
    cout << "\n     1   2   3\n";
    cout << "   +---+---+---+\n";
    for (int i = 0; i < SIZE; ++i) {
        cout << " " << (i + 1) << " |";
        for (int j = 0; j < SIZE; ++j) {
            cout << " " << board[i][j] << " |";
        }
        cout << "\n   +---+---+---+\n";
    }
    cout << "\n";
}

bool checkWin(const char board[SIZE][SIZE], char player) {
    // Check 3 rows and 3 columns
    for (int i = 0; i < SIZE; ++i) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return true;
    }
    // Check 2 diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;

    return false;
}

bool checkDraw(const char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == ' ')
                return false;
        }
    }
    return true;
}

int main() {
    char board[SIZE][SIZE];
    int scoreX = 0, scoreO = 0, draws = 0;
    char playAgain = 'y';

    cout << "=== TIC-TAC-TOE GAME ===\n";

    while (playAgain == 'y' || playAgain == 'Y') {
        resetBoard(board);
        char currentPlayer = 'X';
        bool gameOver = false;

        while (!gameOver) {
            printBoard(board);

            int row, col;
            cout << "Player " << currentPlayer << ", enter row and column (1-3 1-3): ";

            // Handle non-numeric input safely
            if (!(cin >> row >> col)) {
                cout << "Invalid input! Please enter two numbers between 1 and 3.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            // Reject moves outside the board
            if (row < 1 || row > 3 || col < 1 || col > 3) {
                cout << "Out of bounds! Row and column must be between 1 and 3.\n";
                continue;
            }

            // Reject moves on a taken square
            if (board[row - 1][col - 1] != ' ') {
                cout << "That square is already taken! Please choose another.\n";
                continue;
            }

            board[row - 1][col - 1] = currentPlayer;

            if (checkWin(board, currentPlayer)) {
                printBoard(board);
                cout << "Player " << currentPlayer << " wins!\n";
                if (currentPlayer == 'X') scoreX++;
                else scoreO++;
                gameOver = true;
            } else if (checkDraw(board)) {
                printBoard(board);
                cout << "It's a draw!\n";
                draws++;
                gameOver = true;
            } else {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        cout << "\n--- Scoreboard ---\n";
        cout << "Player X: " << scoreX << "\n";
        cout << "Player O: " << scoreO << "\n";
        cout << "Draws:    " << draws << "\n";
        cout << "------------------\n";

        cout << "\nPlay again? (y/n): ";
        cin >> playAgain;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "\nThanks for playing!\n";
    return 0;
}


Tic tac Toe