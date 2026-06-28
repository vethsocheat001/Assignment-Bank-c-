// include guard
#ifndef ADMIN_H
#define ADMIN_H


#include "User.h"
#include "UI.h"
#include "TransactionLog.h"
#include "Mybankheader.h"
#include <iomanip>
#include <fstream>

extern UINT originalCP;

static const string ADMIN_PW_HASH = hashPassword("RUPPE5");

static bool adminConfirm(const string& msg) {
    cls(); DrawRectangle(44, 8, 50, 12, 4);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(62, 10); foreColor(14); cout << u8"⚠️  CONFIRM";
    SetConsoleOutputCP(originalCP);
    gotoxy(48, 12); foreColor(7); cout << msg;
    int x = 1; char opt;
    drawBoxSingleLine(47, 15, 20, 1, 7);
    drawBoxSingleLine(72, 15, 20, 1, 7);
    do {
        gotoxy(52, 16); foreColor(x==0?2:5); cout << "   YES   ";
        gotoxy(78, 16); foreColor(x==1?4:5); cout << "   NO    ";
        opt = getch();
        if (opt==0||opt==224) opt=getch();
        if (opt==75||opt==77) x = 1-x;
    } while (opt != 13);
    return (x == 0);
}

UserNode* findUserForAdmin(UserList& users, const string& action = "Select") {
    cls(); DrawRectangle(40,3,60,20,7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(57,5); foreColor(3); cout << u8"\U0001F50D FIND ACCOUNT — " << action;
    SetConsoleOutputCP(originalCP);

    // search type menu
    int x=0; char opt;
    drawBoxDoubleLineWithBG(54, 8,30,3,7);
    drawBoxDoubleLineWithBG(54,13,30,3,7);
    drawBoxDoubleLineWithBG(54,18,30,3,7);
    do {
        gotoxy(56,10); foreColor(x==0?14:7); cout << (x==0?"> ":"  ") << "Search by Account ID  ";
        gotoxy(56,15); foreColor(x==1?14:7); cout << (x==1?"> ":"  ") << "Search by Username    ";
        gotoxy(56,20); foreColor(x==2?14:7); cout << (x==2?"> ":"  ") << "Search by Password    ";
        opt=getch(); if(opt==0||(unsigned char)opt==224) opt=getch();
        if(opt==72){x--;if(x<0)x=2;}
        if(opt==80){x++;if(x>2)x=0;}
    } while(opt!=13 && opt!=27);
    if(opt==27) return nullptr;

    cls(); DrawRectangle(40,3,60,16,7);
    SetConsoleOutputCP(CP_UTF8);

    UserNode* found = nullptr;

    if (x==0) {
        // search by ID
        gotoxy(52,5); foreColor(3); cout << u8"\U0001F194 Search by Account ID";
        SetConsoleOutputCP(originalCP);
        gotoxy(50,9); foreColor(6); cout << "Enter Account ID: ";
        drawBoxSingleLine(48,10,45,1,1);
        gotoxy(50,11); foreColor(7); cout << " > ";
        int id=0;
        if(!(cin>>id)) { cin.clear(); cin.ignore(10000,'\n'); }
        else { cin.ignore(10000,'\n'); }
        found = users.findById(id);
    }
    else if (x==1) {
        // search by username
        gotoxy(52,5); foreColor(3); cout << u8"\U0001F464 Search by Username";
        SetConsoleOutputCP(originalCP);
        gotoxy(50,9); foreColor(6); cout << "Enter Username: ";
        drawBoxSingleLine(48,10,45,1,1);
        gotoxy(50,11); foreColor(7); cout << " > ";
        string uname; getline(cin, uname);
        uname = normalizeUsername(uname);
        found = users.findUser(uname);
    }
    else {
        // search by password
        gotoxy(52,5); foreColor(3); cout << u8"\U0001F512 Search by Password";
        SetConsoleOutputCP(originalCP);
        gotoxy(50,9); foreColor(6); cout << "Enter Password: ";
        drawBoxSingleLine(48,10,45,1,1);
        gotoxy(50,11); foreColor(7); cout << " > ";
        string pw = inputPassword();
        found = users.findByPassword(pw);
    }

    if (!found) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,14); foreColor(4); cout << u8"\u274c Account not found!";
        SetConsoleOutputCP(originalCP);
        getch(); return nullptr;
    }

    // show preview of found user
    cls(); DrawRectangle(40,3,60,14,2);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(52,5); foreColor(2); cout << u8"\u2705 Account found!";
    SetConsoleOutputCP(originalCP);
    gotoxy(48,7);  foreColor(6); cout << "ID       : "; foreColor(7); cout << found->accountId;
    gotoxy(48,9);  foreColor(6); cout << "Username : "; foreColor(7); cout << found->username;
    gotoxy(48,11); foreColor(6); cout << "Balance  : "; foreColor(2);
    cout << "$" << fixed << setprecision(2) << found->balance;
    gotoxy(48,13); foreColor(6); cout << "Status   : ";
    foreColor(found->isLocked?4:2); cout << (found->isLocked?"LOCKED":"ACTIVE");
    gotoxy(48,15); foreColor(7); cout << "Press any key to continue...";
    getch();
    return found;
}

