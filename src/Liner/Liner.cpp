#include "Liner.h"

// Основной метод: простое заполнение линий, покрывающих все нули
void Liner::fillMatrix(LineMatrix& lineMatrix) {
    const Matrix& matrix = lineMatrix.getMatrix();
    size_t size = matrix.getSize();
    
    // Проходим по всем элементам матрицы
    for (size_t i = 0; i < size; i++) {
        // Если строка уже помечена, пропускаем
        if (lineMatrix.isRowMarked(i)) {
            continue;
        }
        
        for (size_t j = 0; j < size; j++) {  // ИСПРАВЛЕН БАГ: было i < size
            // Если столбец уже помечен, пропускаем
            if (lineMatrix.isColumnMarked(j)) {
                continue;
            }
            
            // Если нашли ноль, помечаем строку и столбец
            if (matrix.get(i, j) == 0) {
                lineMatrix.markRow(i);
                lineMatrix.markColumn(j);
                break;  // Переходим к следующей строке
            }
        }
    }
}

// Жадный алгоритм: покрываем линиями с максимальным количеством нулей
void Liner::fillMatrixGreedy(LineMatrix& lineMatrix) {
    const Matrix& matrix = lineMatrix.getMatrix();
    size_t size = matrix.getSize();
    
    // Очищаем текущие линии
    lineMatrix.clearAllMarks();
    
    while (!areAllZerosCovered(lineMatrix)) {
        int maxZeros = -1;
        int bestIndex = -1;
        bool isRow = true;
        
        // Ищем строку с максимальным количеством непокрытых нулей
        for (size_t i = 0; i < size; i++) {
            if (lineMatrix.isRowMarked(i)) continue;
            
            int zeros = 0;
            for (size_t j = 0; j < size; j++) {
                if (!lineMatrix.isColumnMarked(j) && matrix.get(i, j) == 0) {
                    zeros++;
                }
            }
            
            if (zeros > maxZeros) {
                maxZeros = zeros;
                bestIndex = i;
                isRow = true;
            }
        }
        
        // Ищем столбец с максимальным количеством непокрытых нулей
        for (size_t j = 0; j < size; j++) {
            if (lineMatrix.isColumnMarked(j)) continue;
            
            int zeros = 0;
            for (size_t i = 0; i < size; i++) {
                if (!lineMatrix.isRowMarked(i) && matrix.get(i, j) == 0) {
                    zeros++;
                }
            }
            
            if (zeros > maxZeros) {
                maxZeros = zeros;
                bestIndex = j;
                isRow = false;
            }
        }
        
        // Если не нашли нулей, выходим
        if (maxZeros <= 0) break;
        
        // Помечаем лучшую линию
        if (isRow) {
            lineMatrix.markRow(bestIndex);
        } else {
            lineMatrix.markColumn(bestIndex);
        }
    }
}

// Оптимальное заполнение (упрощённая версия для начала)
void Liner::fillMatrixOptimal(LineMatrix& lineMatrix) {
    // Для простоты используем жадный алгоритм
    // В полной реализации здесь должен быть алгоритм максимального паросочетания
    fillMatrixGreedy(lineMatrix);
}

// Проверка покрытия всех нулей
bool Liner::areAllZerosCovered(const LineMatrix& lineMatrix) {
    const Matrix& matrix = lineMatrix.getMatrix();
    size_t size = matrix.getSize();
    
    for (size_t i = 0; i < size; i++) {
        for (size_t j = 0; j < size; j++) {
            if (matrix.get(i, j) == 0) {
                // Ноль покрыт, если помечена его строка или столбец
                if (!lineMatrix.isRowMarked(i) && !lineMatrix.isColumnMarked(j)) {
                    return false;  // Нашли непокрытый ноль
                }
            }
        }
    }
    
    return true;  // Все нули покрыты
}

// Подсчёт непокрытых нулей
size_t Liner::countUncoveredZeros(const LineMatrix& lineMatrix) {
    const Matrix& matrix = lineMatrix.getMatrix();
    size_t size = matrix.getSize();
    size_t count = 0;
    
    for (size_t i = 0; i < size; i++) {
        for (size_t j = 0; j < size; j++) {
            if (matrix.get(i, j) == 0) {
                // Ноль не покрыт, если не помечены ни строка, ни столбец
                if (!lineMatrix.isRowMarked(i) && !lineMatrix.isColumnMarked(j)) {
                    count++;
                }
            }
        }
    }
    
    return count;
}

// Поиск первого непокрытого нуля
std::pair<int, int> Liner::findUncoveredZero(const LineMatrix& lineMatrix) {
    const Matrix& matrix = lineMatrix.getMatrix();
    size_t size = matrix.getSize();
    
    for (size_t i = 0; i < size; i++) {
        for (size_t j = 0; j < size; j++) {
            if (matrix.get(i, j) == 0) {
                // Ноль не покрыт, если не помечены ни строка, ни столбец
                if (!lineMatrix.isRowMarked(i) && !lineMatrix.isColumnMarked(j)) {
                    return {static_cast<int>(i), static_cast<int>(j)};
                }
            }
        }
    }
    
    return {-1, -1};  // Нет непокрытых нулей
}

// Очистка всех линий
void Liner::clearLines(LineMatrix& lineMatrix) {
    lineMatrix.clearAllMarks();
}