#include <iostream>
#include <windows.h>
#include <conio.h>
#include "Mybankheader.h"
#include "User.h"
#include "UI.h"
#include "UserMenus.h"

using namespace std;

UINT originalCP = GetConsoleOutputCP();

int main() {
    SetConsoleTitleA("Bank System - User");
    getch();
    showWelcomeScreen(); 
    system("cls");  
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    UserList users;
    users.loadFromFile("users.bin");

    SetConsoleOutputCP(originalCP);
    userMain(users);

    return 0; 
}