void displayAccountsTable(UserList& users, int page = 0) {
    const int PER_PAGE = 10;
    int start = page * PER_PAGE;
    int total = users.getCount();
    int pages = (total == 0) ? 1 : (total + PER_PAGE - 1) / PER_PAGE;

    gotoxy(32, 8); foreColor(3);
    cout << left
         << setw(7)  << "ID"
         << setw(14) << "USERNAME"
         << setw(8)  << "LOCK"
         << setw(14) << "EMOJI"
         << setw(14) << "BALANCE"
         << setw(18) << "CREATED";
    gotoxy(30, 9); cout << string(90, char(196));

    if (total == 0) {
        gotoxy(40, 12); foreColor(4); cout << "No accounts found!"; return;
    }

    UserNode* tmp = users.getHead();
    int idx = 0, row = 0;
    while (tmp && row < PER_PAGE) {
        if (idx >= start) {
            gotoxy(32, 10 + row); foreColor(5);
            cout << left << setw(7) << tmp->accountId;
            foreColor(6); cout << setw(14) << tmp->username;
            foreColor(tmp->isLocked ? 4 : 2);
            cout << setw(8) << (tmp->isLocked ? "LOCKED" : "OK");
            gotoxy(61, 10 + row);
            SetConsoleOutputCP(CP_UTF8); cout << tmp->emoji; SetConsoleOutputCP(originalCP);
            gotoxy(75, 10 + row); foreColor(2);
            cout << setw(14) << fixed << setprecision(2) << tmp->balance;
            gotoxy(89, 10 + row); foreColor(3);
            cout << setw(18) << tmp->createdDate.substr(0, 17);
            row++;
        }
        tmp = tmp->next; idx++;
    }

    gotoxy(32, 11 + row); foreColor(7);
    SetConsoleOutputCP(CP_UTF8);
    cout << "Page " << (page+1) << "/" << pages
         << "   [←/→ navigate]   Total: " << total << " accounts";
    SetConsoleOutputCP(originalCP);
}

void viewAllAccounts(UserList& users) {
    int page = 0;
    const int PER_PAGE = 10;
    int pages = max(1, (users.getCount() + PER_PAGE - 1) / PER_PAGE);

    while (true) {
        cls();
        SetConsoleOutputCP(originalCP);
        DrawRectangle(20, 2, 110, 30, 7);
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(65, 4); foreColor(2); cout << u8"📋 ALL ACCOUNTS";
        SetConsoleOutputCP(originalCP);
        displayAccountsTable(users, page);
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(32, 27); foreColor(6);cout << "[← →] Page   [Enter/ESC] Back";
    	SetConsoleOutputCP(originalCP);

        char k = getch();
        if (k == 13 || k == 27) break;

        if (k == 0 || k == 224) {
            k = getch();
            if (k == 77 && page < pages-1) page++;
            if (k == 75 && page > 0)       page--;
        }
    }
}

