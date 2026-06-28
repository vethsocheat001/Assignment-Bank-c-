// include guard
#ifndef BANKING_H
#define BANKING_H

#include "User.h"
#include "UI.h"
#include "TransactionLog.h"
#include "Mybankheader.h"

extern UINT originalCP;

const double DAILY_LIMIT    = 2000.0;
const double TRANSFER_LIMIT = 2000.0;
const double MIN_DEPOSIT    =    1.0;
const double MIN_BAL_WARN   =   50.0;
const double CONFIRM_AMOUNT =  500.0;  

static bool verifyPassword(UserList& users, UserNode* u, int boxY) {
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(48, boxY); foreColor(6);
    cout << u8"\U0001F512 Enter your password to confirm:";
    SetConsoleOutputCP(originalCP);
    drawBoxSingleLine(48, boxY+1, 45, 1, 1);
    gotoxy(50, boxY+2); foreColor(4); cout << " > "; foreColor(7);
    string pw = inputPassword();
    if (!users.checkPassword(u, pw)) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50, boxY+4); foreColor(4); cout << u8"\u274c Wrong password! Action cancelled.";
        SetConsoleOutputCP(originalCP);
        delay(1400); return false;
    }
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50, boxY+4); foreColor(2); cout << u8"\u2705 Password verified!";
    SetConsoleOutputCP(originalCP);
    delay(600);
    return true;
}

static void checkMinBalance(UserNode* u) {
    if (u->balance >= 0 && u->balance <= MIN_BAL_WARN) {
        SetConsoleOutputCP(CP_UTF8);
        foreColor(14);
        cout << u8"\n  \u26a0\ufe0f  WARNING: Balance is low ($" << u->balance << ")!\n";
        SetConsoleOutputCP(originalCP);
        delay(1200);
    }
}
static void profile(){
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(47,7); cout << " ╭────╮ ";
    gotoxy(47,8); cout << " │    │ ";
    gotoxy(47,9); cout << " ╰────╯ ";
}

static bool confirmAction(const string& msg) {
    cls(); DrawRectangle(44, 8, 50, 12, 4);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(52, 10); foreColor(14); cout << u8"⚠️  CONFIRM";
    SetConsoleOutputCP(originalCP);
    gotoxy(48, 12); foreColor(7); cout << msg;

    int x = 1; char opt;
    drawBoxSingleLine(48, 15, 20, 1, 7);
    drawBoxSingleLine(72, 15, 20, 1, 7);
    do {
        gotoxy(50, 16); foreColor(x==0?2:5); cout << "   YES   ";
        gotoxy(74, 16); foreColor(x==1?4:5); cout << "   NO    ";
        opt = getch();
        if (opt == 0 || opt == 224) opt = getch();
        if (opt == 75 || opt == 77) x = 1 - x;
    } while (opt != 13);
    return (x == 0);
}

void showBalance(UserList& users, const string& currentUser) {
    UserNode* cur = users.findUser(currentUser);
    if (!cur) return;

    users.applyMonthlyInterest(cur);
    users.saveToFile("users.bin");

    cls();
    SetConsoleOutputCP(originalCP);
    DrawRectangle(40, 3, 60, 22, 3);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(57, 5); foreColor(3); cout << u8"\U0001F4B0 CHECK BALANCE";
    SetConsoleOutputCP(originalCP);
    gotoxy(41, 6); foreColor(3);
    for(int i=0;i<59;i++) cout << (char)205;

	
//    gotoxy(47,7); foreColor(9); boxEmoji();
	gotoxy(47,7);foreColor(9);profile();
    printEmojiAt(50, 8, cur->emoji, 5);
    gotoxy(57, 8); foreColor(4); cout << "ID      : "; foreColor(5); cout << cur->accountId;
    gotoxy(57,10); foreColor(4); cout << "Name    : "; foreColor(7); cout << currentUser;

    // balance info
    gotoxy(41,11); foreColor(8); for(int i=0;i<59;i++) cout<<(char)196;
    gotoxy(48,12); foreColor(6); cout << "Balance       : ";
    foreColor(2); cout << "$" << fixed << setprecision(2) << cur->balance;
    gotoxy(48,14); foreColor(6); cout << "Interest Rate : ";
    foreColor(3); cout << (globalInterestRate()*100) << "% / month";
    gotoxy(48,16); foreColor(6); cout << "Daily Withdraw: ";
    foreColor(7); cout << "$" << fixed << setprecision(2) << cur->dailyWithdrawn
                       << " / $" << DAILY_LIMIT;
    gotoxy(48,18); foreColor(6); cout << "Last Login    : ";
    foreColor(7); cout << (cur->lastLoginDate.empty() ? "N/A" : cur->lastLoginDate.substr(0,16));

    gotoxy(41,20); foreColor(8); for(int i=0;i<59;i++) cout<<(char)196;

    if (cur->balance <= MIN_BAL_WARN) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(48,21); foreColor(14); cout << u8"\u26a0\ufe0f  Low balance warning!";
        SetConsoleOutputCP(originalCP);
    }
    gotoxy(48,23); foreColor(7); cout << "Press any key to continue...";
    getch();
}

