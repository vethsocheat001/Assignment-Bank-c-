// include guard
#ifndef UI_H
#define UI_H


#include "Mybankheader.h"
#include <string>
using namespace std;

extern UINT originalCP;

void printEmojiAt(int x, int y, const string& emoji, int color) {
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(x, y);
    foreColor(color);
    cout << emoji;
    SetConsoleOutputCP(originalCP);
}

string getEmojiSymbol(int pos) {
    switch (pos) {
        case 1: return u8"\U0001F468"; // 👨
        case 2: return u8"\U0001F469"; // 👩
        case 3: return u8"\U0001F466"; // 👦
        case 4: return u8"\U0001F467"; // 👧
        case 5: return u8"\U0001F476"; // 👶
        case 6: return u8"\U0001F9D3"; // 🧓
        case 7: return u8"\U0001F474"; // 👴
        case 8: return u8"\U0001F475"; // 👵
    }
    return "?";
}

int emojiMenu() {
    SetConsoleOutputCP(CP_UTF8);
    int x = 1;
    int op;

    do {
        system("cls");
        foreColor(1);
        gotoxy(47, 10); cout << "Enter your Emoji for you" << endl;
        gotoxy(47, 11); cout << "--------------------------" << endl;

        // បង្ហាញ emoji ទាំងអស់
        printEmojiAt(50, 12, u8"\U0001F468", 7);
        printEmojiAt(54, 12, u8"\U0001F469", 7);
        printEmojiAt(58, 12, u8"\U0001F466", 7);
        printEmojiAt(62, 12, u8"\U0001F467", 7);
        printEmojiAt(50, 14, u8"\U0001F476", 7);
        printEmojiAt(54, 14, u8"\U0001F9D3", 7);
        printEmojiAt(58, 14, u8"\U0001F474", 7);
        printEmojiAt(62, 14, u8"\U0001F475", 7);

        // Highlight ដែលបានជ្រើស
        switch (x) {
            case 1: printEmojiAt(50, 12, u8"\U0001F468", 5); break;
            case 2: printEmojiAt(54, 12, u8"\U0001F469", 5); break;
            case 3: printEmojiAt(58, 12, u8"\U0001F466", 5); break;
            case 4: printEmojiAt(62, 12, u8"\U0001F467", 5); break;
            case 5: printEmojiAt(50, 14, u8"\U0001F476", 5); break;
            case 6: printEmojiAt(54, 14, u8"\U0001F9D3", 5); break;
            case 7: printEmojiAt(58, 14, u8"\U0001F474", 5); break;
            case 8: printEmojiAt(62, 14, u8"\U0001F475", 5); break;
        }

        op = getch();
        if (op == 0 || op == 224) op = getch();

        switch (op) {
            case 72: if (x >= 5) x -= 4; break;  // ↑
            case 80: if (x <= 4) x += 4; break;  // ↓
            case 75: x--; if (x < 1) x = 8; break; // ←
            case 77: x++; if (x > 8) x = 1; break; // →
        }
    } while (op != 13);

    SetConsoleOutputCP(originalCP);
    return x;
}

string inputUsername(int maxLen = 20) {
    string name;
    SetConsoleOutputCP(originalCP);
    int startX = 0, startY = 0;
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hCon, &csbi);
    startX = csbi.dwCursorPosition.X;
    startY = csbi.dwCursorPosition.Y;

    while (true) {
        char ch = _getch();

        if (ch == 13) {
            if ((int)name.length() >= 3 && name.front() != ' ' && name.back() != ' ')
                break;
            continue;
        }

        // Backspace
        if (ch == 8) {
            if (!name.empty()) {
                name.pop_back();
                int cx = startX + (int)name.length();
                gotoxy(cx, startY); cout << "  ";
            }
        }

        else if ((isalnum((unsigned char)ch) || ch == '_' || ch == ' ')
                 && (int)name.length() < maxLen) {

            if (ch == ' ' && name.empty()) { /* ignore */ }
            // no double space
            else if (ch == ' ' && !name.empty() && name.back() == ' ') { /* ignore */ }
            else {
                char lower = (char)tolower((unsigned char)ch);
                name += lower;
                gotoxy(startX + (int)name.length() - 1, startY);
                foreColor(7); cout << lower;
            }
        }

        int hintX = startX + maxLen + 3;
        gotoxy(hintX, startY);
        SetConsoleOutputCP(CP_UTF8);
        // count non-space chars for length check
        int nonSpace = 0;
        for (char c : name) if (c != ' ') nonSpace++;
        if (name.empty()) {
            foreColor(7); cout << "                    ";
        } else if ((int)name.length() < 3 || nonSpace < 2) {
            foreColor(4); cout << u8"\u2717 min 3 chars";
        } else if (name.back() == ' ') {
            foreColor(14); cout << u8"\u23ce press enter... ";
        } else {
            foreColor(2); cout << u8"\u2713 ok     ";
        }
        SetConsoleOutputCP(originalCP);

        gotoxy(startX + (int)name.length(), startY);
    }

    // clear hint
    int hintX = startX + maxLen + 3;
    gotoxy(hintX, startY); cout << "                    ";
    gotoxy(startX + (int)name.length(), startY);

    return name;
}

string inputPassword() {
    string pw;
    char ch;
    while (true) {
        ch = _getch();
        if (ch == 13) break;
        if (ch == 8) {
            if (!pw.empty()) {
                cout << "\b \b";
                pw.pop_back();
            }
        } else {
            cout << "*";
            pw += ch;
        }
    }
    return pw;
}

#endif // UI_H