void searchAccount(UserList& users) {
    UserNode* found = findUserForAdmin(users, "Search");
    if (!found) return;

    // show full detail of found user
    cls(); DrawRectangle(25,2,110,24,7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(70,4); foreColor(2); cout << u8"\U0001F50D ACCOUNT DETAIL";
    SetConsoleOutputCP(originalCP);

    gotoxy(32,6); foreColor(3);
    cout << left << setw(7)<<"ID" << setw(20)<<"USERNAME" << setw(8)<<"LOCK"
         << setw(14)<<"BALANCE" << setw(20)<<"CREATED" << "LAST LOGIN";
    gotoxy(30,7); cout << string(100, char(196));

    gotoxy(32,8); foreColor(5); cout << left << setw(7) << found->accountId;
    foreColor(6); cout << setw(20) << found->username;
    foreColor(found->isLocked?4:2); cout << setw(8) << (found->isLocked?"LOCKED":"OK");
    gotoxy(67,8); foreColor(2); cout << setw(14) << fixed << setprecision(2) << found->balance;
    gotoxy(81,8); foreColor(3); cout << setw(20) << found->createdDate.substr(0,16);
    gotoxy(101,8); foreColor(5); cout << setw(20) << (found->lastLoginDate.empty()?"N/A":found->lastLoginDate.substr(0,16));

    gotoxy(30,10); cout << string(100, char(196));
    gotoxy(32,11); foreColor(6); cout << "Daily Withdrawn  : "; foreColor(7);
    cout << "$" << fixed << setprecision(2) << found->dailyWithdrawn << " / $2000";
    gotoxy(32,12); foreColor(6); cout << "Daily Transferred: "; foreColor(7);
    cout << "$" << fixed << setprecision(2) << found->dailyTransferred << " / $2000";
    gotoxy(32,13); foreColor(6); cout << "Interest Applied : "; foreColor(7);
    cout << found->interestLastApplied;

    gotoxy(32,16); foreColor(7); cout << "Press any key to return...";
    getch();
}

void sortAccounts(UserList& users) {
    cls();
    HLine(39, 5, 40, 7, 220); HLine(40, 32, 39, 7, 220);
    VLine(40, 5, 27, 7, 219); VLine(79, 5, 27, 7, 219);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50, 8); foreColor(3); cout << u8"📊 SORT ACCOUNTS";
    SetConsoleOutputCP(originalCP);
    drawBoxDoubleLineWithBG(44, 10, 30, 3, 7);
    drawBoxDoubleLineWithBG(44, 16, 30, 3, 7);
    drawBoxDoubleLineWithBG(44, 22, 30, 3, 7);

    int x = 0; char opt;
    do {
        gotoxy(46,12); foreColor(x==0?7:5); cout << "Sort by Username (A-Z)   ";
        gotoxy(46,18); foreColor(x==1?7:5); cout << "Sort by Balance (High-Low)";
        gotoxy(46,24); foreColor(x==2?7:5); cout << "Sort by Balance (Low-High)";
        opt = getch();
        if (opt==0||opt==224) opt=getch();
        if (opt==72) { x--; if(x<0) x=2; }
        if (opt==80) { x++; if(x>2) x=0; }
    } while (opt != 13);

    switch(x) {
        case 0: users.sortByUsername();    break;
        case 1: users.sortByBalanceDesc(); break;
        case 2: users.sortByBalanceAsc();  break;
    }
    users.saveToFile("users.bin");

    cls(); DrawRectangle(40,3,60,12,7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(55,7); foreColor(2); cout << u8"✅ Sort complete!";
    SetConsoleOutputCP(originalCP);
    gotoxy(50,10); foreColor(7); cout << "Press any key..."; getch();
    viewAllAccounts(users);
}

void lockUnlockAccount(UserList& users) {
    UserNode* user = findUserForAdmin(users, "Lock/Unlock");
    if (!user) return;
    string username = user->username;

    cls();
    SetConsoleOutputCP(originalCP);
    DrawRectangle(40, 3, 60, 20, 7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(52, 5); foreColor(3); cout << u8"\U0001F512 LOCK / UNLOCK";
    gotoxy(50, 6); foreColor(6);
    cout << "ID: " << user->accountId << "  User: " << username;
    gotoxy(50, 7); foreColor(user->isLocked?4:2);
    cout << u8"Status: " << (user->isLocked ? u8"\U0001F512 LOCKED" : u8"\U0001F513 ACTIVE");
    SetConsoleOutputCP(originalCP);

    int x = 0; char opt;
    drawBoxDoubleLineWithBG(44, 10, 30, 3, 7);
    drawBoxDoubleLineWithBG(44, 16, 30, 3, 7);
    do {
        gotoxy(46,12); foreColor(x==0?14:7); cout << (x==0?"> ":"  ") << "Lock Account  ";
        gotoxy(46,18); foreColor(x==1?14:7); cout << (x==1?"> ":"  ") << "Unlock Account";
        opt = getch();
        if (opt==0||opt==224) opt=getch();
        if (opt==72) { x--; if(x<0) x=1; }
        if (opt==80) { x++; if(x>1) x=0; }
    } while (opt != 13 && opt != 27);
    if (opt==27) return;

    if (x == 0) {
        user->isLocked = true;
        txLog.addAdmin("LOCK", username);
        txLog.saveAdminLog("adminlog.bin");
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50, 22); foreColor(4); cout << u8"\U0001F512 Account LOCKED.";
        SetConsoleOutputCP(originalCP);
    } else {
        user->isLocked = false;
        txLog.addAdmin("UNLOCK", username);
        txLog.saveAdminLog("adminlog.bin");
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50, 22); foreColor(2); cout << u8"\U0001F513 Account UNLOCKED.";
        SetConsoleOutputCP(originalCP);
    }
    users.saveToFile("users.bin");
    gotoxy(50, 25); foreColor(7); cout << "Press any key..."; getch();
}