void depositMoney(UserList& users, const string& currentUser) {
    cls();
    SetConsoleOutputCP(originalCP);
    DrawRectangle(40,3,60,25,7);

    UserNode* cur = users.findUser(currentUser);
    if (!cur) return;

    SetConsoleOutputCP(CP_UTF8);
    gotoxy(60, 6); foreColor(2); cout << u8"\U0001f4b0 Deposit Money";
    gotoxy(50,10); foreColor(7); cout << "Enter amount to deposit (min $" << MIN_DEPOSIT << "): ";
    SetConsoleOutputCP(originalCP);
    gotoxy(50,12); foreColor(7); cout << " > ";

    double amount;
    if (!safeReadDouble(amount) || amount < MIN_DEPOSIT) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,13); foreColor(4); cout << u8"\u274c Invalid amount! Minimum $" << MIN_DEPOSIT;
        SetConsoleOutputCP(originalCP);
        getch(); return;
    }

    cur->balance += amount;
    users.saveToFile("users.bin");
    txLog.add(currentUser, "DEPOSIT", amount, cur->balance);
    txLog.saveToFile("transactions.bin");

    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50,15); foreColor(2); cout << u8"\u2705 Deposited $" << fixed << setprecision(2) << amount << " successfully!";
    gotoxy(50,18); foreColor(3); cout << u8"\U0001f4b5 New balance : $" << fixed << setprecision(2) << cur->balance;
    SetConsoleOutputCP(originalCP);
    checkMinBalance(cur);
    gotoxy(50,25); foreColor(7); cout << "Press any key to return";
    getch();
}

void withdrawMoney(UserList& users, const string& currentUser) {
    cls();
    SetConsoleOutputCP(originalCP);
    DrawRectangle(40,3,60,28,7);

    UserNode* cur = users.findUser(currentUser);
    if (!cur) return;

    users.refreshDailyLimit(cur);
    double remaining = DAILY_LIMIT - cur->dailyWithdrawn;

    SetConsoleOutputCP(CP_UTF8);
    gotoxy(55, 6); foreColor(2); cout << u8"\U0001f3e7 Withdraw Money";
    gotoxy(48, 9); foreColor(3);
    cout << "Daily limit: $" << DAILY_LIMIT
         << "  Used: $" << cur->dailyWithdrawn
         << "  Left: $" << remaining;
    gotoxy(48,11); foreColor(7); cout << "Enter amount to withdraw ($): ";
    SetConsoleOutputCP(originalCP);
    gotoxy(48,13); foreColor(7); cout << " > ";

    double amount;
    if (!safeReadDouble(amount) || amount <= 0) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,14); foreColor(4); cout << u8"\u274c Invalid amount!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    if (amount > remaining) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(48,14); foreColor(4);
        cout << u8"\u274c Exceeds daily limit! Max: $" << remaining;
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    if (cur->balance < amount) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,17); foreColor(4); cout << u8"\u274c Insufficient balance! Have: $" << cur->balance;
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    if (!verifyPassword(users, cur, 18)) { getch(); return; }

    if (amount >= CONFIRM_AMOUNT) {
        char buf[64]; sprintf(buf, "Withdraw $%.2f from your account?", amount);
        if (!confirmAction(string(buf))) { cls(); return; }
        cls(); DrawRectangle(40,3,60,28,7);
    }

    cur->balance        -= amount;
    cur->dailyWithdrawn += amount;
    cur->lastWithdrawDate= todayStr();
    users.saveToFile("users.bin");
    txLog.add(currentUser, "WITHDRAW", amount, cur->balance);
    txLog.saveToFile("transactions.bin");

    cls();
    SetConsoleOutputCP(originalCP);
    DrawRectangle(40,3,60,20,2);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(55, 6); foreColor(2); cout << u8"\u2705 Withdrew $" << fixed << setprecision(2) << amount << " successfully!";
    gotoxy(50,10); foreColor(3); cout << u8"\U0001f4b5 Remaining balance : $" << cur->balance;
    SetConsoleOutputCP(originalCP);
    checkMinBalance(cur);
    gotoxy(50,15); foreColor(7); cout << "Press any key to return";
    getch();
}

