#include <iostream>
#include <ctime>
#include "minesweeper.h"

using namespace std;

int main()
{
    srand(time(0));

    int row;
    int col;
    int revealedCells = 0;
    char command;
    int lives = 3;

    stack<GameState> undoStack;
    int undoCount = 0;

    vector<vector<char>> board = CreateBoard();

    PlaceMines(board);

    vector<vector<int>> mineCount = CalculateAdjacentMines(board);

    vector<vector<char>> visibleBoard(ROWS, vector<char>(COLS, '#'));

    while(true)
    {
        DisplayBoard(visibleBoard);

        cout << "Lives: " << lives << "/3" << endl;

        cout << endl;
        cout << "Commands:" << endl;
        cout << "r row col - Reveal a cell" << endl;
        cout << "f row col - Flag / Unflag a cell" << endl;
        cout << "u         - Undo last action" << endl;
        cout << "b         - Benchmark Cascade" << endl;
        cout << "q         - Quit" << endl;

        cout << endl;
        cout << "Enter command: ";
        cin >> command;
        
        if(command == 'r')
        {
            cin >> row >> col;

            if(row < 0 || row >= ROWS ||
               col < 0 || col >= COLS)
            {
                cout << "Invalid input. Please enter a row and column between 0 and 8." << endl;
                continue;
            }

            if(visibleBoard[row][col] == 'F')
            {
                cout << "This cell is flagged. Unflag it first!" << endl;
                continue;
            }

            if(visibleBoard[row][col] != '#')
            {
                cout << "This cell is already revealed!" << endl;
                system("pause");
                continue;
            }
            if(board[row][col] == '*')
            {
                SaveGameState(
                    undoStack,
                    visibleBoard,
                    revealedCells,
                    lives
                );

                lives--;

                cout << "BOOM! You hit a mine!" << endl;
                cout << "Lives remaining: "
                     << lives << "/3" << endl;

                if(lives == 0)
                {
                    cout << "GAME OVER!" << endl;
                    break;
                }

                continue;
            }
            SaveGameState(
                undoStack,
                visibleBoard,
                revealedCells,
                lives
            );
            if(mineCount[row][col] == 0)
            {
                RevealZeros(
                    visibleBoard,
                    mineCount,
                    row,
                    col,
                    revealedCells
                );
            }
            else
            {
                visibleBoard[row][col] =
                    '0' + mineCount[row][col];

                revealedCells++;
            }
            if(revealedCells == (ROWS * COLS) - MINES)
            {
                cout << "HOORAY!! YOU WON!" << endl;
                break;
            }
        }
        else if(command == 'f')
        {
            cin >> row >> col;

            if(row < 0 || row >= ROWS || col < 0 || col >= COLS)
            {
                cout << "Invalid input. Please enter a row and column between 0 and 8." << endl;
                continue;
            }

            if(visibleBoard[row][col] == '#' || visibleBoard[row][col] == 'F')
            {
                SaveGameState(undoStack, visibleBoard, revealedCells, lives);
            }

            FlagCell(visibleBoard, row, col);
        }
        else if(command == 'u')
        {
            if(undoStack.empty())
            {
                cout << "Nothing to undo!" << endl;
                continue;
            }

            if(undoCount >= 3)
            {
                cout << "You have already used all 3 undos!" << endl;
                continue;
            }

            GameState previousState = undoStack.top();

            undoStack.pop();

            visibleBoard = previousState.visibleBoard;

            revealedCells = previousState.revealedCells;

            lives = previousState.lives;

            undoCount++;

            cout << "Undo successful!" << endl;

            cout << "Undos used: " << undoCount << "/3" << endl;
        }
        else if(command == 'b')
        {
            BenchmarkCascade();
        }
        else if(command == 'q')
        {
            cout << "Thanks for playing!" << endl;

            break;
        }
        else
        {
            cout << "Invalid command!" << endl;
        }
    }

    return 0;
}