void updatePassword(UserList& users, const string& username) {
    cls(); DrawRectangle(40,3,60,25,7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(55,5); foreColor(3); cout << u8"🔑 UPDATE PASSWORD (Admin)";
    SetConsoleOutputCP(originalCP);
    drawBoxSingleLine(48,10,45,1,1);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50,9); foreColor(1); cout << "Enter new password: ";
    SetConsoleOutputCP(originalCP);
    gotoxy(50,11);
    string pw = inputPassword();
    if (pw.length() < 6) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(55,16); foreColor(4); cout << u8"❌ Min 6 characters!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }
    users.setPassword(users.findUser(username), pw);
    users.saveToFile("users.bin");
    txLog.addAdmin("UPDATE_PW", username);
    txLog.saveAdminLog("adminlog.bin");
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(55,16); foreColor(2); cout << u8"✅ Password updated!";
    SetConsoleOutputCP(originalCP);
    gotoxy(50,20); foreColor(7); cout << "Press any key..."; getch();
}

void updateName(UserList& users, const string& oldUsername) {
    cls(); DrawRectangle(40,3,60,25,7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(60,5); foreColor(3); cout << u8"✏️  UPDATE USERNAME";
    SetConsoleOutputCP(originalCP);

    UserNode* u = users.findUser(oldUsername);
    if (!u) return;

    // show current name
    gotoxy(50, 8); foreColor(6); cout << ">  Current name : "; foreColor(7); cout << oldUsername;

    // rules hint
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(42,10); foreColor(8);
    cout << u8"3-20 chars / a-z 0-9 _ / space allowed / auto lowercase";
    SetConsoleOutputCP(originalCP);

    string newName;
    while (true) {
        gotoxy(50,12); foreColor(1); cout << "New username:";
        drawBoxSingleLine(48,13,45,1,1);
        gotoxy(50,14); foreColor(4); cout << " > "; foreColor(7);

        newName = inputUsername(20);
        newName = normalizeUsername(newName);

        if (!isValidUsername(newName)) {
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(50,16); foreColor(4);
            cout << u8"❌ Invalid! 3-20 chars, a-z 0-9 _ space only.";
            SetConsoleOutputCP(originalCP);
            delay(1200);
            gotoxy(50,16); cout << string(52,' ');
            gotoxy(50,14); cout << string(25,' ');
            continue;
        }
        if (isReservedUsername(newName)) {
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(50,16); foreColor(4);
            cout << u8"❌ Reserved name! Choose another.";
            SetConsoleOutputCP(originalCP);
            delay(1200);
            gotoxy(50,16); cout << string(40,' ');
            gotoxy(50,14); cout << string(25,' ');
            continue;
        }
        if (newName == oldUsername) {
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(50,16); foreColor(14);
            cout << u8"⚠️  Same as current name!";
            SetConsoleOutputCP(originalCP);
            delay(1200);
            gotoxy(50,16); cout << string(30,' ');
            gotoxy(50,14); cout << string(25,' ');
            continue;
        }
        if (users.userExists(newName)) {
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(50,16); foreColor(4);
            cout << u8"❌ Username already taken!";
            SetConsoleOutputCP(originalCP);
            delay(1200);
            gotoxy(50,16); cout << string(30,' ');
            gotoxy(50,14); cout << string(25,' ');
            continue;
        }
        // valid — show preview
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,16); foreColor(2); cout << u8"✓ Available!";
        SetConsoleOutputCP(originalCP);
        delay(500);
        break;
    }

    // update username in node
    string detail = "old=" + oldUsername + " new=" + newName;
    u->username = newName;

    {
        ifstream sf("session.dat");
        string sess; if (sf) getline(sf, sess); sf.close();
        if (sess == oldUsername) {
            ofstream of("session.dat"); if (of) of << newName; of.close();
        }
    }

    // update all transaction logs to new name
    for (TxRecord* t = txLog.getHead(); t; t = t->next) {
        if (t->username   == oldUsername) t->username   = newName;
        if (t->counterpart== oldUsername) t->counterpart= newName;
    }
    txLog.saveToFile("transactions.bin");

    users.saveToFile("users.bin");
    txLog.addAdmin("UPDATE_NAME", newName, detail);
    txLog.saveAdminLog("adminlog.bin");

    cls(); DrawRectangle(40,3,60,16,2);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(55,6); foreColor(2); cout << u8"✅ Username updated!";
    gotoxy(50,9); foreColor(6); cout << "Old: "; foreColor(7); cout << oldUsername;
    gotoxy(50,11); foreColor(6); cout << "New: "; foreColor(2); cout << newName;
    SetConsoleOutputCP(originalCP);
    gotoxy(50,14); foreColor(7); cout << "Press any key..."; getch();
}

