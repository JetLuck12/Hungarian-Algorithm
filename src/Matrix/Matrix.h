#include <stdexcept>
#include <string>
#include <vector>
#include <iostream>

class Matrix {
    private:
        size_t size;
        std::vector<std::vector<int>> data;
        void validateIndices(int row, int col) const;
    public:
        Matrix(int size);
        Matrix(std::vector<std::vector<int>>& data);
        Matrix(const Matrix& other) = default;
        Matrix& operator=(const Matrix& other) = default;
        ~Matrix() = default;
        
        void set(int row, int col, int value);
        int get(int row, int col) const;
        size_t getSize() const;
        void addToIndex(int row, int col, int value);
        
        // Новые методы
        std::vector<int> getRow(int row) const;
        std::vector<int> getColumn(int col) const;
        const std::vector<std::vector<int>>& getData() const;
        void print(std::ostream& os = std::cout) const;
        
        // Операторы
        bool operator==(const Matrix& other) const;
        bool operator!=(const Matrix& other) const;
        friend std::ostream& operator<<(std::ostream& os, const Matrix& matrix);
};

namespace MatrixExceptions {
    class incompatibleSize : public std::runtime_error {
        public:
            incompatibleSize(const std::string& message):std::runtime_error(message){}
    };
    
    class indexOutOfBounds : public std::out_of_range {
        public:
            indexOutOfBounds(const std::string& message):std::out_of_range(message){}
    };
}
