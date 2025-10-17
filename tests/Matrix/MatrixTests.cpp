#include <gtest/gtest.h>
#include "Matrix.h"
#include <vector>
#include <sstream>

// Тесты для конструкторов
TEST(Matrix, ConstructorWithSize) {
    Matrix matrix(3);
    EXPECT_EQ(matrix.getSize(), 3);
    
    // Проверяем, что все элементы инициализированы нулями
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            EXPECT_EQ(matrix.get(i, j), 0);
        }
    }
}

TEST(Matrix, ConstructorWithData) {
    std::vector<std::vector<int>> data = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    Matrix matrix(data);
    
    EXPECT_EQ(matrix.getSize(), 3);
    EXPECT_EQ(matrix.get(0, 0), 1);
    EXPECT_EQ(matrix.get(0, 1), 2);
    EXPECT_EQ(matrix.get(1, 1), 5);
    EXPECT_EQ(matrix.get(2, 2), 9);
}

TEST(Matrix, ConstructorWithDataNonSquare) {
    std::vector<std::vector<int>> data = {{1, 2}, {3, 4}, {5, 6}}; // 3x2 матрица
    EXPECT_THROW(Matrix matrix(data), MatrixExceptions::incompatibleSize);
}

TEST(Matrix, ConstructorWithDataInconsistentRows) {
    std::vector<std::vector<int>> data = {{1, 2, 3}, {4, 5}, {7, 8, 9}}; // несовместимые размеры строк
    EXPECT_THROW(Matrix matrix(data), MatrixExceptions::incompatibleSize);
}

// Тесты для методов set и get
TEST(Matrix, SetAndGet) {
    Matrix matrix(3);
    
    matrix.set(0, 0, 10);
    matrix.set(1, 2, 25);
    matrix.set(2, 1, -5);
    
    EXPECT_EQ(matrix.get(0, 0), 10);
    EXPECT_EQ(matrix.get(1, 2), 25);
    EXPECT_EQ(matrix.get(2, 1), -5);
    
    // Проверяем, что другие элементы остались нулевыми
    EXPECT_EQ(matrix.get(0, 1), 0);
    EXPECT_EQ(matrix.get(1, 0), 0);
    EXPECT_EQ(matrix.get(2, 2), 0);
}

TEST(Matrix, SetOverwrite) {
    Matrix matrix(2);
    
    matrix.set(0, 0, 5);
    EXPECT_EQ(matrix.get(0, 0), 5);
    
    matrix.set(0, 0, 10);
    EXPECT_EQ(matrix.get(0, 0), 10);
}

// Тесты для метода addToIndex
TEST(Matrix, AddToIndex) {
    Matrix matrix(3);
    
    matrix.set(1, 1, 10);
    matrix.addToIndex(1, 1, 5);
    EXPECT_EQ(matrix.get(1, 1), 15);
    
    matrix.addToIndex(1, 1, -3);
    EXPECT_EQ(matrix.get(1, 1), 12);
}

TEST(Matrix, AddToIndexZeroElement) {
    Matrix matrix(2);
    
    // Добавляем к нулевому элементу
    matrix.addToIndex(0, 0, 7);
    EXPECT_EQ(matrix.get(0, 0), 7);
    
    matrix.addToIndex(0, 0, -2);
    EXPECT_EQ(matrix.get(0, 0), 5);
}

TEST(Matrix, AddToIndexNegativeValues) {
    Matrix matrix(2);
    
    matrix.set(0, 1, 10);
    matrix.addToIndex(0, 1, -15);
    EXPECT_EQ(matrix.get(0, 1), -5);
}

// Тесты для метода getSize
TEST(Matrix, GetSize) {
    Matrix matrix1(1);
    EXPECT_EQ(matrix1.getSize(), 1);
    
    Matrix matrix2(5);
    EXPECT_EQ(matrix2.getSize(), 5);
    
    Matrix matrix3(100);
    EXPECT_EQ(matrix3.getSize(), 100);
}

TEST(Matrix, GetSizeWithData) {
    std::vector<std::vector<int>> data = {{1, 2}, {3, 4}};
    Matrix matrix(data);
    EXPECT_EQ(matrix.getSize(), 2);
}

// Тесты граничных случаев
TEST(Matrix, SingleElementMatrix) {
    Matrix matrix(1);
    
    matrix.set(0, 0, 42);
    EXPECT_EQ(matrix.get(0, 0), 42);
    EXPECT_EQ(matrix.getSize(), 1);
    
    matrix.addToIndex(0, 0, 8);
    EXPECT_EQ(matrix.get(0, 0), 50);
}

