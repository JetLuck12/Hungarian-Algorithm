#include "SmartReducer.h"
#include <climits>
#include <csetjmp>
#include <float.h>
#include <utility>
#include <vector>

LineMatrix& SmartReducer::reduce(LineMatrix &lineMatrix){
    Matrix simpleMatrix = lineMatrix.getMatrix();
    int size = simpleMatrix.getSize();
    std::vector<bool> rows = lineMatrix.getRows();
    std::vector<bool> cols = lineMatrix.getColumns();
    int min = INT_MAX;
    for (int i = 0; i < size; i++){
        if (rows[i]){
            continue;
        }
        for (int j = 0; j < size; j++){
            if (cols[j]){
                continue;
            }
            int value = simpleMatrix.get(i, j);
            if (min < value){
                min = value;
            }
        }
    }

    for (int i = 0; i < size; i++){
        for (int j = 0; j < size; j++){
            if (rows[i] || cols[j]){
                simpleMatrix.addToIndex(i, j, -min);
                continue;
            }
            simpleMatrix.addToIndex(i, j, min);
        }
    }
    return lineMatrix;
}