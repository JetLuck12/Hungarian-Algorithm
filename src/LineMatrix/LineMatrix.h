#include "Matrix.h"
#include <vector>
#include <stdexcept>
#include <string>
#include <iostream>

class LineMatrix {
    private:
        Matrix matrix;
        std::vector<bool> rows;
        std::vector<bool> columns;
        
        void validateVectorSize(const std::vector<bool>& vec, const std::string& name) const;
        void validateIndex(size_t index, const std::string& type) const;
        
    public:
        // Конструкторы
        LineMatrix(const Matrix& matrix, const std::vector<bool>& rows, const std::vector<bool>& columns);
        explicit LineMatrix(const Matrix& matrix);
        LineMatrix(const LineMatrix& other) = default;
        LineMatrix& operator=(const LineMatrix& other) = default;
        ~LineMatrix() = default;
        
        // Геттеры (константные)
        const std::vector<bool>& getRows() const;
        const std::vector<bool>& getColumns() const;
        Matrix& getMatrix();
        const Matrix& getMatrix() const;
        
        // Сеттеры с валидацией
        void setRows(const std::vector<bool>& rows);
        void setColumns(const std::vector<bool>& columns);
        
        // Методы для работы с отдельными линиями
        bool isRowMarked(size_t row) const;
        bool isColumnMarked(size_t col) const;
        void markRow(size_t row, bool marked = true);
        void markColumn(size_t col, bool marked = true);
        void unmarkRow(size_t row);
        void unmarkColumn(size_t col);
        
        // Методы массовых операций
        void markAllRows();
        void markAllColumns();
        void unmarkAllRows();
        void unmarkAllColumns();
        void clearAllMarks();
        
        // Методы подсчёта
        size_t countMarkedRows() const;
        size_t countMarkedColumns() const;
        size_t countTotalMarkedLines() const;
        size_t getSize() const;
        
        // Операторы
        bool operator==(const LineMatrix& other) const;
        bool operator!=(const LineMatrix& other) const;
        
        // Вывод для отладки
        void print(std::ostream& os = std::cout) const;
        friend std::ostream& operator<<(std::ostream& os, const LineMatrix& lm);
};

namespace LineMatrixExceptions {
    class invalidSize : public std::invalid_argument {
        public:
            invalidSize(const std::string& message) : std::invalid_argument(message) {}
    };
    
    class indexOutOfBounds : public std::out_of_range {
        public:
            indexOutOfBounds(const std::string& message) : std::out_of_range(message) {}
    };
}