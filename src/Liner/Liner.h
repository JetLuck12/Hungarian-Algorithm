#include "LineMatrix.h"
#include <utility>  // для std::pair

class Liner {
    public:
        // Основной метод: заполняет линии матрицы, покрывая все нули
        static void fillMatrix(LineMatrix& lineMatrix);
        
        // Заполняет линии минимальным количеством линий (простой жадный алгоритм)
        static void fillMatrixGreedy(LineMatrix& lineMatrix);
        
        // Заполняет линии оптимальным образом (алгоритм максимального паросочетания)
        static void fillMatrixOptimal(LineMatrix& lineMatrix);
        
        // Проверяет, покрыты ли все нули в матрице текущими линиями
        static bool areAllZerosCovered(const LineMatrix& lineMatrix);
        
        // Подсчитывает количество непокрытых нулей
        static size_t countUncoveredZeros(const LineMatrix& lineMatrix);
        
        // Находит первый непокрытый ноль (возвращает {row, col} или {-1, -1} если нет)
        static std::pair<int, int> findUncoveredZero(const LineMatrix& lineMatrix);
        
        // Очищает все линии
        static void clearLines(LineMatrix& lineMatrix);
};