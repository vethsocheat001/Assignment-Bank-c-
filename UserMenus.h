// include guard
#ifndef USER_MENUS_H
#define USER_MENUS_H


#include "User.h"
#include "UI.h"
#include "Auth.h"
#include "Banking.h"
#include "TransactionLog.h"
#include "Mybankheader.h"
#include <fstream>

extern UINT originalCP;

static const string SESSION_FILE = "session.dat";

void saveSession(const string& username) {
    ofstream f(SESSION_FILE);
    if (f) f << username;
    f.close();
}

string loadSession() {
    ifstream f(SESSION_FILE);
    string username;
    if (f) getline(f, username);
    f.close();
    return username;
}

void clearSession() {
    ofstream f(SESSION_FILE, ios::trunc);
    f.close();
}

void userMenu(UserList& users, string& currentUser) {
    UserNode* current = users.findUser(currentUser);
    if (!current) return;

    saveSession(currentUser);

    do {
        current = users.findUser(currentUser);
        if (!current) return;

        cls();
        loginDesign();
        Emoji();
        SetConsoleOutputCP(originalCP);

        gotoxy(48, 8); foreColor(3); cout << "  Welcome to Bank System";

        // emoji + user info block rows 8-12
        gotoxy(47,  9); boxEmoji();
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(49, 10); foreColor(2); cout << current->emoji;
        SetConsoleOutputCP(originalCP);
        gotoxy(55,  9); foreColor(4); cout << "ID   : "; foreColor(5); cout << current->accountId;
        gotoxy(55, 10); foreColor(4); cout << "Name : "; foreColor(3); cout << currentUser;
        gotoxy(55, 11); foreColor(4); cout << "Bal  : "; foreColor(2);
        cout << "$" << fixed << setprecision(2) << current->balance;
        gotoxy(55, 12); foreColor(4); cout << "Rate : "; foreColor(6);
        cout << (globalInterestRate()*100) << "%/mo";

        // divider
        gotoxy(44, 13); foreColor(8);
        for (int _d=0; _d<38; _d++) cout << (char)196;

        // lock warning
        if (current->isLocked) {
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(47, 14); foreColor(4); cout << u8"🔒 LOCKED — contact admin";
            SetConsoleOutputCP(originalCP);
        }

        // time bottom of screen
        gotoxy(44, 28); foreColor(8);
        for (int _d=0; _d<38; _d++) cout << (char)196;
        gotoxy(44, 29); foreColor(8); time_t _t; time(&_t);
        char _tb[32]; strftime(_tb,sizeof(_tb),"%a %d %b %Y  %H:%M:%S",localtime(&_t));
        cout << "  " << _tb;

        int x=0; char opt;
        do {
        	SetConsoleOutputCP(CP_UTF8);
            gotoxy(47,15); foreColor(x==0?14:7); cout << (x==0?" » ":"   ") << "Check Balance    ";
            gotoxy(47,17); foreColor(x==1?14:7); cout << (x==1?" » ":"   ") << "Deposit Money    ";
            gotoxy(47,19); foreColor(x==2?14:7); cout << (x==2?" » ":"   ") << "Withdraw Money   ";
            gotoxy(47,21); foreColor(x==3?14:7); cout << (x==3?" » ":"   ") << "Transfer Money   ";
            gotoxy(47,23); foreColor(x==4?14:7); cout << (x==4?" » ":"   ") << "Transaction Hist.";
            gotoxy(47,25); foreColor(x==5?14:7); cout << (x==5?" » ":"   ") << "My Settings      ";
            gotoxy(47,27); foreColor(x==6? 4:7); cout << (x==6?" » ":"   ") << "Logout           ";
			SetConsoleOutputCP(originalCP);
            opt = getch();
            if (opt==0||opt==224) opt=getch();
            if (opt==72) { x--; if(x<0) x=6; }
            if (opt==80) { x++; if(x>6) x=0; }
        } while (opt != 13);

        cls();
        // block banking if locked
        if (current->isLocked && x >= 1 && x <= 3) {
            SetConsoleOutputCP(CP_UTF8);
            DrawRectangle(40,3,60,12,7);
            gotoxy(50,8); foreColor(4); cout << u8"🔒 Account is LOCKED. Contact admin.";
            SetConsoleOutputCP(originalCP);
            gotoxy(50,12); foreColor(7); cout << "Press any key..."; getch(); cls();
            continue;
        }

        switch(x) {
            case 0: showBalance(users, currentUser);    break;
            case 1: depositMoney(users, currentUser);   break;
            case 2: withdrawMoney(users, currentUser);  break;
            case 3: transferMoney(users, currentUser);  break;
            case 4: txLog.showHistory(currentUser);     break;
            case 5: userSettings(users, currentUser);   break;
            case 6:
                SetConsoleOutputCP(CP_UTF8);
                gotoxy(47,20); cout << u8"👋 Logging out...";
                SetConsoleOutputCP(originalCP);
                delay(600); cls();
                currentUser = "";
                clearSession();
                return;
        }
    } while (true);
}

