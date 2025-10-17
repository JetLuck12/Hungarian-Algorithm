class MatrixElement{
    private:
        int row;
        int col;
        int value;
    public:
        MatrixElement(int row, int col):row(row), col(col), value(0){}
        MatrixElement(int row, int col, int value): row(row), col(col), value(value){}
        int getRow();
        int getColumn();
        int getValue();
};