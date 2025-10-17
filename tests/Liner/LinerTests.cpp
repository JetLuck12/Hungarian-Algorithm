#include <gtest/gtest.h>
#include "Liner.h"
#include <vector>

// Тесты fillMatrix
TEST(LinerTest, fillMatrixBasic) {
    std::vector<std::vector<int>> data{
        {0, 1, 2},
        {3, 0, 4},
        {5, 6, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    Liner::fillMatrix(lm);
    
    // Проверяем, что все нули покрыты
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
    EXPECT_EQ(Liner::countUncoveredZeros(lm), 0);
}

TEST(LinerTest, fillMatrixAllZeros) {
    std::vector<std::vector<int>> data{
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    Liner::fillMatrix(lm);
    
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
}

TEST(LinerTest, fillMatrixNoZeros) {
    std::vector<std::vector<int>> data{
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    Liner::fillMatrix(lm);
    
    // Не должно быть помеченных линий
    EXPECT_EQ(lm.countMarkedRows(), 0);
    EXPECT_EQ(lm.countMarkedColumns(), 0);
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));  // Нет нулей для покрытия
}

TEST(LinerTest, fillMatrixSingleZero) {
    std::vector<std::vector<int>> data{
        {1, 2},
        {3, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    Liner::fillMatrix(lm);
    
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
    // Должна быть помечена либо строка 1, либо столбец 1
    EXPECT_TRUE(lm.isRowMarked(1) || lm.isColumnMarked(1));
}

// Тесты fillMatrixGreedy
TEST(LinerTest, fillMatrixGreedyBasic) {
    std::vector<std::vector<int>> data{
        {0, 1, 0},
        {0, 0, 1},
        {1, 0, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    Liner::fillMatrixGreedy(lm);
    
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
}

TEST(LinerTest, fillMatrixGreedyOptimal) {
    std::vector<std::vector<int>> data{
        {0, 0, 1},
        {0, 1, 0},
        {1, 0, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    Liner::fillMatrixGreedy(lm);
    
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
    // Жадный алгоритм должен найти разумное решение
    EXPECT_LE(lm.countTotalMarkedLines(), 3);
}

TEST(LinerTest, fillMatrixGreedyClearsExisting) {
    std::vector<std::vector<int>> data{
        {0, 1},
        {1, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    // Предварительно помечаем все линии
    lm.markAllRows();
    lm.markAllColumns();
    EXPECT_EQ(lm.countTotalMarkedLines(), 4);
    
    // fillMatrixGreedy должен очистить и заново пометить
    Liner::fillMatrixGreedy(lm);
    
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
    EXPECT_LT(lm.countTotalMarkedLines(), 4);  // Должно быть меньше линий
}

// Тесты fillMatrixOptimal
TEST(LinerTest, fillMatrixOptimalBasic) {
    std::vector<std::vector<int>> data{
        {0, 1, 2},
        {3, 0, 4},
        {5, 6, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    Liner::fillMatrixOptimal(lm);
    
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
}

// Тесты areAllZerosCovered
TEST(LinerTest, areAllZerosCoveredTrue) {
    std::vector<std::vector<int>> data{
        {0, 1, 2},
        {3, 0, 4},
        {5, 6, 7}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    // Помечаем первую строку и второй столбец - покрывают все нули
    lm.markRow(0);
    lm.markColumn(1);
    
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
}

TEST(LinerTest, areAllZerosCoveredFalse) {
    std::vector<std::vector<int>> data{
        {0, 1, 2},
        {3, 0, 4},
        {5, 6, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    // Помечаем только первую строку - не покрывает все нули
    lm.markRow(0);
    
    EXPECT_FALSE(Liner::areAllZerosCovered(lm));
}

TEST(LinerTest, areAllZerosCoveredNoZeros) {
    std::vector<std::vector<int>> data{
        {1, 2},
        {3, 4}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    // Нет нулей - все покрыты тривиально
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
}

TEST(LinerTest, areAllZerosCoveredAllZeros) {
    std::vector<std::vector<int>> data{
        {0, 0},
        {0, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    // Без помеченных линий нули не покрыты
    EXPECT_FALSE(Liner::areAllZerosCovered(lm));
    
    // Помечаем одну строку - должны покрыть все нули в этой строке
    lm.markRow(0);
    // Но остаётся непокрытый ноль в (1,0) и (1,1)
    EXPECT_FALSE(Liner::areAllZerosCovered(lm));
    
    // Помечаем вторую строку
    lm.markRow(1);
    // Теперь все покрыты
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
}

// Тесты countUncoveredZeros
TEST(LinerTest, countUncoveredZerosNone) {
    std::vector<std::vector<int>> data{
        {0, 1},
        {2, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    lm.markRow(0);
    lm.markColumn(1);
    
    EXPECT_EQ(Liner::countUncoveredZeros(lm), 0);
}

TEST(LinerTest, countUncoveredZerosSome) {
    std::vector<std::vector<int>> data{
        {0, 0, 1},
        {0, 1, 0},
        {1, 0, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    // Помечаем первую строку
    lm.markRow(0);
    
    // Остаются непокрытыми: (1,0), (1,3), (2,1), (2,2)
    size_t uncovered = Liner::countUncoveredZeros(lm);
    EXPECT_EQ(uncovered, 4);
}

TEST(LinerTest, countUncoveredZerosAll) {
    std::vector<std::vector<int>> data{
        {0, 0},
        {0, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    EXPECT_EQ(Liner::countUncoveredZeros(lm), 4);
}

// Тесты findUncoveredZero
TEST(LinerTest, findUncoveredZeroExists) {
    std::vector<std::vector<int>> data{
        {1, 0, 1},
        {1, 1, 0},
        {0, 1, 1}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    auto [row, col] = Liner::findUncoveredZero(lm);
    
    EXPECT_GE(row, 0);
    EXPECT_GE(col, 0);
    EXPECT_EQ(matrix.get(row, col), 0);
}

TEST(LinerTest, findUncoveredZeroNone) {
    std::vector<std::vector<int>> data{
        {0, 1},
        {1, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    // Покрываем все нули
    lm.markRow(0);
    lm.markColumn(1);
    
    auto [row, col] = Liner::findUncoveredZero(lm);
    
    EXPECT_EQ(row, -1);
    EXPECT_EQ(col, -1);
}

TEST(LinerTest, findUncoveredZeroFirstOne) {
    std::vector<std::vector<int>> data{
        {1, 1, 0},
        {1, 0, 1},
        {0, 1, 1}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    auto [row, col] = Liner::findUncoveredZero(lm);
    
    // Должен вернуть (0, 2) - первый ноль при обходе слева направо, сверху вниз
    EXPECT_EQ(row, 0);
    EXPECT_EQ(col, 2);
}

TEST(LinerTest, findUncoveredZeroWithPartialCoverage) {
    std::vector<std::vector<int>> data{
        {0, 0, 1},
        {0, 1, 0},
        {1, 0, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    // Помечаем первую строку
    lm.markRow(0);
    
    auto [row, col] = Liner::findUncoveredZero(lm);
    
    // Первый непокрытый ноль должен быть (1, 0)
    EXPECT_EQ(row, 1);
    EXPECT_EQ(col, 0);
}

// Тесты clearLines
TEST(LinerTest, clearLines) {
    std::vector<std::vector<int>> data{
        {0, 1},
        {1, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    // Помечаем все линии
    lm.markAllRows();
    lm.markAllColumns();
    
    EXPECT_EQ(lm.countTotalMarkedLines(), 4);
    
    Liner::clearLines(lm);
    
    EXPECT_EQ(lm.countMarkedRows(), 0);
    EXPECT_EQ(lm.countMarkedColumns(), 0);
    EXPECT_EQ(lm.countTotalMarkedLines(), 0);
}

// Комбинированные тесты
TEST(LinerTest, fullWorkflow) {
    std::vector<std::vector<int>> data{
        {0, 2, 0},
        {1, 0, 3},
        {0, 4, 0}
    };
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    // Изначально все нули не покрыты
    EXPECT_FALSE(Liner::areAllZerosCovered(lm));
    EXPECT_GT(Liner::countUncoveredZeros(lm), 0);
    
    // Заполняем линии
    Liner::fillMatrixGreedy(lm);
    
    // Теперь все нули должны быть покрыты
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
    EXPECT_EQ(Liner::countUncoveredZeros(lm), 0);
    
    // Очищаем линии
    Liner::clearLines(lm);
    
    // Снова есть непокрытые нули
    EXPECT_FALSE(Liner::areAllZerosCovered(lm));
    EXPECT_GT(Liner::countUncoveredZeros(lm), 0);
}

// Граничные случаи
TEST(LinerTest, singleElementMatrixWithZero) {
    std::vector<std::vector<int>> data{{0}};
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    Liner::fillMatrix(lm);
    
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
    EXPECT_TRUE(lm.isRowMarked(0) || lm.isColumnMarked(0));
}

TEST(LinerTest, singleElementMatrixNoZero) {
    std::vector<std::vector<int>> data{{5}};
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    Liner::fillMatrix(lm);
    
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
    EXPECT_EQ(lm.countTotalMarkedLines(), 0);
}

TEST(LinerTest, largeMatrixWithDiagonalZeros) {
    Matrix matrix(5);
    // Устанавливаем нули по диагонали
    for (int i = 0; i < 5; i++) {
        matrix.set(i, i, 0);
        for (int j = 0; j < 5; j++) {
            if (i != j) {
                matrix.set(i, j, i * 5 + j + 1);
            }
        }
    }
    
    LineMatrix lm(matrix);
    Liner::fillMatrixGreedy(lm);
    
    EXPECT_TRUE(Liner::areAllZerosCovered(lm));
    // Для 5 нулей по диагонали нужно минимум 5 линий (или меньше при оптимальном алгоритме)
    EXPECT_LE(lm.countTotalMarkedLines(), 5);
}

// Тесты на эффективность алгоритма
TEST(LinerTest, greedyVsSimpleComparison) {
    std::vector<std::vector<int>> data{
        {0, 0, 1, 1},
        {0, 0, 1, 1},
        {1, 1, 0, 0},
        {1, 1, 0, 0}
    };
    Matrix matrix(data);
    
    LineMatrix lm1(matrix);
    Liner::fillMatrix(lm1);
    size_t simple_lines = lm1.countTotalMarkedLines();
    
    LineMatrix lm2(matrix);
    Liner::fillMatrixGreedy(lm2);
    size_t greedy_lines = lm2.countTotalMarkedLines();
    
    // Оба должны покрыть все нули
    EXPECT_TRUE(Liner::areAllZerosCovered(lm1));
    EXPECT_TRUE(Liner::areAllZerosCovered(lm2));
    
    // Жадный алгоритм должен использовать не больше линий
    EXPECT_LE(greedy_lines, simple_lines);
}

