
#include <iostream>
#include <windows.h>
#include <conio.h>
#include "Mybankheader.h"
#include "User.h"
#include "UI.h"
#include "AdminMenus.h"

using namespace std;

UINT originalCP = GetConsoleOutputCP();

int main() {
    SetConsoleTitleA("Bank System - Admin");
    getch();
    showWelcomeScreen(); 
    system("cls");
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    UserList users;
    users.loadFromFile("users.bin");
    txLog.loadFromFile("transactions.bin"); 
    txLog.loadAdminLog("adminlog.bin");    
    SetConsoleOutputCP(originalCP);
    adminMain(users);

    return 0;
}
