#ifndef PHASE7_H
#define PHASE7_H

#include <iostream>
#include <fstream>
#include <string>
#include <conio.h> // برای رفع خطای _getch
#include "Phase1.h"

using namespace std;

// نام فایل‌ها
const string saveFileName = "savegame.txt";
const string historyFileName = "history.txt";

//  تابع ذخیره وضعیت فعلی بازی
void saveGame(int board[8][8], int currentPlayer, char mode) {
    ofstream outFile(saveFileName);
    if (outFile.is_open()) {
        outFile << mode << endl;
        outFile << currentPlayer << endl;
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                outFile << board[i][j] << " ";
            }
            outFile << endl;
        }
        outFile.close();
    } else {
        cout << "\nError: Could not open file for saving!";
    }
}

//  تابع بارگذاری بازی ذخیره شده
bool loadGame(int board[8][8], int &currentPlayer, char &mode) {
    ifstream inFile(saveFileName);
    if (inFile.is_open()) {
        inFile >> mode;
        inFile >> currentPlayer;
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (!(inFile >> board[i][j])) return false;
            }
        }
        inFile.close();
        return true;
    }
    return false;
}

//  تابع ثبت امتیاز در تاریخچه
void saveToHistory(int blackScore, int whiteScore) {
    // استفاده از ios::app برای اضافه کردن به انتهای فایل
    ofstream histFile(historyFileName, ios::app); 
    if (histFile.is_open()) {
        histFile << "Black Piece: " << blackScore << " | White Piece: " << whiteScore << endl;
        histFile.flush(); // اطمینان از خروج داده‌ها از بافر به فایل
        histFile.close();
    } else {
        cout << "\nError: Could not write to history file!";
    }
}

// تابع نمایش تاریخچه (با کادربندی منظم)
void showHistory() {
    system("cls");
    ifstream histFile(historyFileName);
    string line;

    cout << "==================================" << endl;
    cout << "          GAME HISTORY            " << endl;
    cout << "==================================" << endl;

    if (histFile.is_open()) {
        int count = 0;
        while (getline(histFile, line)) {
            if (!line.empty()) {
                cout << " " << ++count << ". " << line << endl;
            }
        }
        if (count == 0) {
            cout << " No history recorded yet." << endl;
        }
        histFile.close();
    } else {
        cout << " No history file found. Finish a game first!" << endl;
    }

    cout << "==================================" << endl;
    cout << "\nPress any key to return to menu...";
    _getch(); // استفاده از آندرلاین برای هماهنگی با کامپایلر
}

#endif