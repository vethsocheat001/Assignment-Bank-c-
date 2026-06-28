// include guard
#ifndef AUTH_H
#define AUTH_H

#include "User.h"
#include "UI.h"
#include "TransactionLog.h"
#include "Mybankheader.h"

extern UINT originalCP;
void userMenu(UserList& users, string& currentUser);

void registerAccount(UserList& users, string& currentUser) {
    cls();
    SetConsoleOutputCP(originalCP);
    DrawRectangle(40, 3, 60, 32, 7);
    gotoxy(50,  5); foreColor(3); cout << R"(  ____            _     _            _   )";
    gotoxy(50,  6); foreColor(3); cout << R"( |  _ \ ___  __ _(_) __| | ___  __ _| |_ )";
    gotoxy(50,  7); foreColor(3); cout << R"( | |_) / _ \/ _` | |/ _` |/ _ \/ _` | __|)";
    gotoxy(50,  8); foreColor(3); cout << R"( |  _ <  __/ (_| | | (_| |  __/ (_| | |_ )";
    gotoxy(50,  9); foreColor(3); cout << R"( |_| \_\___|\__, |_|\__,_|\___|\_\__,_|\__|)";
    gotoxy(50, 10); foreColor(3); cout << R"(            |___/                         )";
    gotoxy(57, 12); foreColor(2); cout << " REGISTER NEW ACCOUNT ";

    SetConsoleOutputCP(CP_UTF8);
    gotoxy(48, 14); foreColor(6);
    cout << u8"  Rules: 3-20 chars  •  a-z 0-9 ";
    SetConsoleOutputCP(originalCP);

    string username;
    while (true) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50, 14); foreColor(1); cout << u8"\U0001F464 Username";
        SetConsoleOutputCP(originalCP);
        drawBoxSingleLine(48, 15, 45, 1, 1);
        gotoxy(50, 16); foreColor(4); cout << " > "; foreColor(7);

        username = inputUsername(20);
        username = normalizeUsername(username); 

        if (!isValidUsername(username)) {
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(50, 18); foreColor(4);
            cout << u8"\u274c Must be 3-20 chars (a-z, 0-9, _). Try again.";
            SetConsoleOutputCP(originalCP);
            delay(1200);
            gotoxy(50, 18); cout << string(52, ' ');
            gotoxy(50, 16); cout << string(25, ' ');
            continue;
        }
        if (isReservedUsername(username)) {
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(50, 18); foreColor(4);
            cout << u8"\u274c Reserved name! Choose a different username.";
            SetConsoleOutputCP(originalCP);
            delay(1200);
            gotoxy(50, 18); cout << string(52, ' ');
            gotoxy(50, 16); cout << string(25, ' ');
            continue;
        }
        if (users.userExists(username)) {
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(50, 18); foreColor(4);
            cout << u8"\u274c Username already taken! Try another.";
            SetConsoleOutputCP(originalCP);
            delay(1200);
            gotoxy(50, 18); cout << string(52, ' ');
            gotoxy(50, 16); cout << string(25, ' ');
            continue;
        }
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50, 18); foreColor(2); cout << u8"\u2713 Username available!";
        SetConsoleOutputCP(originalCP);
        delay(600);
        gotoxy(50, 18); cout << string(30, ' ');
        break;
    }

    string password;
    while (true) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50, 19); foreColor(1); cout << u8"\U0001F512 Password (min 6 chars)";
        SetConsoleOutputCP(originalCP);
        drawBoxSingleLine(48, 20, 45, 1, 1);
        gotoxy(50, 21); foreColor(4); cout << " > "; foreColor(7);
        password = inputPassword();

        if ((int)password.length() < 6) {
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(50, 23); foreColor(4);
            cout << u8"\u274c Too short! Minimum 6 characters.";
            SetConsoleOutputCP(originalCP);
            delay(1000);
            gotoxy(50, 23); cout << string(40, ' ');
            gotoxy(50, 21); cout << string(25, ' ');
            continue;
        }
        break;
    }

    string confirm;
    while (true) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50, 23); foreColor(1); cout << u8"\U0001F512 Confirm Password";
        SetConsoleOutputCP(originalCP);
        drawBoxSingleLine(48, 24, 45, 1, 1);
        gotoxy(50, 25); foreColor(4); cout << " > "; foreColor(7);
        confirm = inputPassword();

        if (confirm != password) {
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(50, 27); foreColor(4);
            cout << u8"\u274c Passwords do not match! Try again.";
            SetConsoleOutputCP(originalCP);
            delay(1000);
            gotoxy(50, 27); cout << string(42, ' ');
            gotoxy(50, 25); cout << string(25, ' ');
            continue;
        }
        break;
    }

    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50, 28); foreColor(3); cout << u8"\U0001F600 Press any key to pick your emoji...";
    SetConsoleOutputCP(originalCP);
    getch(); cls();

    int pos = emojiMenu();
    string emoji = getEmojiSymbol(pos);

    users.addUser(username, password, emoji, 500.0);
    users.saveToFile("users.bin");

    currentUser = username;

    cls();
    DrawRectangle(44, 5, 52, 18, 2);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(57,  7); foreColor(2); cout << u8"\u2705 Registration Successful!";
    SetConsoleOutputCP(originalCP);
    drawBoxSingleLine(50,  9, 38, 8, 7);
    SetConsoleOutputCP(CP_UTF8);
    printEmojiAt(52, 11, emoji, 5);
    SetConsoleOutputCP(originalCP);
    gotoxy(58, 11); foreColor(3); cout << username;
    gotoxy(52, 13); foreColor(6); cout << "Starting balance : "; foreColor(10); cout << "$500.00";
    gotoxy(52, 15); foreColor(6); cout << "Username         : "; foreColor(7);  cout << username;
    gotoxy(52, 17); foreColor(6); cout << "Auto-login       : "; foreColor(2);  cout << "YES";
    drawBoxSingleLine(50, 19, 38, 1, 7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(52, 20); foreColor(14);
    cout << u8"\u26a1 Logging you in automatically...";
    SetConsoleOutputCP(originalCP);
    getch();delay(1400); cls();
}

