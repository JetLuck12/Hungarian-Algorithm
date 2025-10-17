#include <gtest/gtest.h>
#include "LineMatrix.h"
#include <vector>
#include <sstream>

// Тесты конструкторов
TEST(LineMatrix, ConstructorWithMatrix) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    EXPECT_EQ(lm.getSize(), 3);
    EXPECT_EQ(lm.countMarkedRows(), 0);
    EXPECT_EQ(lm.countMarkedColumns(), 0);
}

TEST(LineMatrix, ConstructorWithMatrixAndVectors) {
    std::vector<std::vector<int>> data = {{1, 2}, {3, 4}};
    Matrix matrix(data);
    std::vector<bool> rows = {true, false};
    std::vector<bool> cols = {false, true};
    
    LineMatrix lm(matrix, rows, cols);
    
    EXPECT_EQ(lm.getSize(), 2);
    EXPECT_TRUE(lm.isRowMarked(0));
    EXPECT_FALSE(lm.isRowMarked(1));
    EXPECT_FALSE(lm.isColumnMarked(0));
    EXPECT_TRUE(lm.isColumnMarked(1));
}

TEST(LineMatrix, ConstructorWithInvalidRowsSize) {
    Matrix matrix(3);
    std::vector<bool> rows = {true, false};  // Неправильный размер
    std::vector<bool> cols = {false, true, false};
    
    EXPECT_THROW(LineMatrix lm(matrix, rows, cols), LineMatrixExceptions::invalidSize);
}

TEST(LineMatrix, ConstructorWithInvalidColumnsSize) {
    Matrix matrix(3);
    std::vector<bool> rows = {true, false, true};
    std::vector<bool> cols = {false, true};  // Неправильный размер
    
    EXPECT_THROW(LineMatrix lm(matrix, rows, cols), LineMatrixExceptions::invalidSize);
}

// Тесты геттеров
TEST(LineMatrix, GetMatrix) {
    std::vector<std::vector<int>> data = {{1, 2}, {3, 4}};
    Matrix matrix(data);
    LineMatrix lm(matrix);
    
    const Matrix& retrievedMatrix = lm.getMatrix();
    EXPECT_EQ(retrievedMatrix.get(0, 0), 1);
    EXPECT_EQ(retrievedMatrix.get(1, 1), 4);
}

TEST(LineMatrix, GetRowsAndColumns) {
    Matrix matrix(2);
    std::vector<bool> rows = {true, false};
    std::vector<bool> cols = {false, true};
    LineMatrix lm(matrix, rows, cols);
    
    const auto& retrievedRows = lm.getRows();
    const auto& retrievedCols = lm.getColumns();
    
    EXPECT_EQ(retrievedRows, rows);
    EXPECT_EQ(retrievedCols, cols);
}

// Тесты сеттеров
TEST(LineMatrix, SetRows) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    std::vector<bool> newRows = {true, false, true};
    lm.setRows(newRows);
    
    EXPECT_EQ(lm.getRows(), newRows);
}

TEST(LineMatrix, SetColumns) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    std::vector<bool> newCols = {false, true, false};
    lm.setColumns(newCols);
    
    EXPECT_EQ(lm.getColumns(), newCols);
}

TEST(LineMatrix, SetRowsInvalidSize) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    std::vector<bool> invalidRows = {true, false};  // Неправильный размер
    EXPECT_THROW(lm.setRows(invalidRows), LineMatrixExceptions::invalidSize);
}

TEST(LineMatrix, SetColumnsInvalidSize) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    std::vector<bool> invalidCols = {true, false, true, false};  // Неправильный размер
    EXPECT_THROW(lm.setColumns(invalidCols), LineMatrixExceptions::invalidSize);
}

// Тесты методов для работы с отдельными линиями
TEST(LineMatrix, MarkAndCheckRow) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    EXPECT_FALSE(lm.isRowMarked(0));
    lm.markRow(0);
    EXPECT_TRUE(lm.isRowMarked(0));
    EXPECT_FALSE(lm.isRowMarked(1));
}

TEST(LineMatrix, MarkAndCheckColumn) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    EXPECT_FALSE(lm.isColumnMarked(1));
    lm.markColumn(1);
    EXPECT_TRUE(lm.isColumnMarked(1));
    EXPECT_FALSE(lm.isColumnMarked(0));
}

