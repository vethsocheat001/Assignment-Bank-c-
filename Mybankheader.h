
#ifndef MY_BANK_HEADER_H
#define MY_BANK_HEADER_H
#include <iostream>
#include <windows.h>
#include <MMsystem.h>
#include <conio.h>
#include <stdlib.h>
#include <sstream>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdio.h>
#include <iomanip>

using namespace std;

void delay(int milliseconds) {
    long pause;
    clock_t now, then;
    pause = milliseconds * (CLOCKS_PER_SEC / 1000);
    now = then = clock();
    while ((now - then) < pause) now = clock();
}

void gotoxy(int x, int y) {
    HANDLE hConsoleOutput;
    COORD coord;
    hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    coord.X = x; coord.Y = y;
    SetConsoleCursorPosition(hConsoleOutput, coord);
}

void cls() { 
    system("cls"); 
}
void foreColor(int color) {
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(handle, color | FOREGROUND_INTENSITY);
}

void DrawRectangle(int x, int y, int w, int h, int c = 7) {
    foreColor(c);
    for (int i = 0; i < w; i++) {
        gotoxy(x + i, y);       cout << (char)205;
        gotoxy(x + i, y + h + 1); cout << (char)205;
    }
    for (int i = 0; i < h; i++) {
        gotoxy(x - 1, y + i + 1); cout << (char)186;
        gotoxy(x + w, y + i + 1); cout << (char)186;
    }
    gotoxy(x - 1, y);           cout << (char)201;
    gotoxy(x + w, y);           cout << (char)187;
    gotoxy(x - 1, y + h + 1);   cout << (char)200;
    gotoxy(x + w, y + h + 1);   cout << (char)188;
}
// drawBoxSingleLine — ប្រអប់ single-line border
// char(196)=─  char(179)=│  char(218)=┌  char(191)=┐  char(192)=└  char(217)=┘
void drawBoxSingleLine(int x, int y, int w, int h, int color = 7) {
    foreColor(color);
    for (int i = 0; i < w; i++) {
        gotoxy(x + i, y);       printf("%c", 196);
        gotoxy(x + i, y + h + 1); printf("%c", 196);
    }
    for (int j = 0; j < h; j++) {
        gotoxy(x - 1, y + j + 1); printf("%c", 179);
        gotoxy(x + w, y + j + 1); printf("%c", 179);
    }
    gotoxy(x - 1, y);           printf("%c", 218);
    gotoxy(x + w, y);           printf("%c", 191);
    gotoxy(x - 1, y + h + 1);   printf("%c", 192);
    gotoxy(x + w, y + h + 1);   printf("%c", 217);
}

void HLine(int x, int y, int w, int color = 7, int line = 196) {
    foreColor(color);
    for (int i = 0; i < w; i++) { gotoxy(x + i, y); cout << (char)line; }
}

void VLine(int x, int y, int h, int color = 7, int line = 179) {
    foreColor(color);
    for (int i = 0; i < h; i++) { gotoxy(x - 1, y + i + 1); cout << (char)line; }
}

void drawBoxDoubleLineWithBG(int x, int y, int w, int h, int color) {
    foreColor(color);
    for (int i = 0; i < w; i++) {
        gotoxy(x + i, y);       printf("%c", 205);
        gotoxy(x + i, y + h + 1); printf("%c", 205);
    }
    for (int j = 0; j < h; j++) {
        gotoxy(x - 1, y + j + 1); printf("%c", 186);
        gotoxy(x + w, y + j + 1); printf("%c", 186);
    }
    gotoxy(x - 1, y);           printf("%c", 201);
    gotoxy(x + w, y);           printf("%c", 187);
    gotoxy(x - 1, y + h + 1);   printf("%c", 200);
    gotoxy(x + w, y + h + 1);   printf("%c", 188);
    for (int r = 0; r < h; r++)
        for (int c = 0; c < w; c++) { gotoxy(x + c, y + r + 1); printf(" "); }
}

void drawRec(int x, int y, int w, int h, string s) {
    gotoxy(x, y); cout << (char)218;
    for (int i = x+1; i < (w*2+x)-2; i++) { gotoxy(i, y); cout << (char)196; }
    cout << (char)191;
    int x_s = (x*2) - s.length()/2;
    int y_s = y + (h/2);
    gotoxy(x_s, y_s); cout << s;
    for (int i = y+1; i < h+y; i++) {
        gotoxy(x, i); cout << (char)179;
        gotoxy(x+(w*2)-2, i); cout << (char)179;
    }
    gotoxy(x, y+h); cout << (char)192;
    for (int i = x+1; i < (w*2+x)-2; i++) { gotoxy(i, y+h); cout << (char)196; }
    cout << (char)217;
}

