#include "Analyzer.h"

class Reducer {
    public:
        // Основной метод: редукция матрицы (вычитание минимума из строк и столбцов)
        static void reduce(Matrix& matrix);
        
        // Редукция только строк
        static void reduceRows(Matrix& matrix);
        
        // Редукция только столбцов
        static void reduceColumns(Matrix& matrix);
        
        // Редукция конкретной строки
        static void reduceRow(Matrix& matrix, size_t row);
        
        // Редукция конкретного столбца
        static void reduceColumn(Matrix& matrix, size_t col);
        
        // Проверка, редуцирована ли матрица (все строки и столбцы имеют хотя бы один ноль)
        static bool isReduced(const Matrix& matrix);
};
