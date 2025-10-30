#include "pch.h"
#include "CppUnitTest.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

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

namespace MatrixRecursiveTest
{
	TEST_CLASS(MatrixRecursiveTest)
	{
	public:

		TEST_METHOD(Test_FindMinInRowRecursive)
		{
			int row[] = { 4, -2, 5, 0, -7, 1 };
			int cols = 6;
			int minVal = FindMinInRowRecursive(row, 0, cols, row[0]);
			Assert::AreEqual(-7, minVal);
		}

		TEST_METHOD(Test_SumOfMinInOddRowsRecursive)
		{
			const int rows = 4;
			const int cols = 3;
			int** M = new int* [rows];
			for (int i = 0; i < rows; i++)
				M[i] = new int[cols];

			// --- Заповнимо матрицю фіксованими значеннями ---
			// Рядки (0 і 2 — непарні за людською логікою, але індексація з 0 → 0, 2)
			// Отже, враховуються рядки 0 і 2
			int data[rows][cols] = {
				{ 5,  2,  7 },   // мінімум = 2
				{ 9, 10, 11 },   // пропускаємо
				{ -1,  3,  4 },  // мінімум = -1
				{ 8,  5,  6 }    // пропускаємо
			};

			for (int i = 0; i < rows; i++)
				for (int j = 0; j < cols; j++)
					M[i][j] = data[i][j];

			int sum = SumOfMinInOddRowsRecursive(M, 0, rows, cols);

			// Очікувана сума: 2 + (-1) = 1
			Assert::AreEqual(1, sum);

			for (int i = 0; i < rows; i++)
				delete[] M[i];
			delete[] M;
		}
	};
}