// updateEmoji — admin ប្ដូរ emoji ឱ្យ user
void updateEmoji(UserList& users, const string& username) {
    cls(); DrawRectangle(40,3,60,25,7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(55,5); foreColor(3); cout << u8"😀 UPDATE EMOJI";
    SetConsoleOutputCP(originalCP);
    drawBoxSingleLine(48,10,45,1,1);
    gotoxy(50,13); foreColor(3); cout << "Press any key to choose..."; getch();
    cls();
    string e = getEmojiSymbol(emojiMenu());
    users.findUser(username)->emoji = e;
    users.saveToFile("users.bin");
    txLog.addAdmin("UPDATE_EMOJI", username);
    txLog.saveAdminLog("adminlog.bin");
    cls(); DrawRectangle(40,3,60,15,7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(55,5); foreColor(2); cout << u8"✅ Emoji updated! " << e;
    SetConsoleOutputCP(originalCP);
    gotoxy(50,12); foreColor(7); cout << "Press any key..."; getch();
}

void updateAccount(UserList& users) {
    UserNode* found = findUserForAdmin(users, "Update");
    if (!found) return;
    string username = found->username;

    cls();
    DrawRectangle(40,3,60,30,7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(60,5); foreColor(3); cout << u8"✏️  UPDATE ACCOUNT";
    gotoxy(65,7); foreColor(6); cout << "User: "; foreColor(7); cout << username;
    SetConsoleOutputCP(originalCP);
    gotoxy(41,8); foreColor(8); for(int i=0;i<59;i++) cout<<(char)196;
    drawBoxDoubleLineWithBG(55, 9,30,3,7);
    drawBoxDoubleLineWithBG(55,15,30,3,7);
    drawBoxDoubleLineWithBG(55,21,30,3,7);
    drawBoxDoubleLineWithBG(55,27,30,3,7);

    int x=0; char opt;
    do {
        gotoxy(60,11); foreColor(x==0?7:5); cout << (x==0?"> ":"  ") << "Update Password";
        gotoxy(60,17); foreColor(x==1?7:5); cout << (x==1?"> ":"  ") << "Update Name    ";
        gotoxy(60,23); foreColor(x==2?7:5); cout << (x==2?"> ":"  ") << "Update Emoji   ";
        gotoxy(60,29); foreColor(x==3?7:5); cout << (x==3?"> ":"  ") << "Cancel         ";
        opt = getch();
        if (opt==0||opt==224) opt=getch();
        if (opt==72) { x--; if(x<0) x=3; }
        if (opt==80) { x++; if(x>3) x=0; }
    } while (opt != 13);

    cls();
    switch(x) {
        case 0: updatePassword(users, username); break;
        case 1: updateName(users, username);     break;
        case 2: updateEmoji(users, username);    break;
        case 3: return;
    }
}

void deleteAccount(UserList& users, const string& currentUser) {
    UserNode* found = findUserForAdmin(users, "Delete");
    if (!found) return;
    string username = found->username;
    if (username == currentUser) {
        SetConsoleOutputCP(CP_UTF8);
        cls(); DrawRectangle(40,3,60,10,4);
        gotoxy(50,7); foreColor(4); cout << u8"\u274c Cannot delete currently active admin session!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }

    // confirm before deleting
    if (!adminConfirm("Permanently delete account '" + username + "'?")) { return; }

    users.deleteUser(username);
    users.saveToFile("users.bin");
    txLog.addAdmin("DELETE", username);
    txLog.saveAdminLog("adminlog.bin");
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(55,16); foreColor(2); cout << u8"✅ Deleted successfully!";
    SetConsoleOutputCP(originalCP);
    gotoxy(50,20); foreColor(7); cout << "Press any key..."; getch();
}

void configInterestRate(UserList& users) {
    cls(); DrawRectangle(40,3,60,18,7);
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(52,5); foreColor(3); cout << u8"📈 CONFIGURE INTEREST RATE";
    SetConsoleOutputCP(originalCP);
    gotoxy(50,8); foreColor(6);
    cout << "Current rate: " << (globalInterestRate()*100) << "% per month";
    gotoxy(50,10); foreColor(7); cout << "Enter new rate (e.g. 2.5 for 2.5%): ";
    double pct;
    gotoxy(50,12);
    if (!safeReadDouble(pct) || pct < 0 || pct > 100) {
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50,15); foreColor(4); cout << u8"❌ Invalid rate!";
        SetConsoleOutputCP(originalCP); getch(); return;
    }
    globalInterestRate() = pct / 100.0;
    users.saveToFile("users.bin"); // saves rate too
    txLog.addAdmin("SET_INTEREST", "*", "rate=" + to_string(pct) + "%");
    txLog.saveAdminLog("adminlog.bin");
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50,15); foreColor(2); cout << u8"✅ Interest rate set to " << pct << "%/month";
    SetConsoleOutputCP(originalCP);
    gotoxy(50,18); cout << "Press any key..."; getch();
}

void adminMenu(UserList& users, const string& currentUser) {
    // x: 0-5=col1  6-7=col2  8=SetRate  9=Exit
    int x = 0;

    const char* col1[6] = {
        "1. View All Accounts ",
        "2. Search Account    ",
        "3. Sort Accounts     ",
        "4. Update Account    ",
        "5. Delete Account    ",
        "6. Lock / Unlock     "
    };
    const char* col2[2] = {
        "7. Transaction Hist. ",
        "8. Admin Activity Log"
    };

    do {
        cls();
        SetConsoleOutputCP(originalCP);

        DrawRectangle(30, 2, 100, 28, 7);

        SetConsoleOutputCP(CP_UTF8);
        gotoxy(73, 4); foreColor(14); cout << u8"  ♛  ADMIN PANEL  ♛  ";
        SetConsoleOutputCP(originalCP);

        gotoxy(31, 5); foreColor(7);
        for (int i=0;i<99;i++) cout << (char)205;

        gotoxy(38,  6); foreColor(3);  cout << "ACCOUNT MANAGEMENT";
        gotoxy(88,  6); foreColor(3);  cout << "REPORTS & LOGS";

        gotoxy(31,  7); foreColor(8);
        for (int i=0;i<99;i++) cout << (char)196;

        for (int r=7; r<=25; r++) {
            gotoxy(82, r); foreColor(8); cout << (char)179;
        }

        for (int i=0; i<6; i++) {
            bool sel = (x==i);
            gotoxy(35, 8 + i*2);
            foreColor(sel ? 14 : 7);
            SetConsoleOutputCP(CP_UTF8);
            if (sel) cout << "» "; else cout << "  ";
            SetConsoleOutputCP(originalCP);
            cout << col1[i];
            
            SetConsoleOutputCP(CP_UTF8);
            if (sel) { foreColor(8); cout << " «"; }
            SetConsoleOutputCP(originalCP);
        }
        for (int i=0; i<2; i++) {
            bool sel = (x==(6+i));
            gotoxy(85, 8 + i*2);
            foreColor(sel ? 14 : 7);
            SetConsoleOutputCP(CP_UTF8);
            if (sel) cout << "» "; else cout << "  ";
            SetConsoleOutputCP(originalCP);
            cout << col2[i];            
            
            SetConsoleOutputCP(CP_UTF8);
            if (sel) { foreColor(8); cout << " «"; }
            SetConsoleOutputCP(originalCP);
        }

        gotoxy(31, 24); foreColor(8);
        for (int i=0;i<99;i++) cout << (char)196;

        {
            bool s8 = (x==8);
            gotoxy(38, 25); foreColor(s8 ? 14 : 7);
            SetConsoleOutputCP(CP_UTF8);
            if (s8) cout << "» "; else cout << "  ";
            SetConsoleOutputCP(originalCP);
            cout << "9. Set Interest Rate";
            SetConsoleOutputCP(CP_UTF8);
            if (s8) { foreColor(8); cout << " «"; }
            SetConsoleOutputCP(originalCP);
        }
        {
            bool s9 = (x==9);
            gotoxy(88, 25); foreColor(s9 ? 4 : 7);
            SetConsoleOutputCP(CP_UTF8);
            if (s9) cout << "» "; else cout << "  ";
            SetConsoleOutputCP(originalCP);
            cout << "10. Exit";
            SetConsoleOutputCP(CP_UTF8);
            if (s9) { foreColor(8); cout << " «"; }
            SetConsoleOutputCP(originalCP);
        }

        gotoxy(31, 26); foreColor(8);
        for (int i=0;i<99;i++) cout << (char)205;

        gotoxy(33, 27); foreColor(6);
        SetConsoleOutputCP(CP_UTF8);
        cout << " [] Move  [] Col  [Enter] Select";
        SetConsoleOutputCP(originalCP);

        gotoxy(98, 27); foreColor(3);
        time_t t2; time(&t2);
        char tbuf[16]; strftime(tbuf,sizeof(tbuf),"%H:%M:%S",localtime(&t2));
        cout << tbuf;

        gotoxy(33, 3); foreColor(6);
        cout << "Users: " << users.getCount()
             << "   Rate: " << (globalInterestRate()*100) << "%/mo";

        char opt = getch();
        if (opt==0 || (unsigned char)opt==224) opt=getch();

        switch(opt) {
            case 72: // up
                if      (x==0)  x=5;   // col1 wrap
                else if (x<=5)  x--;
                else if (x==6)  x=7;   // col2 wrap top->bottom
                else if (x==7)  x=6;   // col2 only 2 items
                else if (x==8)  x=5;   // bottom-left -> col1 bottom
                else if (x==9)  x=7;   // bottom-right -> col2 bottom
                break;
            case 80: // down
                if      (x==5)  x=8;   // col1 bottom -> SetRate
                else if (x<=4)  x++;
                else if (x==7)  x=9;   // col2 bottom -> Exit
                else if (x==6)  x=7;   // col2: 6->7
                else if (x==8)  x=0;   // bottom wrap
                else if (x==9)  x=6;
                break;
            case 75: // left
                if      (x>=6 && x<=7) x=x-6; // col2->col1
                else if (x==9)         x=8;
                break;
            case 77: // right
                if      (x<=4)  x=x+6;         // col1->col2 same row
                else if (x==5)  x=7;            // col1 bottom->col2 bottom
                else if (x==8)  x=9;
                break;
            case 13: { // Enter
                cls();
                switch(x) {
                    case  0: viewAllAccounts(users);            break;
                    case  1: searchAccount(users);              break;
                    case  2: sortAccounts(users);               break;
                    case  3: updateAccount(users);              break;
                    case  4: deleteAccount(users, currentUser); break;
                    case  5: lockUnlockAccount(users);          break;
                    case  6: {
                        cls(); DrawRectangle(40,3,60,12,7);
                        SetConsoleOutputCP(CP_UTF8);
                        gotoxy(50,7); foreColor(3);
                        cout << u8"Username (* = all): ";
                        SetConsoleOutputCP(originalCP);
                        string uname;
                        gotoxy(50,9); getline(cin, uname);
                        uname = normalizeUsername(uname);
                        txLog.showHistory(uname.empty() ? "*" : uname);
                        break;
                    }
                    case  7: txLog.showAdminLog();              break;
                    case  8: configInterestRate(users);         break;
                    case  9: return;  // Exit admin panel
                }
                break;
            }
            case 27: return; 
        }
    } while (true);
}

void manageAccounts(UserList& users, const string& currentUser) {
  while(true){
  
      cls(); DrawRectangle(40,3,60,25,7);
      SetConsoleOutputCP(CP_UTF8);
      gotoxy(65,6); foreColor(2); cout << u8"🔐 ADMIN LOGIN";
      SetConsoleOutputCP(originalCP);
      drawBoxSingleLine(48,10,45,1,1);
      gotoxy(50,9); foreColor(1); cout << "Enter Admin Password: ";
      SetConsoleOutputCP(originalCP);
      gotoxy(50,11);
      string pw = inputPassword();
      if (hashPassword(pw) != ADMIN_PW_HASH) {
          SetConsoleOutputCP(CP_UTF8);
          gotoxy(55,16); foreColor(4); cout << u8"❌ Access Denied!";
          SetConsoleOutputCP(originalCP); getch(); 
          continue;     
      }
      break;
  }
    adminMenu(users, currentUser);
}

#endif // ADMIN_H
