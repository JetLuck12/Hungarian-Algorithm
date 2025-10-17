#include "Matrix.h"
#include <cstddef>
#include <vector>
#include <iostream>
#include <iomanip>

Matrix::Matrix(int size) {
    this->size = size;
    this->data = std::vector<std::vector<int>> (size, std::vector<int>(size, 0));
}

Matrix::Matrix(std::vector<std::vector<int>>& data){
    size = data.size();
    for (auto& line : data){
        if (line.size() != size){
            throw MatrixExceptions::incompatibleSize("Matrix must be square!");
        }
    }
    this->data = data; 
}

void Matrix::validateIndices(int row, int col) const {
    if (row < 0 || row >= static_cast<int>(size) || col < 0 || col >= static_cast<int>(size)) {
        throw MatrixExceptions::indexOutOfBounds(
            "Index out of bounds: (" + std::to_string(row) + ", " + std::to_string(col) + 
            ") for matrix of size " + std::to_string(size)
        );
    }
}

void Matrix::set(int row, int col, int value) {
    validateIndices(row, col);
    this->data[row][col] = value;
}

int Matrix::get(int row, int col) const {
    validateIndices(row, col);
    return this->data[row][col];
}

size_t Matrix::getSize() const {
    return this->size;
}

void Matrix::addToIndex(int row, int col, int value){
    validateIndices(row, col);
    data[row][col] += value;
}

std::vector<int> Matrix::getRow(int row) const {
    if (row < 0 || row >= static_cast<int>(size)) {
        throw MatrixExceptions::indexOutOfBounds(
            "Row index out of bounds: " + std::to_string(row) + 
            " for matrix of size " + std::to_string(size)
        );
    }
    return data[row];
}

std::vector<int> Matrix::getColumn(int col) const {
    if (col < 0 || col >= static_cast<int>(size)) {
        throw MatrixExceptions::indexOutOfBounds(
            "Column index out of bounds: " + std::to_string(col) + 
            " for matrix of size " + std::to_string(size)
        );
    }
    std::vector<int> column(size);
    for (size_t i = 0; i < size; ++i) {
        column[i] = data[i][col];
    }
    return column;
}

const std::vector<std::vector<int>>& Matrix::getData() const {
    return data;
}

void Matrix::print(std::ostream& os) const {
    for (const auto& row : data) {
        for (const auto& element : row) {
            os << std::setw(6) << element << " ";
        }
        os << "\n";
    }
}

bool Matrix::operator==(const Matrix& other) const {
    if (size != other.size) {
        return false;
    }
    return data == other.data;
}

bool Matrix::operator!=(const Matrix& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
    matrix.print(os);
    return os;
}