void login(UserList& users, string& currentUser) {
    string username, password;
    int attempts = 0;

    cls();
    SetConsoleOutputCP(originalCP);
    DrawRectangle(50, 5, 50, 31, 7);
    gotoxy(60,  6); foreColor(2); cout << R"(    __                _     )";
    gotoxy(60,  7); foreColor(2); cout << R"(   / /   ____  ____ _(_)___ )";
    gotoxy(60,  8); foreColor(2); cout << R"(  / /   / __ \/ __ `/ / __ \)";
    gotoxy(60,  9); foreColor(2); cout << R"( / /___/ /_/ / /_/ / / / / /)";
    gotoxy(60, 10); foreColor(2); cout << R"(/_____/\____/\__, /_/_/ /_/ )";
    gotoxy(60, 11); foreColor(2); cout << R"(           /____/          )";

    drawBoxSingleLine(54, 15, 42, 1, 1);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(60, 14); foreColor(3); cout << u8"👤 Username ";
    SetConsoleOutputCP(originalCP);
    gotoxy(60, 16); foreColor(7); cout << " > ";
    getline(cin, username); username = normalizeUsername(username);

    if (!users.userExists(username)) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(60, 28); foreColor(4); cout << u8"⚠️  Account not found!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    UserNode* user = users.findUser(username);

    if (user->isLocked) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(57, 25); foreColor(4); cout << u8"🔒 This account is LOCKED by Admin.";
        gotoxy(57, 27); foreColor(7); cout << "Contact admin to unlock.";
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    while (attempts < 3) {
        password = "";
        SetConsoleOutputCP(originalCP);
        drawBoxSingleLine(54, 21, 42, 1, 1);
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(60, 20); foreColor(3); cout << u8"🔒 Enter Password ";
        SetConsoleOutputCP(originalCP);
        gotoxy(56, 22); cout << string(40, ' ');
        gotoxy(56, 22);
        password = inputPassword();

        if (users.checkPassword(user, password)) {
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(60, 26); foreColor(2); cout << u8"⌛ Loading...";
            SetConsoleOutputCP(originalCP);
            drawBoxSingleLine(54, 27, 42, 1, 1);
            for (int i = 54; i <= 95; i++) {
                gotoxy(i, 28); foreColor(7); cout << (char)219; delay(70); // char(219)=█ block character — loading bar
            }
            delay(300);
            drawBoxSingleLine(60, 32, 30, 1, 1);
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(66, 33); foreColor(10); cout << u8"✅ Login success!";
            SetConsoleOutputCP(originalCP);
            delay(500);

            user->lastLoginDate = nowStr();
            users.applyMonthlyInterest(user);
            users.saveToFile("users.bin");

            currentUser = username;
            getch(); cls();
            userMenu(users, currentUser);
            return;
        } else {
            attempts++;
            drawBoxSingleLine(54, 27, 42, 1, 1);
            gotoxy(60, 28); foreColor(4);
            cout << "Incorrect password (" << attempts << "/3)";
            delay(900);
        }
    }

    user->isLocked = true;
    users.saveToFile("users.bin");

    drawBoxSingleLine(60, 32, 30, 1, 1);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(60, 33); foreColor(12); cout << u8"🔒 Account locked after 3 failed attempts!";
    SetConsoleOutputCP(originalCP);
    getch(); cls();
}

