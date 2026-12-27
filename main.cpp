#include "raylib.h"
#include<cassert>
#include <chrono>
#include <iostream>


void DrawGrid()
{
	// Two vertical lines
	DrawLine(225, 150, 225, 600, DARKGRAY);
	DrawLine(375, 150, 375, 600, DARKGRAY);

	// Two horizontal lines
	DrawLine(75, 300, 525, 300, DARKGRAY);
	DrawLine(75, 450, 525, 450, DARKGRAY);
}
void DrawBoardCells(const char board[3][3]) 
{
	for (int row = 0; row < 3; row++)
	{
		for (int col = 0; col < 3; col++)
		{
			int x = 75 + col * 150;
			int y = 150 + row * 150;

			if (board[row][col] == 'X')
			{
				DrawLine(x + 30, y + 30, x + 120, y + 120, RED);
				DrawLine(x + 120, y + 30, x + 30, y + 120, RED);
			}
			else if (board[row][col] == 'O')
			{
				DrawCircle(x + 75, y + 75, 45, BLUE);
			}
			else
			{
				DrawRectangle(x + 30, y + 30, 90, 90, LIGHTGRAY);
			}
		}
	}
}
void DrawGameStatus(char winner, char currentPlayer, bool isDraw)
{
	// Display the winner or current player's turn. 
	if (winner == 'X')
	{
		DrawText("player X Wins!", 190, 95, 24, RED);
	}
	else if (winner == 'O')
	{
		DrawText("Player O Wins!", 190, 95, 24, BLUE);
	}
	else if (isDraw == true)
	{
		DrawText("It's a Draw!", 190, 95, 24, BLACK);
	}
	else if (currentPlayer == 'X')
	{
		DrawText("Player X's Turn", 190, 95, 24, RED);
	}
	else if (currentPlayer == 'O')
	{
		DrawText("Player O's Turn", 190, 95, 24, BLUE);
	}
}

