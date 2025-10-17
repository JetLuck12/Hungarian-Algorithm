#include "LineMatrix.h"
#include <algorithm>
#include <iomanip>

// Приватные методы валидации
void LineMatrix::validateVectorSize(const std::vector<bool>& vec, const std::string& name) const {
    if (vec.size() != matrix.getSize()) {
        throw LineMatrixExceptions::invalidSize(
            name + " vector size (" + std::to_string(vec.size()) + 
            ") does not match matrix size (" + std::to_string(matrix.getSize()) + ")"
        );
    }
}

void LineMatrix::validateIndex(size_t index, const std::string& type) const {
    if (index >= matrix.getSize()) {
        throw LineMatrixExceptions::indexOutOfBounds(
            type + " index " + std::to_string(index) + 
            " is out of bounds for matrix of size " + std::to_string(matrix.getSize())
        );
    }
}

// Конструкторы
LineMatrix::LineMatrix(const Matrix& matrix, const std::vector<bool>& rows, const std::vector<bool>& columns)
    : matrix(matrix), rows(rows), columns(columns) {
    validateVectorSize(rows, "Rows");
    validateVectorSize(columns, "Columns");
}

LineMatrix::LineMatrix(const Matrix& matrix)
    : matrix(matrix),
      rows(std::vector<bool>(matrix.getSize(), false)),
      columns(std::vector<bool>(matrix.getSize(), false)) {}

// Геттеры
const std::vector<bool>& LineMatrix::getRows() const {
    return this->rows;
}

const std::vector<bool>& LineMatrix::getColumns() const {
    return this->columns;
}

Matrix& LineMatrix::getMatrix() {
    return matrix;
}

const Matrix& LineMatrix::getMatrix() const {
    return matrix;
}

// Сеттеры
void LineMatrix::setRows(const std::vector<bool>& rows) {
    validateVectorSize(rows, "Rows");
    this->rows = rows;
}

void LineMatrix::setColumns(const std::vector<bool>& columns) {
    validateVectorSize(columns, "Columns");
    this->columns = columns;
}

// Методы для работы с отдельными линиями
bool LineMatrix::isRowMarked(size_t row) const {
    validateIndex(row, "Row");
    return rows[row];
}

bool LineMatrix::isColumnMarked(size_t col) const {
    validateIndex(col, "Column");
    return columns[col];
}

void LineMatrix::markRow(size_t row, bool marked) {
    validateIndex(row, "Row");
    rows[row] = marked;
}

void LineMatrix::markColumn(size_t col, bool marked) {
    validateIndex(col, "Column");
    columns[col] = marked;
}

void LineMatrix::unmarkRow(size_t row) {
    markRow(row, false);
}

void LineMatrix::unmarkColumn(size_t col) {
    markColumn(col, false);
}

// Методы массовых операций
void LineMatrix::markAllRows() {
    std::fill(rows.begin(), rows.end(), true);
}

void LineMatrix::markAllColumns() {
    std::fill(columns.begin(), columns.end(), true);
}

void LineMatrix::unmarkAllRows() {
    std::fill(rows.begin(), rows.end(), false);
}

void LineMatrix::unmarkAllColumns() {
    std::fill(columns.begin(), columns.end(), false);
}

void LineMatrix::clearAllMarks() {
    unmarkAllRows();
    unmarkAllColumns();
}

// Методы подсчёта
size_t LineMatrix::countMarkedRows() const {
    return std::count(rows.begin(), rows.end(), true);
}

size_t LineMatrix::countMarkedColumns() const {
    return std::count(columns.begin(), columns.end(), true);
}

size_t LineMatrix::countTotalMarkedLines() const {
    return countMarkedRows() + countMarkedColumns();
}

size_t LineMatrix::getSize() const {
    return matrix.getSize();
}

// Операторы
bool LineMatrix::operator==(const LineMatrix& other) const {
    return matrix == other.matrix && rows == other.rows && columns == other.columns;
}

bool LineMatrix::operator!=(const LineMatrix& other) const {
    return !(*this == other);
}

// Вывод для отладки
void LineMatrix::print(std::ostream& os) const {
    size_t size = matrix.getSize();
    
    os << "Matrix with marked lines:\n";
    os << "Marked rows: ";
    for (size_t i = 0; i < size; ++i) {
        if (rows[i]) os << i << " ";
    }
    os << "\nMarked columns: ";
    for (size_t i = 0; i < size; ++i) {
        if (columns[i]) os << i << " ";
    }
    os << "\n\nMatrix:\n";
    
    // Печать заголовка столбцов
    os << "      ";
    for (size_t j = 0; j < size; ++j) {
        os << std::setw(6) << (columns[j] ? "[" + std::to_string(j) + "]" : std::to_string(j)) << " ";
    }
    os << "\n";
    
    // Печать матрицы с отметками строк
    for (size_t i = 0; i < size; ++i) {
        os << (rows[i] ? "[" + std::to_string(i) + "]" : std::to_string(i));
        os << std::setw(5 - std::to_string(i).length()) << "";
        
        for (size_t j = 0; j < size; ++j) {
            os << std::setw(6) << matrix.get(i, j) << " ";
        }
        os << "\n";
    }
}

std::ostream& operator<<(std::ostream& os, const LineMatrix& lm) {
    lm.print(os);
    return os;
}