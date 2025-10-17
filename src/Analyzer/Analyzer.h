#include "Matrix.h"

class Analyzer {
    public:
        // Проверка оптимальности матрицы (все строки и столбцы имеют хотя бы один ноль)
        static bool isOptimal(const Matrix& matrix);
        
        // Проверка, имеет ли строка хотя бы один ноль
        static bool hasZeroInRow(const Matrix& matrix, size_t row);
        
        // Проверка, имеет ли столбец хотя бы один ноль
        static bool hasZeroInColumn(const Matrix& matrix, size_t col);
        
        // Подсчёт нулей в строке
        static size_t countZerosInRow(const Matrix& matrix, size_t row);
        
        // Подсчёт нулей в столбце
        static size_t countZerosInColumn(const Matrix& matrix, size_t col);
        
        // Подсчёт общего количества нулей в матрице
        static size_t countTotalZeros(const Matrix& matrix);
        
        // Поиск минимального элемента в строке
        static int findMinInRow(const Matrix& matrix, size_t row);
        
        // Поиск минимального элемента в столбце
        static int findMinInColumn(const Matrix& matrix, size_t col);
        
        // Поиск минимального элемента во всей матрице
        static int findMinInMatrix(const Matrix& matrix);
        
        // Поиск максимального элемента в строке
        static int findMaxInRow(const Matrix& matrix, size_t row);
        
        // Поиск максимального элемента в столбце
        static int findMaxInColumn(const Matrix& matrix, size_t col);
        
        // Поиск максимального элемента во всей матрице
        static int findMaxInMatrix(const Matrix& matrix);
        
        // Проверка, все ли элементы матрицы неотрицательны
        static bool isNonNegative(const Matrix& matrix);
        
        // Проверка, является ли матрица нулевой
        static bool isZeroMatrix(const Matrix& matrix);
};