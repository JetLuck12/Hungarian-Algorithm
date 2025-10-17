#include <gtest/gtest.h>
#include <vector>
#include "Analyzer.h"

// Тесты isOptimal
TEST(AnalyzerTest, isOptimal) {
    std::vector<std::vector<int>> data{
        {1, 3, 0},
        {0, 1, 1},
        {2, 0, 2}
    };
    Matrix mat(data);

    EXPECT_TRUE(Analyzer::isOptimal(mat));
}

TEST(AnalyzerTest, isOptimalAllZeros) {
    std::vector<std::vector<int>> data{
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };
    Matrix mat(data);

    EXPECT_TRUE(Analyzer::isOptimal(mat));
}

TEST(AnalyzerTest, isNotOptimalMissingRowZero) {
    std::vector<std::vector<int>> data{
        {1, 2, 3},  // Нет нуля в первой строке
        {0, 1, 1},
        {2, 0, 2}
    };
    Matrix mat(data);

    EXPECT_FALSE(Analyzer::isOptimal(mat));
}

TEST(AnalyzerTest, isNotOptimalMissingColumnZero) {
    std::vector<std::vector<int>> data{
        {0, 1, 0},
        {0, 2, 0},
        {0, 3, 0}  // Второй столбец не имеет нуля
    };
    Matrix mat(data);

    EXPECT_FALSE(Analyzer::isOptimal(mat));
}

TEST(AnalyzerTest, isOptimalIdentityWithZeros) {
    std::vector<std::vector<int>> data{
        {0, 1},
        {1, 0}
    };
    Matrix mat(data);

    EXPECT_TRUE(Analyzer::isOptimal(mat));
}

// Тесты hasZeroInRow
TEST(AnalyzerTest, hasZeroInRow) {
    std::vector<std::vector<int>> data{
        {1, 0, 3},
        {4, 5, 6},
        {7, 8, 0}
    };
    Matrix mat(data);

    EXPECT_TRUE(Analyzer::hasZeroInRow(mat, 0));
    EXPECT_FALSE(Analyzer::hasZeroInRow(mat, 1));
    EXPECT_TRUE(Analyzer::hasZeroInRow(mat, 2));
}

// Тесты hasZeroInColumn
TEST(AnalyzerTest, hasZeroInColumn) {
    std::vector<std::vector<int>> data{
        {1, 0, 3},
        {4, 5, 6},
        {7, 0, 9}
    };
    Matrix mat(data);

    EXPECT_FALSE(Analyzer::hasZeroInColumn(mat, 0));
    EXPECT_TRUE(Analyzer::hasZeroInColumn(mat, 1));
    EXPECT_FALSE(Analyzer::hasZeroInColumn(mat, 2));
}

// Тесты countZerosInRow
TEST(AnalyzerTest, countZerosInRow) {
    std::vector<std::vector<int>> data{
        {0, 0, 3},
        {0, 5, 0},
        {7, 8, 9}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::countZerosInRow(mat, 0), 2);
    EXPECT_EQ(Analyzer::countZerosInRow(mat, 1), 2);
    EXPECT_EQ(Analyzer::countZerosInRow(mat, 2), 0);
}

TEST(AnalyzerTest, countZerosInRowAllZeros) {
    std::vector<std::vector<int>> data{
        {0, 0, 0},
        {1, 2, 3},
        {4, 5, 6}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::countZerosInRow(mat, 0), 3);
    EXPECT_EQ(Analyzer::countZerosInRow(mat, 1), 0);
    EXPECT_EQ(Analyzer::countZerosInRow(mat, 2), 0);
}

// Тесты countZerosInColumn
TEST(AnalyzerTest, countZerosInColumn) {
    std::vector<std::vector<int>> data{
        {0, 1, 0},
        {0, 2, 3},
        {4, 3, 0}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::countZerosInColumn(mat, 0), 2);
    EXPECT_EQ(Analyzer::countZerosInColumn(mat, 1), 0);
    EXPECT_EQ(Analyzer::countZerosInColumn(mat, 2), 2);
}

