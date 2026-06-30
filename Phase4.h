#ifndef PHASE4_H
#define PHASE4_H

#include "Phase1.h"

// تابع قرار دادن مهره و اعمال قوانین محاصره
bool placePiece(int board[8][8], int row, int col, int player, bool checkOnly = false) {
    if (board[row][col] != EMPTY) return false;

    int opponent = (player == BLACK) ? WHITE : BLACK;
    bool moveValid = false;

    // بررسی ۸ جهت مختلف
    int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

    for (int i = 0; i < 8; i++) {
        int r = row + dr[i];
        int c = col + dc[i];
        bool hasOpponentBetween = false;

        while (r >= 0 && r < 8 && c >= 0 && c < 8 && board[r][c] == opponent) {
            r += dr[i];
            c += dc[i];
            hasOpponentBetween = true;
        }

        if (hasOpponentBetween && r >= 0 && r < 8 && c >= 0 && c < 8 && board[r][c] == player) {
            moveValid = true;
            if (!checkOnly) {
                int flipR = row + dr[i];
                int flipC = col + dc[i];
                while (flipR != r || flipC != c) {
                    board[flipR][flipC] = player;
                    flipR += dr[i];
                    flipC += dc[i];
                }
            }
        }
    }

    if (moveValid && !checkOnly) board[row][col] = player;
    return moveValid;
}

#endif