#include <iostream>
using namespace std;

char board[3][3];

// Function to initialize board
void initializeBoard() {
    char ch = '1';
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            board[i][j] = ch++;
        }
    }
}

// Function to display board
void displayBoard() {
    cout << "\n";
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            cout << " " << board[i][j] << " ";
            if(j < 2)
                cout << "|";
        }
        cout << "\n";
        if(i < 2)
            cout << "-----------\n";
    }
    cout << "\n";
}

// Function to place mark
bool placeMark(int choice, char mark) {
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if(board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = mark;
        return true;
    }
    return false;
}

// Function to check winner
bool checkWinner(char mark) {
    // Rows and columns
    for(int i = 0; i < 3; i++) {
        if(board[i][0] == mark && board[i][1] == mark && board[i][2] == mark)
            return true;

        if(board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)
            return true;
    }

    // Diagonals
    if(board[0][0] == mark && board[1][1] == mark && board[2][2] == mark)
        return true;

    if(board[0][2] == mark && board[1][1] == mark && board[2][0] == mark)
        return true;

    return false;
}

// Function to check draw
bool checkDraw() {
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }
    return true;
}

int main() {
    char playAgain;

    do {
        initializeBoard();

        int choice;
        char currentPlayer = 'X';

        while(true) {
            displayBoard();

            cout << "Player " << currentPlayer << ", enter position (1-9): ";
            cin >> choice;

            if(choice < 1 || choice > 9 || !placeMark(choice, currentPlayer)) {
                cout << "Invalid move! Try again.\n";
                continue;
            }

            if(checkWinner(currentPlayer)) {
                displayBoard();
                cout << "Player " << currentPlayer << " wins!\n";
                break;
            }

            if(checkDraw()) {
                displayBoard();
                cout << "Game Draw!\n";
                break;
            }

            // Switch player
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }

        cout << "Do you want to play again? (y/n): ";
        cin >> playAgain;

    } while(playAgain == 'y' || playAgain == 'Y');

    cout << "Thanks for playing!\n";

    return 0;
}