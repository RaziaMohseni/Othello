#ifndef PHASE6_H
#define PHASE6_H

#include "Phase1.h"
#include "Phase4.h" // برای استفاده از تابع placePiece جهت چک کردن حرکت مجاز

// تابعی که تصمیم می‌گیرد ربات کجا حرکت کند
bool playRobotTurn(int board[8][8], int &robotX, int &robotY, int player) {
    // بررسی تمام خانه‌های جدول
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            // اگر حرکت در این خانه برای ربات مجاز باشد (بدون گذاشتن واقعی مهره)
            if (placePiece(board, i, j, player, true)) {
                robotX = i;
                robotY = j;
                return true; // مختصات پیدا شد
            }
        }
    }
    return false; // حرکتی پیدا نشد
}

#endif