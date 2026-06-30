/****************************************************************************
 * ***************OTHELLO***************************************************
 */
#include <iostream>
#include <conio.h>
#include <windows.h>
#include "Phase1.h"
#include "Phase2.h"
#include "Phase3.h"
#include "Phase4.h"
#include "Phase5.h"
#include "Phase6.h"
#include "Phase7.h"

using namespace std;

//  معرفی توابع
void showMenu();
void runGame(bool isNewGame, int loadedBoard[8][8] = NULL, int loadedPlayer = BLACK, char loadedMode = '1');
void showHelp();

int main() {
    char choice;
    bool keepRunning = true;

    while (keepRunning) {
        showMenu();
        choice = _getch();

        switch (choice) {
            case '1': // شروع بازی جدید
                runGame(true);
                break;

            case '2': // بارگذاری بازی 
                {
                    int b[8][8];
                    int p;
                    char m;
                    if (loadGame(b, p, m)) {
                        cout << "\nGame Loaded Successfully! Press any key...";
                        _getch();
                        runGame(false, b, p, m);
                    } else {
                        cout << "\nNo saved game found!";
                        _getch();
                    }
                }
                break;

            case '3': // راهنما
                showHelp();
                break;

            case '4': // تاریخچه 
                showHistory();
                break;

            case '5': // خروج
                cout << "\nGoodbye!";
                keepRunning = false;
                break;
        }
    }
    return 0;
}

void showMenu() {
    system("cls");
    cout <<"          The Othello Game"<< endl;
    cout << "==================================" << endl; // کادربندی درخواستی شما
    cout << "1. New Game" << endl;
    cout << "2. Load Game (Bonus)" << endl;
    cout << "3. Help" << endl;
    cout << "4. Game History (Phase 7)" << endl;
    cout << "5. Exit" << endl;
    cout << "==================================" << endl;
    cout << "Please press a number (1-5): ";
}

void showHelp() {
    system("cls");
    cout << "--- Game Help ---" << endl;
    cout << "1. Use W-A-S-D to move the cursor [ ]." << endl;
    cout << "2. Press ENTER to place your piece." << endl;
    cout << "3. Press 'L' to Save your game at any time." << endl;
    cout << "4. Press ESC to quit to main menu." << endl;
    cout << "\nPress any key to go back.";
    _getch();
}

void runGame(bool isNewGame, int loadedBoard[8][8], int loadedPlayer, char loadedMode) {
    int board[8][8];
    int currentPlayer;
    char mode;

    if (isNewGame) {
        system("cls");
        cout << "1. Single Player (vs Robot)\n2. Two Players\nSelect mode: ";
        mode = _getch();
        initializeBoard(board);
        currentPlayer = BLACK;
    } else {
        for(int i=0; i<8; i++) for(int j=0; j<8; j++) board[i][j] = loadedBoard[i][j];
        currentPlayer = loadedPlayer;
        mode = loadedMode;
    }

    int curX = 3, curY = 3;
    int blackScore, whiteScore;
    bool inGame = true;

    while (inGame) {
        system("cls");
        countScore(board, blackScore, whiteScore);
        
        // کادربندی اطلاعات بازی بین علامت‌های مساوی 
        cout << "==================================" << endl;
        cout << " SCORE ->  BLACK: " << blackScore << "  WHITE: " << whiteScore << endl; //
        cout << " CURRENT TURN: " << (currentPlayer == BLACK ? "BLACK (B)" : "WHITE (W)") << endl; //
        cout << " (Press 'L' to Save | ESC to Menu)" << endl; //
        cout << "==================================" << endl;
        
        printBoard(board, curX, curY);

        // منطق نوبت ربات
        if (mode == '1' && currentPlayer == WHITE) {
            cout << "\nRobot is thinking...";
            Sleep(1000);
            int rx, ry;
            if (playRobotTurn(board, rx, ry, WHITE)) {
                placePiece(board, rx, ry, WHITE);
            }
            currentPlayer = BLACK;
        } 
        // منطق نوبت انسان
        else {
            char key = _getch();
            updateCursor(key, curX, curY);

            if (key == 13) { // Enter
                if (placePiece(board, curX, curY, currentPlayer)) {
                    currentPlayer = (currentPlayer == BLACK) ? WHITE : BLACK;
                } else {
                    cout << "\a"; // بوق خطا
                }
            }
            else if (key == 'l' || key == 'L') { // Save
                saveGame(board, currentPlayer, mode);
                cout << "\nGame Saved Successfully!";
                Sleep(800);
            }
            else if (key == 27) inGame = false; // ESC
        }

        // بررسی پایان بازی و ثبت تاریخچه
        if (!canMove(board, BLACK) && !canMove(board, WHITE)) {
            system("cls");
            printBoard(board, -1, -1);
            
            cout << "\n==================================" << endl;
            cout << "          !!! GAME OVER !!!" << endl;
            countScore(board, blackScore, whiteScore);
            saveToHistory(blackScore, whiteScore); // ثبت در تاریخچه 
            
            cout << " Final Score - BLACK: " << blackScore << " WHITE: " << whiteScore << endl;
            if (blackScore > whiteScore) cout << " Winner: BLACK!" << endl;
            else if (whiteScore > blackScore) cout << " Winner: WHITE!" << endl;
            else cout << " It's a DRAW!" << endl;
            cout << "==================================" << endl;
            
            cout << "\nPress any key to return to menu...";
            _getch();
            inGame = false;
        }
    }
}