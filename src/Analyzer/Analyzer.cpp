#include "Analyzer.h"
#include <cstddef>
#include <algorithm>
#include <limits>

// Проверка оптимальности матрицы
bool Analyzer::isOptimal(const Matrix& matrix) {
    size_t size = matrix.getSize();
    
    // Проверяем, что все строки имеют хотя бы один ноль
    for (size_t i = 0; i < size; i++) {
        if (!hasZeroInRow(matrix, i)) {
            return false;
        }
    }
    
    // Проверяем, что все столбцы имеют хотя бы один ноль
    for (size_t j = 0; j < size; j++) {
        if (!hasZeroInColumn(matrix, j)) {
            return false;
        }
    }
    
    return true;
}

// Проверка наличия нуля в строке
bool Analyzer::hasZeroInRow(const Matrix& matrix, size_t row) {
    std::vector<int> rowData = matrix.getRow(row);
    return std::find(rowData.begin(), rowData.end(), 0) != rowData.end();
}

// Проверка наличия нуля в столбце
bool Analyzer::hasZeroInColumn(const Matrix& matrix, size_t col) {
    std::vector<int> colData = matrix.getColumn(col);
    return std::find(colData.begin(), colData.end(), 0) != colData.end();
}

// Подсчёт нулей в строке
size_t Analyzer::countZerosInRow(const Matrix& matrix, size_t row) {
    std::vector<int> rowData = matrix.getRow(row);
    return std::count(rowData.begin(), rowData.end(), 0);
}

// Подсчёт нулей в столбце
size_t Analyzer::countZerosInColumn(const Matrix& matrix, size_t col) {
    std::vector<int> colData = matrix.getColumn(col);
    return std::count(colData.begin(), colData.end(), 0);
}

// Подсчёт общего количества нулей
size_t Analyzer::countTotalZeros(const Matrix& matrix) {
    size_t count = 0;
    size_t size = matrix.getSize();
    
    for (size_t i = 0; i < size; i++) {
        count += countZerosInRow(matrix, i);
    }
    
    return count;
}

// Поиск минимума в строке
int Analyzer::findMinInRow(const Matrix& matrix, size_t row) {
    std::vector<int> rowData = matrix.getRow(row);
    return *std::min_element(rowData.begin(), rowData.end());
}

// Поиск минимума в столбце
int Analyzer::findMinInColumn(const Matrix& matrix, size_t col) {
    std::vector<int> colData = matrix.getColumn(col);
    return *std::min_element(colData.begin(), colData.end());
}

// Поиск минимума во всей матрице
int Analyzer::findMinInMatrix(const Matrix& matrix) {
    int minVal = std::numeric_limits<int>::max();
    size_t size = matrix.getSize();
    
    for (size_t i = 0; i < size; i++) {
        int rowMin = findMinInRow(matrix, i);
        if (rowMin < minVal) {
            minVal = rowMin;
        }
    }
    
    return minVal;
}

// Поиск максимума в строке
int Analyzer::findMaxInRow(const Matrix& matrix, size_t row) {
    std::vector<int> rowData = matrix.getRow(row);
    return *std::max_element(rowData.begin(), rowData.end());
}

// Поиск максимума в столбце
int Analyzer::findMaxInColumn(const Matrix& matrix, size_t col) {
    std::vector<int> colData = matrix.getColumn(col);
    return *std::max_element(colData.begin(), colData.end());
}

// Поиск максимума во всей матрице
int Analyzer::findMaxInMatrix(const Matrix& matrix) {
    int maxVal = std::numeric_limits<int>::min();
    size_t size = matrix.getSize();
    
    for (size_t i = 0; i < size; i++) {
        int rowMax = findMaxInRow(matrix, i);
        if (rowMax > maxVal) {
            maxVal = rowMax;
        }
    }
    
    return maxVal;
}

// Проверка неотрицательности
bool Analyzer::isNonNegative(const Matrix& matrix) {
    return findMinInMatrix(matrix) >= 0;
}

// Проверка, является ли матрица нулевой
bool Analyzer::isZeroMatrix(const Matrix& matrix) {
    return findMaxInMatrix(matrix) == 0;
}