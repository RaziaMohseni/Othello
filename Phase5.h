#ifndef PHASE5_H
#define PHASE5_H

#include "Phase1.h"
#include "Phase4.h"

// تابع شمارش مهره‌ها برای محاسبه امتیاز
void countScore(int board[8][8], int &black, int &white) {
    black = 0;
    white = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == BLACK) black++;
            else if (board[i][j] == WHITE) white++;
        }
    }
}

// تابع بررسی اینکه آیا بازیکن حرکتی دارد یا خیر
bool canMove(int board[8][8], int player) {
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            // استفاده از پارامتر true برای اینکه مهره‌ای واقعاً گذاشته نشود
            if (placePiece(board, r, c, player, true)) return true;
        }
    }
    return false;
}

#endif