void transferMoney(UserList& users, const string& currentUser) {
    cls();
    double amount;

    SetConsoleOutputCP(originalCP);
    DrawRectangle(40,3,60,32,7);
    gotoxy(52, 5); foreColor(3); cout << R"( _____                 __             )";
    gotoxy(52, 6); foreColor(3); cout << R"(|_   _| __ ___  ___  / _| ___  _ __  )";
    gotoxy(52, 7); foreColor(3); cout << R"(  | || '__/ _ \/ _ \| |_ / _ \| '__| )";
    gotoxy(52, 8); foreColor(3); cout << R"(  | || | |  __/ (_) |  _| (_) | |    )";
    gotoxy(52, 9); foreColor(3); cout << R"(  |_||_|  \___|\___/|_|  \___/|_|    )";
    gotoxy(60,11); foreColor(2); cout << " TRANSFER MONEY ";

    UserNode* cur = users.findUser(currentUser);
    if (!cur) return;

    users.refreshDailyLimit(cur);
    double remaining = TRANSFER_LIMIT - cur->dailyTransferred;

    gotoxy(41,12); foreColor(8); for(int i=0;i<59;i++) cout<<(char)196;
    gotoxy(48,13); foreColor(6); cout << "From : "; foreColor(7);
    cout << cur->username << "  (ID: " << cur->accountId << ")";
    gotoxy(48,14); foreColor(6); cout << "Limit: ";
    foreColor(3); cout << "$" << fixed << setprecision(2) << remaining << " remaining";
    gotoxy(41,15); foreColor(8); for(int i=0;i<59;i++) cout<<(char)196;

    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50,16); foreColor(1); cout << u8"🆔 Recipient Account ID:";
    SetConsoleOutputCP(originalCP);
    drawBoxSingleLine(48,17,45,1,1);
    gotoxy(50,18); foreColor(7); cout << " > ";

    int recipientId = 0;
    if (!(cin >> recipientId)) {
        cin.clear(); cin.ignore(10000,'\n');
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,20); foreColor(4); cout << u8"❌ Invalid ID!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }
    cin.ignore(10000,'\n');

    UserNode* tgt = users.findById(recipientId);

    if (!tgt) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,20); foreColor(4);
        cout << u8"❌ Account ID " << recipientId << " not found!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }
    if (tgt->accountId == cur->accountId) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,20); foreColor(4); cout << u8"⚠️  Cannot transfer to yourself!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }
    if (tgt->isLocked) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,20); foreColor(4); cout << u8"❌ Recipient account is locked!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    gotoxy(41,20); foreColor(8); for(int i=0;i<59;i++) cout<<(char)196;
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(48,21); foreColor(2); cout << u8"✅ Recipient found:";
    SetConsoleOutputCP(originalCP);
    gotoxy(48,22); foreColor(6); cout << "  Name : "; foreColor(7); cout << tgt->username;
    gotoxy(48,23); foreColor(6); cout << "  ID   : "; foreColor(5); cout << tgt->accountId;
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(48,24); foreColor(6); cout << "  Icon : "; cout << tgt->emoji;
    SetConsoleOutputCP(originalCP);
    gotoxy(41,25); foreColor(8); for(int i=0;i<59;i++) cout<<(char)196;

    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50,26); foreColor(3); cout << u8"💵 Amount ($):";
    SetConsoleOutputCP(originalCP);
    drawBoxSingleLine(48,27,45,1,1);
    gotoxy(50,28); foreColor(7); cout << " > ";
    if (!safeReadDouble(amount) || amount <= 0) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,30); foreColor(4); cout << u8"❌ Invalid amount!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }
    if (amount > remaining) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(48,30); foreColor(4);
        cout << u8"❌ Exceeds limit! Max: $" << fixed << setprecision(2) << remaining;
        SetConsoleOutputCP(originalCP); getch(); return;
    }
    if (cur->balance < amount) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,30); foreColor(4);
        cout << u8"❌ Insufficient! Have: $" << fixed << setprecision(2) << cur->balance;
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    if (!verifyPassword(users, cur, 30)) { getch(); return; }

    char buf[120];
    sprintf(buf, "Send $%.2f to '%s' (ID: %d)?",
            amount, tgt->username.c_str(), tgt->accountId);
    if (!confirmAction(string(buf))) { cls(); return; }

    string targetUser = tgt->username;
    cur->balance          -= amount;
    tgt->balance          += amount;
    cur->dailyTransferred += amount;
    cur->lastTransferDate  = todayStr();
    users.saveToFile("users.bin");
    txLog.add(currentUser, "TRANSFER_OUT", amount, cur->balance, targetUser);
    txLog.add(targetUser,  "TRANSFER_IN",  amount, tgt->balance, currentUser);
    txLog.saveToFile("transactions.bin");

    cls();
    SetConsoleOutputCP(originalCP);
    DrawRectangle(40,3,60,24,2);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(55, 5); foreColor(2); cout << u8"✅ Transfer Successful!";
    SetConsoleOutputCP(originalCP);
    gotoxy(41, 6); foreColor(2); for(int i=0;i<59;i++) cout<<(char)205;

    gotoxy(48, 8); foreColor(6); cout << "To     : "; foreColor(7); cout << targetUser;
    gotoxy(48, 9); foreColor(6); cout << "To ID  : "; foreColor(5); cout << tgt->accountId;
    gotoxy(48,10); foreColor(6); cout << "Amount : "; foreColor(2);
    cout << "$" << fixed << setprecision(2) << amount;

    gotoxy(41,12); foreColor(2); for(int i=0;i<59;i++) cout<<(char)196;
    gotoxy(48,13); foreColor(6); cout << "Balance: "; foreColor(10);
    cout << "$" << fixed << setprecision(2) << cur->balance;
    gotoxy(48,14); foreColor(6); cout << "Used   : "; foreColor(3);
    cout << "$" << fixed << setprecision(2) << cur->dailyTransferred
         << " / $" << TRANSFER_LIMIT;

    gotoxy(41,16); foreColor(2); for(int i=0;i<59;i++) cout<<(char)196;
    gotoxy(48,17); foreColor(8);
    time_t y2; time(&y2); cout << ctime(&y2);
    checkMinBalance(cur);

    gotoxy(50,22); foreColor(7); cout << "Press any key to return...";
    getch();
}
void userSettings(UserList& users, const string& currentUser) {
    UserNode* cur = users.findUser(currentUser);
    if (!cur) return;

    do {
        cls(); DrawRectangle(44, 5, 50, 24, 7);
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(53, 7); foreColor(3); cout << u8"⚙️  MY SETTINGS — " << currentUser;
        SetConsoleOutputCP(originalCP);

        int x=0; char opt;
        drawBoxSingleLine(48, 10, 42, 3, 7);
        drawBoxSingleLine(48, 16, 42, 3, 7);
        drawBoxSingleLine(48, 22, 42, 3, 7);
        do {
            gotoxy(50,12); foreColor(x==0?7:5); cout << "Change Password  ";
            gotoxy(50,18); foreColor(x==1?7:5); cout << "Change Emoji     ";
            gotoxy(50,24); foreColor(x==2?7:5); cout << "Back             ";
            opt = getch();
            if (opt==0||opt==224) opt=getch();
            if (opt==72) { x--; if(x<0) x=2; }
            if (opt==80) { x++; if(x>2) x=0; }
        } while (opt != 13);

        if (x == 2) return;

        if (x == 0) {
            // change password
            cls(); DrawRectangle(40,3,60,25,7);
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(60,5); foreColor(3); cout << u8"🔑 CHANGE PASSWORD";
            SetConsoleOutputCP(originalCP);
            drawBoxSingleLine(48,10,45,1,1);
            gotoxy(50,9); foreColor(1); cout << "Current password: ";
            gotoxy(50,11); string old = inputPassword();
            if (!users.checkPassword(cur, old)) {
                SetConsoleOutputCP(CP_UTF8);
                gotoxy(55,16); foreColor(4); cout << u8"❌ Wrong current password!";
                SetConsoleOutputCP(originalCP); getch(); continue;
            }
            drawBoxSingleLine(48,15,45,1,1);
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(50,14); foreColor(1); cout << "New password (min 6): ";
            SetConsoleOutputCP(originalCP);
            gotoxy(50,16); string npw = inputPassword();
            if (npw.length() < 6) {
                SetConsoleOutputCP(CP_UTF8);
                gotoxy(55,20); foreColor(4); cout << u8"❌ Min 6 characters!";
                SetConsoleOutputCP(originalCP); getch(); continue;
            }
            drawBoxSingleLine(48,19,45,1,1);
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(50,18); foreColor(1); cout << "Confirm new password: ";
            SetConsoleOutputCP(originalCP);
            gotoxy(50,20); string cpw = inputPassword();
            if (cpw != npw) {
                SetConsoleOutputCP(CP_UTF8);
                gotoxy(55,23); foreColor(4); cout << u8"❌ Passwords do not match!";
                SetConsoleOutputCP(originalCP); getch(); continue;
            }
            users.setPassword(cur, npw);
            users.saveToFile("users.bin");
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(55,23); foreColor(2); cout << u8"✅ Password changed!";
            SetConsoleOutputCP(originalCP);
            gotoxy(50,25); cout << "Press any key..."; getch();
        }

        if (x == 1) {
            // change emoji
            cls();
            int pos = emojiMenu();
            cur->emoji = getEmojiSymbol(pos);
            users.saveToFile("users.bin");
            cls(); DrawRectangle(40,3,60,12,7);
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(55,7); foreColor(2); cout << u8"✅ Emoji updated! " << cur->emoji;
            SetConsoleOutputCP(originalCP);
            gotoxy(50,10); cout << "Press any key..."; getch();
        }
    } while (true);
}

#endif // BANKING_H