void resetPassword(UserList& users) {
    cls();
    SetConsoleOutputCP(originalCP);
    DrawRectangle(40, 3, 60, 28, 7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(52, 5); foreColor(3); cout << u8"🔑 RESET PASSWORD";

    drawBoxSingleLine(48, 10, 45, 1, 1);
    gotoxy(50, 9); foreColor(1); cout << "Enter username: ";
    SetConsoleOutputCP(originalCP);
    string username;
    gotoxy(50, 11); foreColor(7);
    getline(cin, username); username = normalizeUsername(username);

    if (!users.userExists(username)) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(55, 16); foreColor(4); cout << u8"❌ Account not found!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    UserNode* user = users.findUser(username);

    drawBoxSingleLine(48, 15, 45, 1, 1);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50, 14); foreColor(1); cout << "Enter CURRENT password: ";
    SetConsoleOutputCP(originalCP);
    gotoxy(50, 16); foreColor(7);
    string oldPw = inputPassword();
    if (!users.checkPassword(user, oldPw)) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(55, 20); foreColor(4); cout << u8"❌ Current password incorrect!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    drawBoxSingleLine(48, 19, 45, 1, 1);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50, 18); foreColor(1); cout << "Enter NEW password (min 6): ";
    SetConsoleOutputCP(originalCP);
    gotoxy(50, 20); foreColor(7);
    string newPw = inputPassword();

    if (newPw.length() < 6) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(55, 24); foreColor(4); cout << u8"❌ Must be at least 6 characters!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    drawBoxSingleLine(48, 22, 45, 1, 1);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50, 21); foreColor(1); cout << "Confirm NEW password: ";
    SetConsoleOutputCP(originalCP);
    gotoxy(50, 23); foreColor(7);
    string confirm = inputPassword();
    if (confirm != newPw) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(55, 26); foreColor(4); cout << u8"❌ Passwords do not match!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    users.setPassword(user, newPw);
    users.saveToFile("users.bin");

    SetConsoleOutputCP(CP_UTF8);
    gotoxy(55, 26); foreColor(2); cout << u8"✅ Password reset successfully!";
    SetConsoleOutputCP(originalCP);
    gotoxy(50, 28); foreColor(7); cout << "Press any key to continue...";
    getch();
}

#endif 