void drawBoxSingleLineWithBG(int x, int y, int w, int h, int color) {
    foreColor(color);
    for (int i = 0; i < w; i++) {
        gotoxy(x+i, y);     printf("%c", 196);
        gotoxy(x+i, y+h+1); printf("%c", 196);
    }
    for (int j = 0; j < h; j++) {
        gotoxy(x-1, y+j+1); printf("%c", 179);
        gotoxy(x+w, y+j+1); printf("%c", 179);
    }
    gotoxy(x-1, y);     printf("%c", 218);
    gotoxy(x+w, y);     printf("%c", 191);
    gotoxy(x-1, y+h+1); printf("%c", 192);
    gotoxy(x+w, y+h+1); printf("%c", 217);
    for (int r = 0; r < h; r++)
        for (int c = 0; c < w; c++) { gotoxy(x+c, y+r+1); printf(" "); }
}

static int color = 1;
void showWelcomeScreen() {

    PlaySound(TEXT("Welcome To My Bank"), NULL, SND_FILENAME | SND_ASYNC);
    SetConsoleOutputCP(CP_UTF8);
    foreColor(2); gotoxy(20, 15); cout << "__        __   _                            "; delay(100);
    foreColor(3); gotoxy(20, 16); cout << "\\ \\      / /__| | ___ ___  _ __ ___   ___   "; delay(100);
    foreColor(4); gotoxy(20, 17); cout << " \\ \\ /\\ / / _ \\| |/ __/ _ \\| '_ ` _ \\ / _ \\  "; delay(100);
    foreColor(5); gotoxy(20, 18); cout << "  \\ V  V /  __/ | (_| (_) | | | | | |  __/  "; delay(100);
    foreColor(6); gotoxy(20, 19); cout << "   \\_/\\_/ \\___|_|\\___\\___/|_| |_| |_|\\___|  "; delay(100);
    foreColor(3); gotoxy(64, 15); cout << " _____     "; delay(100);
    foreColor(4); gotoxy(64, 16); cout << "|_   _|__  "; delay(100);
    foreColor(5); gotoxy(64, 17); cout << "  | |/ _ \\ "; delay(100);
    foreColor(6); gotoxy(64, 18); cout << "  | | (_) |"; delay(100);
    foreColor(7); gotoxy(64, 19); cout << "  |_|\\___/ "; delay(100);
    foreColor(2); gotoxy(77, 15); cout << " __  __       "; delay(100);
    foreColor(3); gotoxy(77, 16); cout << "|  \\/  |_   _ "; delay(100);
    foreColor(4); gotoxy(77, 17); cout << "| |\\/| | | | |"; delay(100);
    foreColor(5); gotoxy(77, 18); cout << "| |  | | |_| |"; delay(100);
    foreColor(6); gotoxy(77, 19); cout << "|_|  |_|\\__, |"; delay(100);
    foreColor(7); gotoxy(77, 20); cout << "        |___/ "; delay(100);
    foreColor(2); gotoxy(94, 15); cout << " ____              _    "; delay(100);
    foreColor(3); gotoxy(94, 16); cout << "| __ )  __ _ _ __ | | __"; delay(100);
    foreColor(4); gotoxy(94, 17); cout << "|  _ \\ / _` | '_ \\| |/ /"; delay(100);
    foreColor(5); gotoxy(94, 18); cout << "| |_) | (_| | | | |   < "; delay(100);
    foreColor(6); gotoxy(94, 19); cout << "|____/ \\__,_|_| |_|_|\\_\\"; delay(100);
    gotoxy(50, 24); foreColor(14);
    string prompt = ">-->>> Press any key to continue <<<--<";
    for (size_t i = 0; i < prompt.length(); i++) {
        foreColor(color); cout << prompt[i]; delay(50);
        color++; if (color == 16) color = 1;
    }
    getch();
}
void boxEmoji() {
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(46, 9); cout << " ╭────╮ ";
    gotoxy(46,10); cout << " │    │ ";
    gotoxy(46, 11); cout << " ╰────╯ ";
}

void Emoji() {
    SetConsoleOutputCP(CP_UTF8);
    foreColor(7); gotoxy(44, 7);
    cout << u8"📶🛜             🔒              20%🪫" << endl;
}

void time() {
    time_t y; time(&y); cout << ctime(&y) << endl;
}