TEST(LineMatrix, UnmarkRow) {
    Matrix matrix(3);
    std::vector<bool> rows = {true, true, true};
    std::vector<bool> cols = {false, false, false};
    LineMatrix lm(matrix, rows, cols);
    
    EXPECT_TRUE(lm.isRowMarked(1));
    lm.unmarkRow(1);
    EXPECT_FALSE(lm.isRowMarked(1));
    EXPECT_TRUE(lm.isRowMarked(0));
    EXPECT_TRUE(lm.isRowMarked(2));
}

TEST(LineMatrix, UnmarkColumn) {
    Matrix matrix(3);
    std::vector<bool> rows = {false, false, false};
    std::vector<bool> cols = {true, true, true};
    LineMatrix lm(matrix, rows, cols);
    
    EXPECT_TRUE(lm.isColumnMarked(2));
    lm.unmarkColumn(2);
    EXPECT_FALSE(lm.isColumnMarked(2));
    EXPECT_TRUE(lm.isColumnMarked(0));
    EXPECT_TRUE(lm.isColumnMarked(1));
}

TEST(LineMatrix, MarkRowWithParameter) {
    Matrix matrix(2);
    LineMatrix lm(matrix);
    
    lm.markRow(0, true);
    EXPECT_TRUE(lm.isRowMarked(0));
    
    lm.markRow(0, false);
    EXPECT_FALSE(lm.isRowMarked(0));
}

TEST(LineMatrix, MarkRowOutOfBounds) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    EXPECT_THROW(lm.markRow(3), LineMatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(lm.markRow(10), LineMatrixExceptions::indexOutOfBounds);
}

TEST(LineMatrix, MarkColumnOutOfBounds) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    EXPECT_THROW(lm.markColumn(3), LineMatrixExceptions::indexOutOfBounds);
    EXPECT_THROW(lm.markColumn(10), LineMatrixExceptions::indexOutOfBounds);
}

TEST(LineMatrix, IsRowMarkedOutOfBounds) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    EXPECT_THROW(lm.isRowMarked(3), LineMatrixExceptions::indexOutOfBounds);
}

TEST(LineMatrix, IsColumnMarkedOutOfBounds) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    EXPECT_THROW(lm.isColumnMarked(5), LineMatrixExceptions::indexOutOfBounds);
}

// Тесты методов массовых операций
TEST(LineMatrix, MarkAllRows) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    lm.markAllRows();
    
    EXPECT_TRUE(lm.isRowMarked(0));
    EXPECT_TRUE(lm.isRowMarked(1));
    EXPECT_TRUE(lm.isRowMarked(2));
    EXPECT_EQ(lm.countMarkedRows(), 3);
}

TEST(LineMatrix, MarkAllColumns) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    lm.markAllColumns();
    
    EXPECT_TRUE(lm.isColumnMarked(0));
    EXPECT_TRUE(lm.isColumnMarked(1));
    EXPECT_TRUE(lm.isColumnMarked(2));
    EXPECT_EQ(lm.countMarkedColumns(), 3);
}

TEST(LineMatrix, UnmarkAllRows) {
    Matrix matrix(3);
    std::vector<bool> rows = {true, true, true};
    std::vector<bool> cols = {false, false, false};
    LineMatrix lm(matrix, rows, cols);
    
    EXPECT_EQ(lm.countMarkedRows(), 3);
    lm.unmarkAllRows();
    EXPECT_EQ(lm.countMarkedRows(), 0);
}

TEST(LineMatrix, UnmarkAllColumns) {
    Matrix matrix(3);
    std::vector<bool> rows = {false, false, false};
    std::vector<bool> cols = {true, true, true};
    LineMatrix lm(matrix, rows, cols);
    
    EXPECT_EQ(lm.countMarkedColumns(), 3);
    lm.unmarkAllColumns();
    EXPECT_EQ(lm.countMarkedColumns(), 0);
}

TEST(LineMatrix, ClearAllMarks) {
    Matrix matrix(3);
    std::vector<bool> rows = {true, true, true};
    std::vector<bool> cols = {true, true, true};
    LineMatrix lm(matrix, rows, cols);
    
    EXPECT_EQ(lm.countMarkedRows(), 3);
    EXPECT_EQ(lm.countMarkedColumns(), 3);
    
    lm.clearAllMarks();
    
    EXPECT_EQ(lm.countMarkedRows(), 0);
    EXPECT_EQ(lm.countMarkedColumns(), 0);
}

