#include "user.h"

bool User::loggingIn() {
    cout << "Введіть логін: ";
    cin >> login;
    cout << "Введіть пароль: ";
    cin >> password;
    if (login == "admin" && password == "pass123") {
        return 1;
    }
    else {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED | FOREGROUND_INTENSITY);
        cout << "Невірний пароль. Вихід з програми.";
        exit(0);
    }
}