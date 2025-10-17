#include <gtest/gtest.h>
#include "Reducer.h"
#include <vector>

// Тесты reduce (полная редукция)
TEST(ReducerTest, ReduceBasic) {
    std::vector<std::vector<int>> data{
        {5, 9, 7},
        {4, 8, 6},
        {6, 10, 8}
    };
    Matrix matrix(data);
    
    Reducer::reduce(matrix);
    
    // После редукции каждая строка и столбец должны иметь хотя бы один ноль
    EXPECT_TRUE(Reducer::isReduced(matrix));
    EXPECT_TRUE(Analyzer::isOptimal(matrix));
}

TEST(ReducerTest, ReduceAlreadyReduced) {
    std::vector<std::vector<int>> data{
        {0, 1, 2},
        {1, 0, 1},
        {2, 1, 0}
    };
    Matrix matrix(data);
    
    Reducer::reduce(matrix);
    
    EXPECT_TRUE(Reducer::isReduced(matrix));
}

TEST(ReducerTest, ReduceWithNegatives) {
    std::vector<std::vector<int>> data{
        {-5, -2, -8},
        {-3, -1, -6},
        {-7, -4, -9}
    };
    Matrix matrix(data);
    
    Reducer::reduce(matrix);
    
    EXPECT_TRUE(Reducer::isReduced(matrix));
    // После редукции все элементы должны быть неотрицательными
    EXPECT_TRUE(Analyzer::isNonNegative(matrix));
}

TEST(ReducerTest, ReduceIdentityPattern) {
    std::vector<std::vector<int>> data{
        {10, 20, 30},
        {20, 30, 40},
        {30, 40, 50}
    };
    Matrix matrix(data);
    
    Reducer::reduce(matrix);
    
    EXPECT_TRUE(Reducer::isReduced(matrix));
    // Проверяем, что есть нули
    EXPECT_GT(Analyzer::countTotalZeros(matrix), 0);
}

// Тесты reduceRows
TEST(ReducerTest, ReduceRowsBasic) {
    std::vector<std::vector<int>> data{
        {5, 9, 7},
        {4, 8, 6},
        {6, 10, 8}
    };
    Matrix matrix(data);
    
    Reducer::reduceRows(matrix);
    
    // Каждая строка должна иметь хотя бы один ноль
    for (size_t i = 0; i < matrix.getSize(); i++) {
        EXPECT_TRUE(Analyzer::hasZeroInRow(matrix, i));
    }
}

TEST(ReducerTest, ReduceRowsPreservesColumns) {
    std::vector<std::vector<int>> data{
        {10, 20, 30},
        {15, 25, 35},
        {20, 30, 40}
    };
    Matrix matrix(data);
    
    // Запоминаем минимумы в столбцах до редукции
    std::vector<int> colMinsBefore;
    for (size_t j = 0; j < matrix.getSize(); j++) {
        colMinsBefore.push_back(Analyzer::findMinInColumn(matrix, j));
    }
    
    Reducer::reduceRows(matrix);
    
    // Минимумы в столбцах должны измениться одинаково
    for (size_t j = 0; j < matrix.getSize(); j++) {
        int diff = colMinsBefore[j] - Analyzer::findMinInColumn(matrix, j);
        EXPECT_EQ(diff, 10);  // Минимум первой строки был 10
    }
}

// Тесты reduceColumns
TEST(ReducerTest, ReduceColumnsBasic) {
    std::vector<std::vector<int>> data{
        {5, 4, 6},
        {9, 8, 10},
        {7, 6, 8}
    };
    Matrix matrix(data);
    
    Reducer::reduceColumns(matrix);
    
    // Каждый столбец должен иметь хотя бы один ноль
    for (size_t j = 0; j < matrix.getSize(); j++) {
        EXPECT_TRUE(Analyzer::hasZeroInColumn(matrix, j));
    }
}

// Тесты reduceRow
TEST(ReducerTest, ReduceRowSingle) {
    std::vector<std::vector<int>> data{
        {10, 20, 30},
        {5, 15, 25},
        {8, 18, 28}
    };
    Matrix matrix(data);
    
    Reducer::reduceRow(matrix, 0);
    
    // Только первая строка должна иметь ноль
    EXPECT_TRUE(Analyzer::hasZeroInRow(matrix, 0));
    EXPECT_EQ(Analyzer::countZerosInRow(matrix, 0), 1);
    EXPECT_EQ(Analyzer::findMinInRow(matrix, 0), 0);
    
    // Другие строки не должны измениться
    EXPECT_EQ(Analyzer::findMinInRow(matrix, 1), 5);
    EXPECT_EQ(Analyzer::findMinInRow(matrix, 2), 8);
}

TEST(ReducerTest, ReduceRowWithNegatives) {
    std::vector<std::vector<int>> data{
        {-5, -2, -8},
        {10, 20, 30},
        {5, 15, 25}
    };
    Matrix matrix(data);
    
    Reducer::reduceRow(matrix, 0);
    
    // Минимум (-8) должен стать нулём
    EXPECT_TRUE(Analyzer::hasZeroInRow(matrix, 0));
    EXPECT_EQ(matrix.get(0, 2), 0);
    EXPECT_EQ(matrix.get(0, 0), 3);  // -5 - (-8) = 3
    EXPECT_EQ(matrix.get(0, 1), 6);  // -2 - (-8) = 6
    
    // Другие строки не должны измениться
    EXPECT_EQ(matrix.get(1, 0), 10);
    EXPECT_EQ(matrix.get(2, 0), 5);
}

