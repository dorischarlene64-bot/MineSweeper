#include<iostream>

#include"minesweeper.h"

using namespace std;


vector<vector<char>> CreateBoard()
{
    vector<vector<char>> board(ROWS, vector<char>(COLS,'.'));
    return board;
}

void DisplayBoard(const vector<vector<char>> & board)
{
    cout << "   ";
    for(int i = 0; i < COLS; i++)
    {
        cout << i << " ";
    }
    cout << endl;
    cout << "   -----------------" << endl;
    for(int row = 0; row < ROWS; row++)
    {
        cout << row << " ";
        cout << "|";
        for(int col = 0; col < COLS; col++)
        {
            cout << board[row][col] << " ";
        }
        cout << endl;
    }
}

void RevealZeros(vector<vector<char>> & visibleBoard, const vector<vector<int>> & mineCount, int startRow, int startCol, int & revealedCells)
{
    queue<pair<int, int>> q;
    q.push({startRow, startCol});

    while(!q.empty())
    {
        int row = q.front().first;
        int col = q.front().second;
        q.pop();

        if(visibleBoard[row][col] == '#')
        {
            if(mineCount[row][col] == 0)
            {
                visibleBoard[row][col] = '.';
            }
            else
            {
                visibleBoard[row][col] =
                    '0' + mineCount[row][col];
            }

            revealedCells++;
        }
        for(int di = -1; di <= 1; di++)
        {
            for(int dj = -1; dj <= 1; dj++)
            {
                int newRow = row + di;
                int newCol = col + dj;

                if(newRow >= 0 && newRow < ROWS && newCol >= 0 && newCol < COLS)
                {
                    if(visibleBoard[newRow][newCol] == '#')
                    {
                        if(mineCount[newRow][newCol] == 0)
                        {
                            visibleBoard[newRow][newCol] = '.';

                            revealedCells++;

                            q.push({newRow, newCol});
                        }
                        else
                        {
                            visibleBoard[newRow][newCol] =
                                '0' + mineCount[newRow][newCol];

                            revealedCells++;
                        }
                    }
                }
            }
        }
    }
}
void RevealZerosDFS(
    vector<vector<char>>& visibleBoard,
    const vector<vector<int>>& mineCount,
    int startRow,
    int startCol,
    int& revealedCells
)
{
    stack<pair<int, int>> s;

    s.push({startRow, startCol});

    while(!s.empty())
    {
        int row = s.top().first;
        int col = s.top().second;

        s.pop();

        if(visibleBoard[row][col] == '#')
        {
            if(mineCount[row][col] == 0)
            {
                visibleBoard[row][col] = '.';
            }
            else
            {
                visibleBoard[row][col] =
                    '0' + mineCount[row][col];
            }

            revealedCells++;
        }

        for(int di = -1; di <= 1; di++)
        {
            for(int dj = -1; dj <= 1; dj++)
            {
                int newRow = row + di;
                int newCol = col + dj;

                if(
                    newRow >= 0 &&
                    newRow < ROWS &&
                    newCol >= 0 &&
                    newCol < COLS
                )
                {
                    if(visibleBoard[newRow][newCol] == '#')
                    {
                        if(mineCount[newRow][newCol] == 0)
                        {
                            visibleBoard[newRow][newCol] = '.';

                            revealedCells++;

                            s.push({newRow, newCol});
                        }
                        else
                        {
                            visibleBoard[newRow][newCol] =
                                '0' + mineCount[newRow][newCol];

                            revealedCells++;
                        }
                    }
                }
            }
        }
    }
}
void FlagCell(vector<vector<char>> & visibleBoard, int row, int col)
{
    if(visibleBoard[row][col] == '#')
    {
        visibleBoard[row][col] = 'F';
        cout << "Cell flagged!" << endl;
    }
    else if(visibleBoard[row][col] == 'F')
    {
        cout << "Cell is already flagged!" << endl;
    }
    else
    {
        cout << "You cannot flag a revealed cell!" << endl;
    }
}
void UnflagCell(vector<vector<char>> & visibleBoard, int row, int col)
{
    if(visibleBoard[row][col] == 'F')
    {
        visibleBoard[row][col] = '#';
        cout << "Cell unflagged!" << endl;
    }
    else
    {
        cout << "This cell is not flagged!" << endl;
    }
}
void SaveGameState(stack<GameState>& undoStack, const vector<vector<char>>& visibleBoard, int revealedCells, int lives)
{
    GameState state;

    state.visibleBoard = visibleBoard;
    state.revealedCells = revealedCells;
    state.lives = lives;

    undoStack.push(state);
}
void BenchmarkCascade()
{
    const int TESTS = 10000;

    long long totalBFSTime = 0;
    long long totalDFSTime = 0;

    int bfsRevealed = 0;
    int dfsRevealed = 0;

    for(int test = 0; test < TESTS; test++)
    {
        vector<vector<int>> testMineCount(ROWS, vector<int>(COLS, 0));

        vector<vector<char>> bfsBoard(ROWS, vector<char>(COLS, '#'));

        vector<vector<char>> dfsBoard(ROWS, vector<char>(COLS, '#'));

        int currentBFSRevealed = 0;
        int currentDFSRevealed = 0;

        auto bfsStart = chrono::high_resolution_clock::now();

        RevealZeros(bfsBoard, testMineCount, 0, 0, currentBFSRevealed);

        auto bfsEnd = chrono::high_resolution_clock::now();

        auto dfsStart = chrono::high_resolution_clock::now();

        RevealZerosDFS(dfsBoard, testMineCount, 0, 0, currentDFSRevealed);

        auto dfsEnd = chrono::high_resolution_clock::now();

        totalBFSTime += chrono::duration_cast<chrono::microseconds>(bfsEnd - bfsStart).count();

        totalDFSTime += chrono::duration_cast<chrono::microseconds>(dfsEnd - dfsStart).count();

        bfsRevealed = currentBFSRevealed;
        dfsRevealed = currentDFSRevealed;
    }

    double averageBFSTime = static_cast<double>(totalBFSTime) / TESTS;

    double averageDFSTime = static_cast<double>(totalDFSTime) / TESTS;

    cout << endl;
    cout << "===== CASCADE BENCHMARK =====" << endl;

    cout << "Tests performed: " << TESTS << endl;

    cout << "Average BFS / Queue time: " << averageBFSTime << " microseconds" << endl;

    cout << "Average DFS / Stack time: " << averageDFSTime << " microseconds" << endl;

    cout << "BFS cells revealed: " << bfsRevealed << endl;

    cout << "DFS cells revealed: " << dfsRevealed << endl;
}