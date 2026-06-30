#ifndef PHASE3_H
#define PHASE3_H

#include <conio.h>

// تابعی برای به روزرسانی مختصات نشانگر بر اساس ورودی کاربر
void updateCursor(char key, int &curX, int &curY) {
    switch (key) {
        case 'w': case 'W': // بالا
            if (curX > 0) curX--;
            break;
        case 's': case 'S': // پایین
            if (curX < 7) curX++;
            break;
        case 'a': case 'A': // چپ
            if (curY > 0) curY--;
            break;
        case 'd': case 'D': // راست
            if (curY < 7) curY++;
            break;
    }
}

#endif