TEST(Matrix, LargeMatrix) {
    Matrix matrix(10);
    
    // Устанавливаем значения в углах
    matrix.set(0, 0, 1);
    matrix.set(0, 9, 2);
    matrix.set(9, 0, 3);
    matrix.set(9, 9, 4);
    
    EXPECT_EQ(matrix.get(0, 0), 1);
    EXPECT_EQ(matrix.get(0, 9), 2);
    EXPECT_EQ(matrix.get(9, 0), 3);
    EXPECT_EQ(matrix.get(9, 9), 4);
}

TEST(Matrix, ZeroMatrix) {
    Matrix matrix(3);
    
    // Все элементы должны быть нулевыми
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            EXPECT_EQ(matrix.get(i, j), 0);
        }
    }
}

// Тесты с отрицательными значениями
TEST(Matrix, NegativeValues) {
    Matrix matrix(2);
    
    matrix.set(0, 0, -10);
    matrix.set(1, 1, -5);
    
    EXPECT_EQ(matrix.get(0, 0), -10);
    EXPECT_EQ(matrix.get(1, 1), -5);
    
    matrix.addToIndex(0, 0, 3);
    EXPECT_EQ(matrix.get(0, 0), -7);
}

// Тесты с большими значениями
TEST(Matrix, LargeValues) {
    Matrix matrix(2);
    
    matrix.set(0, 0, 1000000);
    matrix.set(1, 1, -1000000);
    
    EXPECT_EQ(matrix.get(0, 0), 1000000);
    EXPECT_EQ(matrix.get(1, 1), -1000000);
    
    matrix.addToIndex(0, 0, 500000);
    EXPECT_EQ(matrix.get(0, 0), 1500000);
}

// Тесты проверки границ
TEST(Matrix, IndexOutOfBoundsGet) {
    Matrix matrix(3);
    
    EXPECT_THROW(matrix.get(-1, 0), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.get(0, -1), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.get(3, 0), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.get(0, 3), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.get(10, 10), MatrixExceptions::indexOutOfBounds);
}

TEST(Matrix, IndexOutOfBoundsSet) {
    Matrix matrix(3);
    
    EXPECT_THROW(matrix.set(-1, 0, 5), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.set(0, -1, 5), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.set(3, 0, 5), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.set(0, 3, 5), MatrixExceptions::indexOutOfBounds);
}

TEST(Matrix, IndexOutOfBoundsAddToIndex) {
    Matrix matrix(3);
    
    EXPECT_THROW(matrix.addToIndex(-1, 0, 5), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.addToIndex(0, -1, 5), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.addToIndex(3, 0, 5), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.addToIndex(0, 3, 5), MatrixExceptions::indexOutOfBounds);
}

// Тесты новых методов getRow и getColumn
TEST(Matrix, GetRow) {
    std::vector<std::vector<int>> data = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    Matrix matrix(data);
    
    std::vector<int> row0 = matrix.getRow(0);
    EXPECT_EQ(row0, std::vector<int>({1, 2, 3}));
    
    std::vector<int> row1 = matrix.getRow(1);
    EXPECT_EQ(row1, std::vector<int>({4, 5, 6}));
    
    std::vector<int> row2 = matrix.getRow(2);
    EXPECT_EQ(row2, std::vector<int>({7, 8, 9}));
}

TEST(Matrix, GetColumn) {
    std::vector<std::vector<int>> data = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    Matrix matrix(data);
    
    std::vector<int> col0 = matrix.getColumn(0);
    EXPECT_EQ(col0, std::vector<int>({1, 4, 7}));
    
    std::vector<int> col1 = matrix.getColumn(1);
    EXPECT_EQ(col1, std::vector<int>({2, 5, 8}));
    
    std::vector<int> col2 = matrix.getColumn(2);
    EXPECT_EQ(col2, std::vector<int>({3, 6, 9}));
}

TEST(Matrix, GetRowOutOfBounds) {
    Matrix matrix(3);
    
    EXPECT_THROW(matrix.getRow(-1), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.getRow(3), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.getRow(10), MatrixExceptions::indexOutOfBounds);
}