// Тесты countTotalZeros
TEST(AnalyzerTest, countTotalZeros) {
    std::vector<std::vector<int>> data{
        {0, 1, 0},
        {0, 2, 3},
        {4, 0, 0}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::countTotalZeros(mat), 5);
}

TEST(AnalyzerTest, countTotalZerosNoZeros) {
    std::vector<std::vector<int>> data{
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::countTotalZeros(mat), 0);
}

TEST(AnalyzerTest, countTotalZerosAllZeros) {
    std::vector<std::vector<int>> data{
        {0, 0},
        {0, 0}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::countTotalZeros(mat), 4);
}

// Тесты findMinInRow
TEST(AnalyzerTest, findMinInRow) {
    std::vector<std::vector<int>> data{
        {5, 2, 8},
        {-3, 0, 1},
        {10, 7, 4}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::findMinInRow(mat, 0), 2);
    EXPECT_EQ(Analyzer::findMinInRow(mat, 1), -3);
    EXPECT_EQ(Analyzer::findMinInRow(mat, 2), 4);
}

// Тесты findMinInColumn
TEST(AnalyzerTest, findMinInColumn) {
    std::vector<std::vector<int>> data{
        {5, 2, 8},
        {-3, 0, 1},
        {10, 7, 4}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::findMinInColumn(mat, 0), -3);
    EXPECT_EQ(Analyzer::findMinInColumn(mat, 1), 0);
    EXPECT_EQ(Analyzer::findMinInColumn(mat, 2), 1);
}

// Тесты findMinInMatrix
TEST(AnalyzerTest, findMinInMatrix) {
    std::vector<std::vector<int>> data{
        {5, 2, 8},
        {-3, 0, 1},
        {10, 7, 4}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::findMinInMatrix(mat), -3);
}

TEST(AnalyzerTest, findMinInMatrixAllPositive) {
    std::vector<std::vector<int>> data{
        {5, 2, 8},
        {3, 1, 4},
        {10, 7, 6}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::findMinInMatrix(mat), 1);
}

TEST(AnalyzerTest, findMinInMatrixAllSame) {
    std::vector<std::vector<int>> data{
        {5, 5},
        {5, 5}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::findMinInMatrix(mat), 5);
}

// Тесты findMaxInRow
TEST(AnalyzerTest, findMaxInRow) {
    std::vector<std::vector<int>> data{
        {5, 2, 8},
        {-3, 0, 1},
        {10, 7, 4}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::findMaxInRow(mat, 0), 8);
    EXPECT_EQ(Analyzer::findMaxInRow(mat, 1), 1);
    EXPECT_EQ(Analyzer::findMaxInRow(mat, 2), 10);
}

// Тесты findMaxInColumn
TEST(AnalyzerTest, findMaxInColumn) {
    std::vector<std::vector<int>> data{
        {5, 2, 8},
        {-3, 0, 1},
        {10, 7, 4}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::findMaxInColumn(mat, 0), 10);
    EXPECT_EQ(Analyzer::findMaxInColumn(mat, 1), 7);
    EXPECT_EQ(Analyzer::findMaxInColumn(mat, 2), 8);
}

// Тесты findMaxInMatrix
TEST(AnalyzerTest, findMaxInMatrix) {
    std::vector<std::vector<int>> data{
        {5, 2, 8},
        {-3, 0, 1},
        {10, 7, 4}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::findMaxInMatrix(mat), 10);
}

TEST(AnalyzerTest, findMaxInMatrixAllNegative) {
    std::vector<std::vector<int>> data{
        {-5, -2, -8},
        {-3, -1, -4},
        {-10, -7, -6}
    };
    Matrix mat(data);

    EXPECT_EQ(Analyzer::findMaxInMatrix(mat), -1);
}

