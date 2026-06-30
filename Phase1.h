/***********************************************************
 *   مدیریت صفحه بازی و نمایش
 ***********************************************************/

#ifndef PHASE1_H
#define PHASE1_H

#include <iostream>

using namespace std;

// ثابت‌های بازی طبق قوانین داک 
const int BOARD_SIZE = 8;
const int EMPTY = 0; // خانه خالی
const int BLACK = 1; // مهره سیاه (B)
const int WHITE = 2; // مهره سفید (W)

// تابعی برای آماده‌سازی اولیه صفحه بازی 
void initializeBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    // ابتدا تمام خانه‌ها را خالی می‌کنیم
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    // قرار دادن ۴ مهره در مرکز 
    // در برنامه نویسی چون ایندکس از 0 شروع می‌شود، سطر 4 و 5  می‌شود ایندکس 3 و 4
    board[3][3] = WHITE; // خانه (4,4) سفید
    board[4][4] = WHITE; // خانه (5,5) سفید
    board[3][4] = BLACK; // خانه (4,5) سیاه
    board[4][3] = BLACK; // خانه (5,4) سیاه
}

#endif