// Тесты reduceColumn
TEST(ReducerTest, ReduceColumnSingle) {
    std::vector<std::vector<int>> data{
        {10, 5, 8},
        {20, 15, 18},
        {30, 25, 28}
    };
    Matrix matrix(data);
    
    Reducer::reduceColumn(matrix, 0);
    
    // Только первый столбец должен иметь ноль
    EXPECT_TRUE(Analyzer::hasZeroInColumn(matrix, 0));
    EXPECT_EQ(Analyzer::findMinInColumn(matrix, 0), 0);
    
    // Другие столбцы не должны измениться
    EXPECT_EQ(Analyzer::findMinInColumn(matrix, 1), 5);
    EXPECT_EQ(Analyzer::findMinInColumn(matrix, 2), 8);
}

// Тесты isReduced
TEST(ReducerTest, isReducedTrue) {
    std::vector<std::vector<int>> data{
        {0, 1, 2},
        {1, 0, 1},
        {2, 1, 0}
    };
    Matrix matrix(data);
    
    EXPECT_TRUE(Reducer::isReduced(matrix));
}

TEST(ReducerTest, isReducedFalseMissingRowZero) {
    std::vector<std::vector<int>> data{
        {1, 2, 3},  // Нет нуля
        {0, 1, 2},
        {2, 0, 1}
    };
    Matrix matrix(data);
    
    EXPECT_FALSE(Reducer::isReduced(matrix));
}

TEST(ReducerTest, isReducedFalseMissingColumnZero) {
    std::vector<std::vector<int>> data{
        {0, 1, 1},
        {1, 2, 2},  // Второй и третий столбцы не имеют нулей
        {2, 3, 0}
    };
    Matrix matrix(data);
    
    EXPECT_FALSE(Reducer::isReduced(matrix));
}

// Комбинированные тесты
TEST(ReducerTest, ReduceSequence) {
    std::vector<std::vector<int>> data{
        {10, 15, 20},
        {12, 17, 22},
        {14, 19, 24}
    };
    Matrix matrix(data);
    
    // Сначала редуцируем строки
    Reducer::reduceRows(matrix);
    
    // Все строки должны иметь нули
    for (size_t i = 0; i < matrix.getSize(); i++) {
        EXPECT_TRUE(Analyzer::hasZeroInRow(matrix, i));
    }
    
    // Но столбцы могут не иметь
    EXPECT_FALSE(Reducer::isReduced(matrix));
    
    // Теперь редуцируем столбцы
    Reducer::reduceColumns(matrix);
    
    // Теперь матрица полностью редуцирована
    EXPECT_TRUE(Reducer::isReduced(matrix));
}

TEST(ReducerTest, ReducePreservesRelativeOrder) {
    std::vector<std::vector<int>> data{
        {10, 20, 30},
        {15, 25, 35},
        {20, 30, 40}
    };
    Matrix matrix(data);
    
    Reducer::reduce(matrix);
    
    // Относительный порядок должен сохраниться
    // Если элемент (i,j) был больше элемента (i,k), он должен остаться больше или равен
    // (после редукции некоторые элементы могут стать равными нулю)
    for (size_t i = 0; i < matrix.getSize(); i++) {
        for (size_t j = 0; j < matrix.getSize() - 1; j++) {
            EXPECT_LE(matrix.get(i, j), matrix.get(i, j + 1));
        }
    }
    
    // Проверяем, что редукция сработала
    EXPECT_TRUE(Reducer::isReduced(matrix));
    EXPECT_TRUE(Analyzer::isNonNegative(matrix));
}

// Граничные случаи
TEST(ReducerTest, ReduceSingleElement) {
    std::vector<std::vector<int>> data{{42}};
    Matrix matrix(data);
    
    Reducer::reduce(matrix);
    
    // Единственный элемент должен стать нулём
    EXPECT_EQ(matrix.get(0, 0), 0);
    EXPECT_TRUE(Reducer::isReduced(matrix));
}

TEST(ReducerTest, ReduceAllZeros) {
    std::vector<std::vector<int>> data{
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };
    Matrix matrix(data);
    
    Reducer::reduce(matrix);
    
    // Матрица должна остаться нулевой
    EXPECT_TRUE(Analyzer::isZeroMatrix(matrix));
    EXPECT_TRUE(Reducer::isReduced(matrix));
}

TEST(ReducerTest, ReduceAllSame) {
    std::vector<std::vector<int>> data{
        {5, 5, 5},
        {5, 5, 5},
        {5, 5, 5}
    };
    Matrix matrix(data);
    
    Reducer::reduce(matrix);
    
    // Все элементы должны стать нулями
    EXPECT_TRUE(Analyzer::isZeroMatrix(matrix));
    EXPECT_TRUE(Reducer::isReduced(matrix));
}

TEST(ReducerTest, ReduceLargeMatrix) {
    Matrix matrix(5);
    
    // Заполняем матрицу значениями
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            matrix.set(i, j, (i + 1) * 10 + (j + 1));
        }
    }
    
    Reducer::reduce(matrix);
    
    EXPECT_TRUE(Reducer::isReduced(matrix));
    EXPECT_TRUE(Analyzer::isNonNegative(matrix));
}

// Тесты производительности редукции
TEST(ReducerTest, ReduceEfficiency) {
    std::vector<std::vector<int>> data{
        {10, 20, 30},
        {15, 25, 35},
        {20, 30, 40}
    };
    Matrix matrix(data);
    
    Reducer::reduce(matrix);
    
    // Проверяем, что редукция минимальна
    // (сумма всех элементов должна быть минимальной при сохранении структуры)
    int sum = 0;
    for (size_t i = 0; i < matrix.getSize(); i++) {
        for (size_t j = 0; j < matrix.getSize(); j++) {
            sum += matrix.get(i, j);
        }
    }
    
    // После оптимальной редукции сумма должна быть небольшой
    EXPECT_LT(sum, 100);  // Проверка разумности
}

