#include<iostream>
#include<windows.h>
#include<conio.h>

using namespace std;

const int BOARD_SIZE = 3;

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE], int cursorY, int cursorX) {
	system("cls");
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			if (i == cursorY && j == cursorX) {
				cout << "[" << board[i][j] << "]";
			}
			else { cout << " "<< board[i][j] << " "; }
		}
		cout << endl;
	}
}

bool checkWin(char board[BOARD_SIZE][BOARD_SIZE], char player) {
	// Check rows and columns
	for (int i = 0; i < BOARD_SIZE; i++) {
		if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
			(board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
			return true;
		}
	}
	// Check diagonals
	if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
		(board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
		return true;
	}
	return false;
}

bool isDraw(char board[BOARD_SIZE][BOARD_SIZE]) {
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			if (board[i][j] == ' ') {
				return false;
			}
		}
	}
	return true;
}

int main() {
	char board[BOARD_SIZE][BOARD_SIZE];
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			board[i][j] = ' ';
		}
	}

	int cursorY = 1, cursorX = 1;
	char player = 'x';
	bool running = true;

	while (running) {
		initializeBoard(board, cursorY, cursorX);

		if (_kbhit()) {
			int ch = _getch();
			if (ch == 'q') { break; }

			 if (ch == 224) {
				int arrow = _getch();
				switch (arrow) {
				case 72: if (cursorY > 0) cursorY--; break; // Up
				case 80: if (cursorY < BOARD_SIZE - 1) cursorY++; break; // Down
				case 75: if (cursorX > 0) cursorX--; break; // Left
				case 77: if (cursorX < BOARD_SIZE - 1) cursorX++; break; // Right
				}

				
			}
			 if (ch == ' ') {
				 if (board[cursorY][cursorX] == ' ') {
					 board[cursorY][cursorX] = player;
					 if (checkWin(board, player)) {
						 initializeBoard(board, cursorY, cursorX);
						 cout << "Player " << player << " wins!" << endl;
						 running = false;
					 }
					 else if (isDraw(board)) {
						 initializeBoard(board, cursorY, cursorX);
						 cout << "It's a draw!" << endl;
						 running = false;
					 }
					 player = (player == 'x') ? 'o' : 'x';
				 }
			 }
		}
		Sleep(100);
	}

	cout << "Game Over " << endl;
	return 0;
}