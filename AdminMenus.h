#ifndef ADMIN_MENUS_H
#define ADMIN_MENUS_H

#include "User.h"
#include "UI.h"
#include "Admin.h"
#include "TransactionLog.h"
#include "Mybankheader.h"

extern UINT originalCP;

void adminMain(UserList& users) {

    string currentUser = "ADMIN";

    cls(); loginDesign(); Emoji();
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(54,9); foreColor(14); cout << u8"👑 ADMIN PORTAL";
    SetConsoleOutputCP(originalCP);

    // separator lines
    gotoxy(44, 10); foreColor(8); for(int _i=0;_i<38;_i++) cout<<(char)196;
    SetConsoleOutputCP(CP_UTF8);
    gotoxy(50, 11); foreColor(6); cout << "  Bank System  —  RUPP";
    SetConsoleOutputCP(originalCP);
    gotoxy(44, 12); foreColor(8); for(int _i=0;_i<38;_i++) cout<<(char)196;

    gotoxy(47, 16); foreColor(7); cout << "  Authorized Personnel Only";
    gotoxy(47, 18); foreColor(8); cout << "  Press any key to login...";

    // timestamp នៅ bottom នៃ phone screen
    gotoxy(44, 28); foreColor(8); for(int _i=0;_i<38;_i++) cout<<(char)196;
    gotoxy(44, 29); foreColor(8);
    time_t _t; time(&_t);
    char _tb[32]; strftime(_tb,sizeof(_tb),"%a %d %b %Y  %H:%M:%S",localtime(&_t));
    cout << "  " << _tb;
    getch(); 

    manageAccounts(users, currentUser);

    SetConsoleOutputCP(CP_UTF8);
    endDesign();
    users.saveToFile("users.bin");            
    txLog.saveToFile("transactions.bin");    
    txLog.saveAdminLog("adminlog.bin");     
    getch(); exit(0); 
}

#endif 
