#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

// --- Функція генерації випадкових чисел у діапазоні [min, max]
int RandomInt(int min, int max) {
    return min + rand() % (max - min + 1);
}

// --- Генерація матриці
void GenerateMatrix(int** M, int rows, int cols, int minVal, int maxVal) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            M[i][j] = RandomInt(minVal, maxVal);
}

// --- Виведення матриці
void PrintMatrix(int** M, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << setw(6) << M[i][j];
        cout << endl;
    }
}

// --- Пошук мінімального елемента в рядку
int FindMinInRow(int* row, int cols) {
    int minVal = row[0];
    for (int j = 1; j < cols; j++)
        if (row[j] < minVal)
            minVal = row[j];
    return minVal;
}

// --- Обчислення суми мінімальних елементів у непарних рядках
int SumOfMinInOddRows(int** M, int rows, int cols) {
    int sum = 0;
    for (int i = 0; i < rows; i += 2)  // непарні рядки: 0, 2, 4, ...
        sum += FindMinInRow(M[i], cols);
    return sum;
}

// --- Основна програма
int main() {
    srand((unsigned)time(nullptr));

    int rows = 5, cols = 6;
    int minVal = -10, maxVal = 20;

    // Виділення пам’яті
    int** M = new int* [rows];
    for (int i = 0; i < rows; i++)
        M[i] = new int[cols];

    // Генерація та вивід матриці
    GenerateMatrix(M, rows, cols, minVal, maxVal);
    cout << "Початкова матриця:" << endl;
    PrintMatrix(M, rows, cols);

    // Обчислення суми мінімальних у непарних рядках
    int sum = SumOfMinInOddRows(M, rows, cols);
    cout << "\nСума мінімальних елементів у непарних рядках: " << sum << endl;

    // Звільнення пам’яті
    for (int i = 0; i < rows; i++)
        delete[] M[i];
    delete[] M;

    return 0;
}
