#include <iostream>
#include <ctime>
#include"minesweeper.h"
using namespace std;

int main()
{
    srand(time(0));
    int row;
    int col;
    int revealedCells = 0;
    int choice;
    stack<GameState> undoStack;
    int undoCount = 0;
    vector<vector<char>> board = CreateBoard();
    PlaceMines(board);
    vector<vector<int>> mineCount = CalculateAdjacentMines(board);
    vector<vector<char>> visibleBoard(ROWS, vector<char>(COLS,'#'));
    while(true)
    {
        DisplayBoard(visibleBoard);
        cout << "1. Reveal" << endl;
        cout << "2. Flag" << endl;
        cout << "3. Unflag" << endl;
        cout << "4. Undo" << endl;
        cout << "5. Benchmark Cascade" << endl;
        cout << "6. Quit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        if(choice == 1)
        {
           cout << "Enter row: ";
           cin >> row;
           cout << "Enter col: ";
           cin >> col;
           if(row < 0 || row >= ROWS || col < 0 || col >= COLS)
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
               cout << "BOOOOM! You are dead!" << endl;
               break;
           }

            SaveGameState(undoStack, visibleBoard, revealedCells);

            if(mineCount[row][col] == 0)
            {
                RevealZeros(visibleBoard, mineCount, row, col, revealedCells);
            }
            else
            {
                visibleBoard[row][col] = '0' + mineCount[row][col];
                revealedCells++;
            }
            if(revealedCells == (ROWS * COLS) - MINES)
            {
                cout << "HOORAY!! YOU WON!" << endl;
                break;
            }
            }

        else if(choice == 2)
        {
           cout << "Enter row: ";
            cin >> row;

            cout << "Enter col: ";
            cin >> col;

            if(row < 0 || row >= ROWS || col < 0 || col >= COLS)
            {
                cout << "Invalid input. Please enter a row and column between 0 and 8." << endl;
                continue;
            }

            if(visibleBoard[row][col] == '#' || visibleBoard[row][col] == 'F')
            {
                SaveGameState(undoStack, visibleBoard, revealedCells);
            }

            FlagCell(visibleBoard, row, col);
        }
        else if(choice == 3)
        {
           cout << "Enter row: ";
            cin >> row;

            cout << "Enter col: ";
            cin >> col;

            if(row < 0 || row >= ROWS || col < 0 || col >= COLS)
            {
                cout << "Invalid input. Please enter a row and column between 0 and 8." << endl;
                continue;
            }

            if(visibleBoard[row][col] == 'F')
            {
                SaveGameState(undoStack, visibleBoard, revealedCells);
            }

            UnflagCell(visibleBoard, row, col);
        }

        else if(choice == 4)
        {
            if(undoStack.empty())
            {
                cout << "Nothing to undo!" << endl;

                system("pause");

                continue;
            }

            if(undoCount >= 3)
            {
                cout << "You have already used all 3 undos!" << endl;

                system("pause");

                continue;
            }


            GameState previousState = undoStack.top();
            undoStack.pop();
            visibleBoard = previousState.visibleBoard;
            revealedCells = previousState.revealedCells;
            undoCount++;
            cout << "Undo successful!" << endl;
            cout << "Undos used: " << undoCount << "/3" << endl;
        }
        else if(choice == 5)
        {
            BenchmarkCascade();
        }
        else if(choice == 6)
        {
            cout << "Thanks for playing!" << endl;

            break;
        }
        else
        {
            cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}