// Тесты isNonNegative
TEST(AnalyzerTest, isNonNegativeTrue) {
    std::vector<std::vector<int>> data{
        {5, 2, 0},
        {3, 1, 4},
        {10, 7, 6}
    };
    Matrix mat(data);

    EXPECT_TRUE(Analyzer::isNonNegative(mat));
}

TEST(AnalyzerTest, isNonNegativeFalse) {
    std::vector<std::vector<int>> data{
        {5, 2, 0},
        {3, -1, 4},
        {10, 7, 6}
    };
    Matrix mat(data);

    EXPECT_FALSE(Analyzer::isNonNegative(mat));
}

TEST(AnalyzerTest, isNonNegativeAllZeros) {
    std::vector<std::vector<int>> data{
        {0, 0},
        {0, 0}
    };
    Matrix mat(data);

    EXPECT_TRUE(Analyzer::isNonNegative(mat));
}

// Тесты isZeroMatrix
TEST(AnalyzerTest, isZeroMatrixTrue) {
    std::vector<std::vector<int>> data{
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };
    Matrix mat(data);

    EXPECT_TRUE(Analyzer::isZeroMatrix(mat));
}

TEST(AnalyzerTest, isZeroMatrixFalse) {
    std::vector<std::vector<int>> data{
        {0, 0, 0},
        {0, 1, 0},
        {0, 0, 0}
    };
    Matrix mat(data);

    EXPECT_FALSE(Analyzer::isZeroMatrix(mat));
}

// Комбинированные тесты
TEST(AnalyzerTest, combinedAnalysis) {
    std::vector<std::vector<int>> data{
        {1, 0, 3},
        {0, 2, 0},
        {4, 0, 5}
    };
    Matrix mat(data);

    EXPECT_TRUE(Analyzer::isOptimal(mat));
    EXPECT_EQ(Analyzer::countTotalZeros(mat), 4);
    EXPECT_EQ(Analyzer::findMinInMatrix(mat), 0);
    EXPECT_EQ(Analyzer::findMaxInMatrix(mat), 5);
    EXPECT_TRUE(Analyzer::isNonNegative(mat));
    EXPECT_FALSE(Analyzer::isZeroMatrix(mat));
}

// Граничные случаи
TEST(AnalyzerTest, singleElementMatrix) {
    std::vector<std::vector<int>> data{{5}};
    Matrix mat(data);

    EXPECT_FALSE(Analyzer::isOptimal(mat));
    EXPECT_FALSE(Analyzer::hasZeroInRow(mat, 0));
    EXPECT_EQ(Analyzer::countTotalZeros(mat), 0);
    EXPECT_EQ(Analyzer::findMinInMatrix(mat), 5);
    EXPECT_EQ(Analyzer::findMaxInMatrix(mat), 5);
}

TEST(AnalyzerTest, singleElementMatrixWithZero) {
    std::vector<std::vector<int>> data{{0}};
    Matrix mat(data);

    EXPECT_TRUE(Analyzer::isOptimal(mat));
    EXPECT_TRUE(Analyzer::hasZeroInRow(mat, 0));
    EXPECT_EQ(Analyzer::countTotalZeros(mat), 1);
    EXPECT_EQ(Analyzer::findMinInMatrix(mat), 0);
    EXPECT_EQ(Analyzer::findMaxInMatrix(mat), 0);
    EXPECT_TRUE(Analyzer::isZeroMatrix(mat));
}

TEST(AnalyzerTest, largeMatrix) {
    Matrix mat(5);
    // Устанавливаем нули по диагонали
    for (int i = 0; i < 5; i++) {
        mat.set(i, i, 0);
        for (int j = 0; j < 5; j++) {
            if (i != j) {
                mat.set(i, j, i * 5 + j + 1);
            }
        }
    }

    EXPECT_TRUE(Analyzer::isOptimal(mat));
    EXPECT_EQ(Analyzer::countTotalZeros(mat), 5);
    EXPECT_EQ(Analyzer::findMinInMatrix(mat), 0);
}