void loginDesign() {
    SetConsoleOutputCP(CP_UTF8);
    foreColor(7);
    // Phone outer frame — matches original exactly
    gotoxy(40, 2);  cout << "╔════════════════════════════════════════════╗";
    gotoxy(40, 3);  cout << "║                                            ║";
    gotoxy(40, 4);  cout << "║  ○    ──────────                           ║";
    gotoxy(40, 5);  cout << "║                                            ║";
    gotoxy(40, 6);  cout << "║ ┌────────────────────────────────────────┐ ║";
    // screen content area rows 7-30
    for (int i = 7; i <= 30; i++) {
        gotoxy(40, i);
        cout << "║ │                                        │ ║";
    }
    gotoxy(40, 31); cout << "║ └────────────────────────────────────────┘ ║";
    gotoxy(40, 32); cout << "║                                            ║";
    gotoxy(40, 33); cout << "║                  ╭─────╮                   ║";
    gotoxy(40, 34); cout << "║                  │     │                   ║";
    gotoxy(40, 35); cout << "║                  ╰─────╯                   ║";
    gotoxy(40, 36); cout << "║                                            ║";
    gotoxy(40, 37); cout << "╚════════════════════════════════════════════╝";
    SetConsoleOutputCP(GetConsoleOutputCP());
}
void endDesign()
{
    // Play sound asynchronously
    PlaySound(TEXT("endingsound"), NULL, SND_FILENAME | SND_ASYNC);

    SetConsoleOutputCP(CP_UTF8);
    foreColor(2); gotoxy(20, 15); cout << " _____ _                 _     __   __          "; delay(100);
    foreColor(3); gotoxy(20, 16); cout << "|_   _| |__   __ _ _ __ | | __ \\ \\ / /__  _   _ "; delay(100);
    foreColor(4); gotoxy(20, 17); cout << "  | | | '_ \\ / _` | '_ \\| |/ /  \\ V / _ \\| | | |"; delay(100);
    foreColor(5); gotoxy(20, 18); cout << "  | | | | | | (_| | | | |   <    | | (_) | |_| |"; delay(100);
    foreColor(6); gotoxy(20, 19); cout << "  |_| |_| |_|\\__,_|_| |_|_|\\_\\   |_|\\___/ \\__,_|"; delay(100);

    foreColor(2); gotoxy(70, 15); cout << " _____          "; delay(100);
    foreColor(3); gotoxy(70, 16); cout << "|  ___|__  _ __ "; delay(100);
    foreColor(4); gotoxy(70, 17); cout << "| |_ / _ \\| '__|"; delay(100);
    foreColor(5); gotoxy(70, 18); cout << "|  _| (_) | |   "; delay(100);
    foreColor(6); gotoxy(70, 19); cout << "|_|  \\___/|_|   "; delay(100);
      
    foreColor(2); gotoxy(15, 21); cout << " _   _     _              "; delay(100);
    foreColor(3); gotoxy(15, 22); cout << "| | | |___(_)_ __   __ _ "; delay(100);
    foreColor(4); gotoxy(15, 23); cout << "| | | / __| | '_ \\ / _` |"; delay(100);
    foreColor(5); gotoxy(15, 24); cout << "| |_| \\__ \\ | | | | (_| |"; delay(100);
    foreColor(6); gotoxy(15, 25); cout << " \\___/|___/_|_| |_|\\__, |"; delay(100);
    foreColor(7); gotoxy(15, 26); cout << "                   |___/ "; delay(100);
   
    foreColor(2); gotoxy(42, 21); cout << "  ___             "; delay(100);
    foreColor(3); gotoxy(42, 22); cout << " / _ \\ _   _ _ __ "; delay(100);
    foreColor(4); gotoxy(42, 23); cout << "| | | | | | | '__|"; delay(100);
    foreColor(5); gotoxy(42, 24); cout << "| |_| | |_| | |   "; delay(100);
    foreColor(6); gotoxy(42, 25); cout << " \\___/ \\__,_|_|   "; delay(100);
                                                                                                                
    foreColor(2); gotoxy(62, 21); cout << " ____            _                  "; delay(100);
    foreColor(3); gotoxy(62, 22); cout << "/ ___| _   _ ___| |_ ___ _ __ ___  "; delay(100);
    foreColor(4); gotoxy(62, 23); cout << "\\___ \\| | | / __| __/ _ \\ '_ ` _ \\ "; delay(100);
    foreColor(5); gotoxy(62, 24); cout << " ___) | |_| \\__ \\ ||  __/ | | | | |"; delay(100);
    foreColor(6); gotoxy(62, 25); cout << "|____/ \\__, |___/\\__\\___|_| |_| |_|"; delay(100);
    foreColor(7); gotoxy(62, 26); cout << "       |___/                        "; delay(100);
}

#endif
