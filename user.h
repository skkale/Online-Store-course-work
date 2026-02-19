#ifndef user_h
#define user_h
#include <iostream>
#include <string>
#include <Windows.h>
#pragma execution_character_set("utf-8")

using namespace std;

class User {
private:
    string login;
    string password;
public:
    bool loggingIn();
};

#endif // !user_h

