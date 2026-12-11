#include<iostream>
#include<vector>
#include<queue>
#include<stack>
#include<chrono>

using namespace std;

const int ROWS = 9;
const int COLS = 9;
const int MINES = 10;

struct GameState
{
    vector<vector<char>> visibleBoard;
    int revealedCells;
};

void SaveGameState(stack<GameState>& undoStack, const vector<vector<char>>& visibleBoard, int revealedCells);

vector<vector<char>> CreateBoard();

void DisplayBoard(const vector<vector<char>> & board);

void PlaceMines(vector<vector<char>> & board);

vector<vector<int>> CalculateAdjacentMines(const vector<vector<char>> & board);

void RevealZeros(vector<vector<char>>& visibleBoard, const vector<vector<int>>& mineCount, int startRow, int startCol, int& revealedCells);
void RevealZerosDFS(vector<vector<char>>& visibleBoard, const vector<vector<int>>& mineCount, int startRow, int startCol, int& revealedCells);
void FlagCell(vector<vector<char>> & visibleBoard, int row, int col);
void UnflagCell(vector<vector<char>> & visibleBoard, int row, int col);
void BenchmarkCascade();