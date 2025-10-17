#include "Reducer.h"

#include <cstddef>
#include <algorithm>

// Основной метод: полная редукция матрицы
void Reducer::reduce(Matrix& matrix) {
    reduceRows(matrix);
    reduceColumns(matrix);
}

// Редукция всех строк
void Reducer::reduceRows(Matrix& matrix) {
    size_t size = matrix.getSize();
    
    for (size_t i = 0; i < size; i++) {
        reduceRow(matrix, i);
    }
}

// Редукция всех столбцов
void Reducer::reduceColumns(Matrix& matrix) {
    size_t size = matrix.getSize();
    
    for (size_t j = 0; j < size; j++) {
        reduceColumn(matrix, j);
    }
}

// Редукция конкретной строки
void Reducer::reduceRow(Matrix& matrix, size_t row) {
    // Используем новый метод Analyzer для поиска минимума
    int minValue = Analyzer::findMinInRow(matrix, row);
    
    // Вычитаем минимум из всех элементов строки
    size_t size = matrix.getSize();
    for (size_t j = 0; j < size; j++) {
        matrix.addToIndex(row, j, -minValue);
    }
}

// Редукция конкретного столбца
void Reducer::reduceColumn(Matrix& matrix, size_t col) {
    // Используем новый метод Analyzer для поиска минимума
    int minValue = Analyzer::findMinInColumn(matrix, col);
    
    // Вычитаем минимум из всех элементов столбца
    size_t size = matrix.getSize();
    for (size_t i = 0; i < size; i++) {
        matrix.addToIndex(i, col, -minValue);
    }
}

// Проверка редуцированности матрицы
bool Reducer::isReduced(const Matrix& matrix) {
    // Матрица редуцирована, если каждая строка и каждый столбец содержат хотя бы один ноль
    // Это эквивалентно проверке оптимальности из Analyzer
    return Analyzer::isOptimal(matrix);
}