char checkWinner(const char board[3][3])
{
	//Check Horizontal Wins
	for (int i = 0; i < 3; i++)
	{
		if (board[i][0] != ' ' &&
			board[i][0] == board[i][1] &&
			board[i][1] == board[i][2])
		{
			return board[i][0];
		}
	}
	//Check Vertical Wins
	for (int i = 0; i < 3; i++)
		if (board[0][i] != ' ' &&
			board[0][i] == board[1][i] &&
			board[1][i] == board[2][i])
		{
			return board[0][i];
		}
	//Check Diagonal Wins
		if (board[0][0] != ' ' &&
			board[0][0] == board[1][1] &&
			board[1][1] == board[2][2])
		{
			return board[0][0];
		}

		if (board[0][2] != ' ' &&
			board[0][2] == board[1][1] &&
			board[1][1] == board[2][0])
		{
			return board[0][2];
		}
	return ' ';
}
void BenchmarkCheckWinner()
{
	char earlyWinBoard[3][3] = {
		{ 'X', 'X', 'X' },
		{ 'O', 'O', ' ' },
		{ ' ', ' ', ' ' }
	};
	char lateWinBoard[3][3] = {
		{ 'X', 'X', 'O' },
		{ ' ', 'O', 'X' },
		{ 'O', ' ', ' ' }
	};
	char drawBoard[3][3] = {
		{ 'X', 'O', 'X' },
		{ 'X', 'O', 'O' },
		{ 'O', 'X', 'X' }
	};
	const int iterations = 1000000;
	int checksum = 0;
	volatile auto runCheck = &checkWinner;
	auto start = std::chrono::steady_clock::now();
	for (int i = 0; i < iterations; i++)
	{
		// Check earlyWinBoard
		checksum += runCheck(earlyWinBoard);
		// Check lateWinBoard
		checksum += runCheck(lateWinBoard);
		// Check drawBoard
		checksum += runCheck(drawBoard);
	}
	auto end = std::chrono::steady_clock::now();
	double elapsedTime = std::chrono::duration<double, std::milli>(end - start).count();
	std::cout << "checksum: " << checksum << '\n';
	std::cout << "Total Time: " << elapsedTime << " ms\n";

	int totalOperations = iterations * 3;
	double averageTime = (elapsedTime * 1000000.0) / totalOperations;
	double operationsPerSecond = totalOperations / (elapsedTime / 1000.0);

	std::cout << "Total Operations: " << totalOperations << '\n';
	std::cout << "Average Time: " << averageTime << " ns\n";
	std::cout << "Operations Per Second: " << operationsPerSecond << '\n';
}
void TestCheckWinner()
{
	char testBoard[3][3] = {
		{ 'X', 'X', 'X' },
		{ 'O', 'O', ' ' },
		{ ' ', ' ', ' ' }
	};
	char verticalTestBoard[3][3] = {
		{ 'X', 'O', 'X' },
		{ 'X', 'O', ' ' },
		{ ' ', 'O', ' ' }
	};
	char diagonalTestBoard[3][3] = {
		{ 'X', 'O', ' ' },
		{ 'O', 'X', ' ' },
		{ ' ', ' ', 'X' }
	};
	char secondaryDiagonalTestBoard[3][3] = {
		{ 'X', 'X', 'O' },
		{ ' ', 'O', 'X' },
		{ 'O', ' ', ' ' }
	};
	char emptyTestBoard[3][3] = {
		{ ' ', ' ', ' ' },
		{ ' ', ' ', ' ' },
		{ ' ', ' ', ' ' }
	};
	char unfinishedTestBoard[3][3] = {
		{ 'X', 'O', ' ' },
		{ ' ', 'X', ' ' },
		{ 'O', ' ', ' ' }
	};
	char drawTestBoard[3][3] = {
		{ 'X', 'O', 'X' },
		{ 'X', 'O', 'O' },
		{ 'O', 'X', 'X' }
	};
	assert(checkWinner(testBoard) == 'X');
	assert(checkWinner(verticalTestBoard) == 'O');
	assert(checkWinner(diagonalTestBoard) == 'X');
	assert(checkWinner(secondaryDiagonalTestBoard) == 'O');
	assert(checkWinner(emptyTestBoard) == ' ');
	assert(checkWinner(unfinishedTestBoard) == ' ');
	assert(checkWinner(drawTestBoard) == ' ');

}
void ResetGame(char board[3][3],
	char& currentPlayer,
	char& winner,
	int& moveCount,
	bool& isDraw)
{
	//Reset game state 
		currentPlayer = 'X';
		winner = ' ';
		moveCount = 0;
		isDraw = false;

		for (int row = 0; row < 3; row++)
		{
			for (int column = 0; column < 3; column++)
			{
				//Clear the current cell here
				board[row][column] = ' ';
			}
		}
	//Clear all board cells

}
void TestResetGame()
{
	char resetTestBoard[3][3]{
		{ 'O', 'X', 'X' },
		{ 'X', 'X', 'O' },
		{ 'O', 'O', 'X' }
	};
	char currentPlayer = 'O';
	char winner = ' ';
	int moveCount = 9;
	bool isDraw = true;
	ResetGame(resetTestBoard, currentPlayer, winner, moveCount, isDraw);

	assert(currentPlayer == 'X');
	assert(winner == ' ');
	assert(moveCount == 0);
	assert(isDraw == false);

	for (int row = 0; row < 3; row++)
	{
		for (int column = 0; column < 3; column++)
		{
			// Assert that the current cell is empty
			assert(resetTestBoard[row][column] == ' ');
		}
	}	

	char winningResetTestBoard[3][3] = {
				{ 'X', 'X', 'X' },
				{ 'O', 'O', ' ' },
				{ ' ', ' ', ' ' }
	};

	currentPlayer = 'O';
	winner = 'X';
	moveCount = 5;
	isDraw = false;

	ResetGame(winningResetTestBoard, currentPlayer, winner, moveCount, isDraw);

	assert(currentPlayer == 'X');
	assert(winner == ' ');
	assert(moveCount == 0);
	assert(isDraw == false);
	
	for (int row = 0; row < 3; row++)
	{
		for (int column = 0; column < 3; column++)
		{
			assert(winningResetTestBoard[row][column] == ' ');
		}
	}
}
void HandleInput(char board[3][3],
	char& currentPlayer,
	char& winner,
	int& moveCount,
	bool& isDraw)
{
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && winner == ' ')
	{
		int mouseX = GetMouseX();
		int mouseY = GetMouseY();

		// Check that the click is inside the board. 
		if (mouseX >= 75 && mouseX < 525 && mouseY >= 150 && mouseY < 600)
		{
			int column = (mouseX - 75) / 150;
			int row = (mouseY - 150) / 150;

			// Place the X in the board array if the cell is empty
			if (board[row][column] == ' ')
			{
				board[row][column] = currentPlayer;
				moveCount++;

				winner = checkWinner(board);
				if (moveCount == 9 && winner == ' ')
				{
					//The Game is a Draw!
					isDraw = true;
				}

				// Switch to the other player
				if (currentPlayer == 'X')
				{
					currentPlayer = 'O';
				}
				else
				{
					currentPlayer = 'X';
				}
			}
		}
	}

}


int main() {
#ifndef NDEBUG
	TestCheckWinner();
	TestResetGame();
	//BenchmarkCheckWinner();
#endif
	// Initialize the library
	InitWindow(600, 600, "Mealer Interactive - Tic Tac Toe");
	SetTargetFPS(60);

	char board[3][3] = {
		{' ', ' ', ' '},
		{' ', ' ', ' '},
		{' ', ' ', ' '}
	};

	char currentPlayer = 'X'; 
	char winner = ' '; 
	int moveCount = 0;
	bool isDraw = false;


	// Main game loop
	while (!WindowShouldClose()) 
	{
		if (IsKeyPressed(KEY_R))
		{
			ResetGame(board, currentPlayer, winner, moveCount, isDraw);
		}
		HandleInput(board, currentPlayer, winner, moveCount, isDraw);

		// board array
		BeginDrawing();

		ClearBackground(RAYWHITE);
		DrawText("Tic-Tac-Toe", 180, 60, 32, DARKGRAY);

		DrawGameStatus(winner, currentPlayer, isDraw);
		DrawGrid(); 
		DrawBoardCells(board);

		//FPS Logic
		DrawFPS(10, 10);
		
		float frameTime = GetFrameTime() * 1000.0f;

		DrawText(TextFormat("Frame Time: %.2f ms", frameTime), 10, 30, 20, DARKGRAY);


		EndDrawing();
	}


	// Close the window and clean up
	CloseWindow();
	return 0;
}

