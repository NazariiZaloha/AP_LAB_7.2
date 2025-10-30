#include "pch.h"
#include "CppUnitTest.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;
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

namespace MatrixUnitTest
{
	TEST_CLASS(MatrixUnitTest)
	{
	public:

		// --- Тест функції FindMinInRow ---
		TEST_METHOD(Test_FindMinInRow)
		{
			int row1[] = { 5, 3, -7, 0, 8 };
			int row2[] = { 10, 10, 10 };
			int row3[] = { -2, -2, -2, -2 };
			int row4[] = { 9 }; // одиночний елемент

			Assert::AreEqual(-7, FindMinInRow(row1, 5));
			Assert::AreEqual(10, FindMinInRow(row2, 3));
			Assert::AreEqual(-2, FindMinInRow(row3, 4));
			Assert::AreEqual(9, FindMinInRow(row4, 1));
		}

		// --- Тест функції SumOfMinInOddRows ---
		TEST_METHOD(Test_SumOfMinInOddRows)
		{
			const int rows = 4, cols = 3;
			int** M = new int* [rows];
			for (int i = 0; i < rows; i++)
				M[i] = new int[cols];

			// Матриця:
			// [  5,  2,  9 ]   -> min = 2   (рядок 0)
			// [ -1,  3,  7 ]   -> min = -1  (рядок 1)
			// [  4, -5,  6 ]   -> min = -5  (рядок 2)
			// [  8,  9, 10 ]   -> min = 8   (рядок 3)
			int data[rows][cols] = {
				{ 5,  2,  9 },
				{ -1, 3,  7 },
				{ 4, -5,  6 },
				{ 8,  9, 10 }
			};

			for (int i = 0; i < rows; i++)
				for (int j = 0; j < cols; j++)
					M[i][j] = data[i][j];

			// Непарні рядки: 0, 2 → 2 + (-5) = -3
			int expectedSum = -3;
			int actualSum = SumOfMinInOddRows(M, rows, cols);

			Assert::AreEqual(expectedSum, actualSum);

			// Звільнення пам’яті
			for (int i = 0; i < rows; i++)
				delete[] M[i];
			delete[] M;
		}
	};
}
