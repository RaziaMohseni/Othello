#ifndef PHASE2_H
#define PHASE2_H

#include <iostream>
#include "Phase1.h"

using namespace std;

void printBoard(int board[8][8], int curX, int curY) {
    //  چاپ شماره ستون‌ها با فاصله مناسب
    cout << "     0  1  2  3  4  5  6  7" << endl;
    cout << "  +--------------------------+" << endl;

    for (int i = 0; i < 8; i++) {
        cout << i << " | "; // چاپ شماره ردیف
        
        for (int j = 0; j < 8; j++) {
            // اگر نشانگر روی این خانه بود (۳ کاراکتر)
            if (i == curX && j == curY) {
                if (board[i][j] == EMPTY) cout << "[.]";
                else if (board[i][j] == BLACK) cout << "[B]";
                else cout << "[W]";
            } 
            else {
                // مهره‌های عادی را با یک فاصله در سمت راست چاپ می‌کنیم (۳ کاراکتر)
        
                if (board[i][j] == EMPTY) cout << " . ";
                else if (board[i][j] == BLACK) cout << " B ";
                else cout << " W ";
            }
        }
        cout << "|" << endl; // پایان ردیف
    }

    cout << "  +--------------------------+" << endl;
}

#endif