void userAccountMenu(UserList& users, string& currentUser) {
    do {
        cls(); loginDesign(); Emoji();
        SetConsoleOutputCP(CP_UTF8);
        // title inside phone screen
        gotoxy(50,  9); foreColor(2); cout << u8"🏦 BANK SYSTEM — RUPP";
        SetConsoleOutputCP(originalCP);
        gotoxy(44, 10); foreColor(8); for(int _i=0;_i<38;_i++) cout<<(char)196;
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(52, 11); foreColor(3); cout << u8"👤 USER ACCOUNT";
        SetConsoleOutputCP(originalCP);
        gotoxy(44, 12); foreColor(8); for(int _i=0;_i<38;_i++) cout<<(char)196;
        // time
        gotoxy(44, 28); foreColor(8); for(int _i=0;_i<38;_i++) cout<<(char)196;
        gotoxy(44, 29); foreColor(8);
        time_t _t2; time(&_t2);
        char _tb2[32]; strftime(_tb2,sizeof(_tb2),"%a %d %b %Y  %H:%M:%S",localtime(&_t2));
        cout << "  " << _tb2;

        int x=0; char opt;
        do {
            gotoxy(49,15); foreColor(x==0?14:7); cout << (x==0?" > ":"   ") << "Register Account";
            gotoxy(49,18); foreColor(x==1?14:7); cout << (x==1?" > ":"   ") << "Login           ";
            gotoxy(49,21); foreColor(x==2?14:7); cout << (x==2?" > ":"   ") << "Reset Password  ";
            gotoxy(49,24); foreColor(x==3? 4:7); cout << (x==3?" > ":"   ") << "Exit            ";

            opt = getch();
            if (opt==0||opt==224) opt=getch();
            if (opt==72) { x--; if(x<0) x=3; }
            if (opt==80) { x++; if(x>3) x=0; }
        } while (opt != 13);

        cls();
        switch(x) {
            case 0: registerAccount(users, currentUser); if (!currentUser.empty()) { userMenu(users, currentUser); } break;
            case 1: login(users, currentUser); break;
            case 2: resetPassword(users);      break;
            case 3:
                SetConsoleOutputCP(CP_UTF8);
                endDesign();
                users.saveToFile("users.bin");
                txLog.saveToFile("transactions.bin");
                getch(); exit(0);
        }
    } while (true);
}

void userMain(UserList& users) {
    string currentUser = "";

    // ── Auto-resume session ───────────────────────────────
    {
        string saved = loadSession();
        if (!saved.empty()) {
            UserNode* u = users.findUser(saved);
            if (u && !u->isLocked) {
                cls();
                DrawRectangle(44, 10, 50, 12, 7);
                gotoxy(57, 15); foreColor(3);
                SetConsoleOutputCP(CP_UTF8);
                cout << u8"👋 Welcome back, " << saved << "!";
                SetConsoleOutputCP(originalCP);
                gotoxy(57, 17); foreColor(7);
                cout << "Resuming your session...";
                getch();delay(1200); cls();

                u->lastLoginDate = nowStr();
                users.applyMonthlyInterest(u);
                users.saveToFile("users.bin");

                currentUser = saved;
                userMenu(users, currentUser);
                // falls through to userAccountMenu after logout
            } else if (u && u->isLocked) {
                clearSession();
            }
        }
    }

    // Normal flow — show account menu
    userAccountMenu(users, currentUser);
}

#endif // USER_MENUS_H