TEST(Matrix, GetColumnOutOfBounds) {
    Matrix matrix(3);
    
    EXPECT_THROW(matrix.getColumn(-1), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.getColumn(3), MatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(matrix.getColumn(10), MatrixExceptions::indexOutOfBounds);
}

// Тесты метода getData
TEST(Matrix, GetData) {
    std::vector<std::vector<int>> data = {{1, 2}, {3, 4}};
    Matrix matrix(data);
    
    const auto& retrievedData = matrix.getData();
    EXPECT_EQ(retrievedData, data);
}

// Тесты операторов сравнения
TEST(Matrix, EqualityOperator) {
    std::vector<std::vector<int>> data1 = {{1, 2}, {3, 4}};
    std::vector<std::vector<int>> data2 = {{1, 2}, {3, 4}};
    
    Matrix matrix1(data1);
    Matrix matrix2(data2);
    
    EXPECT_TRUE(matrix1 == matrix2);
    EXPECT_FALSE(matrix1 != matrix2);
}

TEST(Matrix, InequalityOperatorDifferentValues) {
    std::vector<std::vector<int>> data1 = {{1, 2}, {3, 4}};
    std::vector<std::vector<int>> data2 = {{1, 2}, {3, 5}};
    
    Matrix matrix1(data1);
    Matrix matrix2(data2);
    
    EXPECT_FALSE(matrix1 == matrix2);
    EXPECT_TRUE(matrix1 != matrix2);
}

TEST(Matrix, InequalityOperatorDifferentSizes) {
    Matrix matrix1(2);
    Matrix matrix2(3);
    
    EXPECT_FALSE(matrix1 == matrix2);
    EXPECT_TRUE(matrix1 != matrix2);
}

// Тесты копирующего конструктора
TEST(Matrix, CopyConstructor) {
    std::vector<std::vector<int>> data = {{1, 2}, {3, 4}};
    Matrix matrix1(data);
    Matrix matrix2(matrix1);
    
    EXPECT_EQ(matrix1, matrix2);
    EXPECT_EQ(matrix2.get(0, 0), 1);
    EXPECT_EQ(matrix2.get(1, 1), 4);
    
    // Изменяем matrix2 и проверяем, что matrix1 не изменился
    matrix2.set(0, 0, 100);
    EXPECT_EQ(matrix1.get(0, 0), 1);
    EXPECT_EQ(matrix2.get(0, 0), 100);
}

// Тесты оператора присваивания
TEST(Matrix, AssignmentOperator) {
    std::vector<std::vector<int>> data = {{1, 2}, {3, 4}};
    Matrix matrix1(data);
    Matrix matrix2(3);
    
    matrix2 = matrix1;
    
    EXPECT_EQ(matrix1, matrix2);
    EXPECT_EQ(matrix2.getSize(), 2);
    EXPECT_EQ(matrix2.get(0, 0), 1);
    EXPECT_EQ(matrix2.get(1, 1), 4);
    
    // Изменяем matrix2 и проверяем, что matrix1 не изменился
    matrix2.set(0, 0, 100);
    EXPECT_EQ(matrix1.get(0, 0), 1);
    EXPECT_EQ(matrix2.get(0, 0), 100);
}

// Тесты метода print и оператора <<
TEST(Matrix, PrintMethod) {
    std::vector<std::vector<int>> data = {{1, 2}, {3, 4}};
    Matrix matrix(data);
    
    std::ostringstream oss;
    matrix.print(oss);
    
    std::string output = oss.str();
    // Проверяем, что все числа присутствуют в выводе
    EXPECT_NE(output.find("1"), std::string::npos);
    EXPECT_NE(output.find("2"), std::string::npos);
    EXPECT_NE(output.find("3"), std::string::npos);
    EXPECT_NE(output.find("4"), std::string::npos);
}

TEST(Matrix, StreamOperator) {
    std::vector<std::vector<int>> data = {{5, 6}, {7, 8}};
    Matrix matrix(data);
    
    std::ostringstream oss;
    oss << matrix;
    
    std::string output = oss.str();
    // Проверяем, что все числа присутствуют в выводе
    EXPECT_NE(output.find("5"), std::string::npos);
    EXPECT_NE(output.find("6"), std::string::npos);
    EXPECT_NE(output.find("7"), std::string::npos);
    EXPECT_NE(output.find("8"), std::string::npos);
}

// Тест работы с константными матрицами
TEST(Matrix, ConstMethods) {
    std::vector<std::vector<int>> data = {{1, 2}, {3, 4}};
    const Matrix matrix(data);
    
    // Все эти методы должны работать с константными объектами
    EXPECT_EQ(matrix.get(0, 0), 1);
    EXPECT_EQ(matrix.getSize(), 2);
    
    std::vector<int> row = matrix.getRow(0);
    EXPECT_EQ(row[0], 1);
    
    std::vector<int> col = matrix.getColumn(1);
    EXPECT_EQ(col[0], 2);
    
    const auto& retrievedData = matrix.getData();
    EXPECT_EQ(retrievedData[0][0], 1);
}
