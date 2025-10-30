#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

// --- Рекурсивна генерація матриці
void GenerateMatrixRecursive(int** M, int i, int j, int rows, int cols, int minVal, int maxVal) {
    if (i == rows) return;
    if (j == cols) {
        GenerateMatrixRecursive(M, i + 1, 0, rows, cols, minVal, maxVal);
        return;
    }
    M[i][j] = minVal + rand() % (maxVal - minVal + 1);
    GenerateMatrixRecursive(M, i, j + 1, rows, cols, minVal, maxVal);
}

// --- Рекурсивний вивід матриці
void PrintMatrixRecursive(int** M, int i, int j, int rows, int cols) {
    if (i == rows) return;
    if (j == cols) {
        cout << endl;
        PrintMatrixRecursive(M, i + 1, 0, rows, cols);
        return;
    }
    cout << setw(6) << M[i][j];
    PrintMatrixRecursive(M, i, j + 1, rows, cols);
}

// --- Мінімум у рядку (рекурсивно)
int FindMinInRowRecursive(int* row, int j, int cols, int currentMin) {
    if (j == cols) return currentMin;
    if (row[j] < currentMin)
        currentMin = row[j];
    return FindMinInRowRecursive(row, j + 1, cols, currentMin);
}

// --- Сума мінімумів у непарних рядках (рекурсивно)
int SumOfMinInOddRowsRecursive(int** M, int i, int rows, int cols) {
    if (i >= rows) return 0;
    int minVal = FindMinInRowRecursive(M[i], 0, cols, M[i][0]);
    return minVal + SumOfMinInOddRowsRecursive(M, i + 2, rows, cols);
}

// --- Основна програма
int main() {
    srand((unsigned)time(nullptr));

    int rows = 5, cols = 6;
    int minVal = -10, maxVal = 20;

    int** M = new int* [rows];
    for (int i = 0; i < rows; i++)
        M[i] = new int[cols];

    cout << "Початкова матриця:" << endl;
    GenerateMatrixRecursive(M, 0, 0, rows, cols, minVal, maxVal);
    PrintMatrixRecursive(M, 0, 0, rows, cols);

    int sum = SumOfMinInOddRowsRecursive(M, 0, rows, cols);
    cout << "\nСума мінімальних елементів у непарних рядках: " << sum << endl;

    for (int i = 0; i < rows; i++)
        delete[] M[i];
    delete[] M;

    return 0;
}
