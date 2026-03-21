#pragma once
#include <iostream>
#include "clsMainScreen.h"
#include "../Global.h"

class clsLoginScreen : protected clsScreen
{
private:
    static bool _Login()
    {
        bool LoginFaild = false;
        string Username, Password;
        short FaildLoginCount = 0;

        do
        {
            if (LoginFaild)
            {
                FaildLoginCount++;

                cout << "\nInvalid Username/Password!";
                cout << "\nYou have " << (3 - FaildLoginCount) << " trial (s) to login.\n\n";
            }

            if (FaildLoginCount == 3)
            {
                cout << "\nYou are Locked after 3 faild trails \n\n";
                return false;
            }

            cout << "Enter Username? ";
            cin >> Username;

            cout << "Enter Password? ";
            cin >> Password;

            CurrentUser = clsUser::Find(Username, Password);

            LoginFaild = CurrentUser.IsEmpty();

        } while (LoginFaild);

        CurrentUser.RegisterLogIn();
        clsMainScreen::ShowMainMenue();
        return true;
    }

public:
    static bool ShowLoginScreen()
    {
        system("cls");
        _DrawScreenHeader("Login Screen");

        return _Login();
    }
};