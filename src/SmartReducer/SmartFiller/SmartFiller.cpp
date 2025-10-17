#include "SmartFiller.h"
#include <vector>

LineMatrix& SmartFiller::FillLines(LineMatrix& matrix){
    Matrix simpleMatrix = matrix.getMatrix();
    std::vector<bool> rows = matrix.getRows();
    std::vector<bool> cols = matrix.getColumns();
    size_t size = simpleMatrix.getSize();

    rows.clear();
    cols.clear();

    std::vector<int> zero_rows(size, 0);
    std::vector<int> zero_cols(size, 0);

    int zero_count = 0;

    //count zeros in lines
    for (int i = 0; i < size; i++){
        for (int j = 0; j < size; j++){
            if (simpleMatrix.get(i, j) == 0){
                zero_rows[i] += 1;
                zero_cols[j] += 1;
                zero_count += 1;
            }
        }
    }
    //fill lines while there is unfilled zero
    while (zero_count){
        //search line with max count of zeros
        int max_zero_line = -1;
        int max_zero_val = -1;
        for (int i = 0; i < size; i++){
            int val = zero_rows[i];
            if (val > max_zero_val){
                max_zero_line = i;
                max_zero_val = val;
            }
        }
        bool is_row = true;
        for (int i = 0; i < size; i++){
            int val = zero_cols[i];
            if (val > max_zero_val){
                max_zero_line = i;
                max_zero_val = val;
                is_row = false;
            }
        }
        if (is_row){
            rows[max_zero_line] = true;
            zero_count -= max_zero_val;
            for (int i = 0; i < size; i++){
                if (simpleMatrix.get(max_zero_line, i) == 0){
                    zero_cols[i] -= 1;
                }
            }
        } else {
            cols[max_zero_line] = true;
            zero_count -= max_zero_val;
            for (int i = 0; i < size; i++){
                if (simpleMatrix.get(i, max_zero_line) == 0){
                    zero_rows[i] -= 1;
                }
            }
        }

    }

    return matrix;
}