// Тесты методов подсчёта
TEST(LineMatrix, CountMarkedRows) {
    Matrix matrix(5);
    std::vector<bool> rows = {true, false, true, false, true};
    std::vector<bool> cols = {false, false, false, false, false};
    LineMatrix lm(matrix, rows, cols);
    
    EXPECT_EQ(lm.countMarkedRows(), 3);
}

TEST(LineMatrix, CountMarkedColumns) {
    Matrix matrix(5);
    std::vector<bool> rows = {false, false, false, false, false};
    std::vector<bool> cols = {true, true, false, false, true};
    LineMatrix lm(matrix, rows, cols);
    
    EXPECT_EQ(lm.countMarkedColumns(), 3);
}

TEST(LineMatrix, CountTotalMarkedLines) {
    Matrix matrix(4);
    std::vector<bool> rows = {true, false, true, false};
    std::vector<bool> cols = {false, true, true, false};
    LineMatrix lm(matrix, rows, cols);
    
    EXPECT_EQ(lm.countMarkedRows(), 2);
    EXPECT_EQ(lm.countMarkedColumns(), 2);
    EXPECT_EQ(lm.countTotalMarkedLines(), 4);
}

TEST(LineMatrix, CountZeroMarks) {
    Matrix matrix(3);
    LineMatrix lm(matrix);
    
    EXPECT_EQ(lm.countMarkedRows(), 0);
    EXPECT_EQ(lm.countMarkedColumns(), 0);
    EXPECT_EQ(lm.countTotalMarkedLines(), 0);
}

// Тесты операторов сравнения
TEST(LineMatrix, EqualityOperator) {
    std::vector<std::vector<int>> data = {{1, 2}, {3, 4}};
    Matrix matrix(data);
    std::vector<bool> rows = {true, false};
    std::vector<bool> cols = {false, true};
    
    LineMatrix lm1(matrix, rows, cols);
    LineMatrix lm2(matrix, rows, cols);
    
    EXPECT_TRUE(lm1 == lm2);
    EXPECT_FALSE(lm1 != lm2);
}

TEST(LineMatrix, InequalityOperatorDifferentRows) {
    Matrix matrix(2);
    std::vector<bool> rows1 = {true, false};
    std::vector<bool> rows2 = {false, true};
    std::vector<bool> cols = {false, false};
    
    LineMatrix lm1(matrix, rows1, cols);
    LineMatrix lm2(matrix, rows2, cols);
    
    EXPECT_FALSE(lm1 == lm2);
    EXPECT_TRUE(lm1 != lm2);
}

TEST(LineMatrix, InequalityOperatorDifferentColumns) {
    Matrix matrix(2);
    std::vector<bool> rows = {false, false};
    std::vector<bool> cols1 = {true, false};
    std::vector<bool> cols2 = {false, true};
    
    LineMatrix lm1(matrix, rows, cols1);
    LineMatrix lm2(matrix, rows, cols2);
    
    EXPECT_FALSE(lm1 == lm2);
    EXPECT_TRUE(lm1 != lm2);
}

TEST(LineMatrix, InequalityOperatorDifferentMatrix) {
    Matrix matrix1(2);
    Matrix matrix2(2);
    matrix2.set(0, 0, 5);
    
    LineMatrix lm1(matrix1);
    LineMatrix lm2(matrix2);
    
    EXPECT_FALSE(lm1 == lm2);
    EXPECT_TRUE(lm1 != lm2);
}

// Тесты копирования
TEST(LineMatrix, CopyConstructor) {
    Matrix matrix(2);
    std::vector<bool> rows = {true, false};
    std::vector<bool> cols = {false, true};
    LineMatrix lm1(matrix, rows, cols);
    
    LineMatrix lm2(lm1);
    
    EXPECT_EQ(lm1, lm2);
    EXPECT_TRUE(lm2.isRowMarked(0));
    EXPECT_TRUE(lm2.isColumnMarked(1));
    
    // Изменяем lm2 и проверяем, что lm1 не изменился
    lm2.markRow(1);
    EXPECT_FALSE(lm1.isRowMarked(1));
    EXPECT_TRUE(lm2.isRowMarked(1));
}

TEST(LineMatrix, AssignmentOperator) {
    Matrix matrix(2);
    std::vector<bool> rows = {true, false};
    std::vector<bool> cols = {false, true};
    LineMatrix lm1(matrix, rows, cols);
    
    Matrix matrix2(3);
    LineMatrix lm2(matrix2);
    
    lm2 = lm1;
    
    EXPECT_EQ(lm1, lm2);
    EXPECT_EQ(lm2.getSize(), 2);
    EXPECT_TRUE(lm2.isRowMarked(0));
    EXPECT_TRUE(lm2.isColumnMarked(1));
    
    // Изменяем lm2 и проверяем, что lm1 не изменился
    lm2.unmarkRow(0);
    EXPECT_TRUE(lm1.isRowMarked(0));
    EXPECT_FALSE(lm2.isRowMarked(0));
}

// Тесты метода print
TEST(LineMatrix, PrintMethod) {
    std::vector<std::vector<int>> data = {{1, 2}, {3, 4}};
    Matrix matrix(data);
    std::vector<bool> rows = {true, false};
    std::vector<bool> cols = {false, true};
    LineMatrix lm(matrix, rows, cols);
    
    std::ostringstream oss;
    lm.print(oss);
    
    std::string output = oss.str();
    // Проверяем, что в выводе присутствует информация о маркированных линиях
    EXPECT_NE(output.find("Marked rows"), std::string::npos);
    EXPECT_NE(output.find("Marked columns"), std::string::npos);
    EXPECT_NE(output.find("Matrix"), std::string::npos);
}

TEST(LineMatrix, StreamOperator) {
    Matrix matrix(2);
    std::vector<bool> rows = {true, true};
    std::vector<bool> cols = {false, false};
    LineMatrix lm(matrix, rows, cols);
    
    std::ostringstream oss;
    oss << lm;
    
    std::string output = oss.str();
    EXPECT_FALSE(output.empty());
}

// Тесты граничных случаев
TEST(LineMatrix, SingleElementMatrix) {
    Matrix matrix(1);
    LineMatrix lm(matrix);
    
    EXPECT_EQ(lm.getSize(), 1);
    EXPECT_FALSE(lm.isRowMarked(0));
    EXPECT_FALSE(lm.isColumnMarked(0));
    
    lm.markRow(0);
    lm.markColumn(0);
    
    EXPECT_TRUE(lm.isRowMarked(0));
    EXPECT_TRUE(lm.isColumnMarked(0));
    EXPECT_EQ(lm.countTotalMarkedLines(), 2);
}

TEST(LineMatrix, LargeMatrix) {
    Matrix matrix(10);
    LineMatrix lm(matrix);
    
    EXPECT_EQ(lm.getSize(), 10);
    
    // Маркируем чётные строки
    for (size_t i = 0; i < 10; i += 2) {
        lm.markRow(i);
    }
    
    // Маркируем нечётные столбцы
    for (size_t i = 1; i < 10; i += 2) {
        lm.markColumn(i);
    }
    
    EXPECT_EQ(lm.countMarkedRows(), 5);
    EXPECT_EQ(lm.countMarkedColumns(), 5);
    EXPECT_EQ(lm.countTotalMarkedLines(), 10);
}

// Тесты константных методов
TEST(LineMatrix, ConstMethods) {
    Matrix matrix(2);
    std::vector<bool> rows = {true, false};
    std::vector<bool> cols = {false, true};
    const LineMatrix lm(matrix, rows, cols);
    
    // Все эти методы должны работать с константными объектами
    EXPECT_EQ(lm.getSize(), 2);
    EXPECT_TRUE(lm.isRowMarked(0));
    EXPECT_FALSE(lm.isRowMarked(1));
    EXPECT_FALSE(lm.isColumnMarked(0));
    EXPECT_TRUE(lm.isColumnMarked(1));
    EXPECT_EQ(lm.countMarkedRows(), 1);
    EXPECT_EQ(lm.countMarkedColumns(), 1);
    EXPECT_EQ(lm.countTotalMarkedLines(), 2);
    
    const auto& retrievedRows = lm.getRows();
    EXPECT_EQ(retrievedRows[0], true);
    
    const Matrix& retrievedMatrix = lm.getMatrix();
    EXPECT_EQ(retrievedMatrix.getSize(), 2);
}

