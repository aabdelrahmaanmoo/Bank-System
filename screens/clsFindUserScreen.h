#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../models/clsUser.h"
#include "../lib/clsInputValidate.h"
#include "../lib/clsString.h"

using namespace std;

class clsFindUserScreen : protected clsScreen
{
public:
    static void ShowFindUserScreen()
    {
        _DrawScreenHeader("\t  Find User Screen");

        cout << "\nPlease Enter UserName: ";
        string UserName = clsInputValidate::ReadString();
        UserName = clsString::ToLower(UserName);

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\nUser is not found, choose another one: ";
            UserName = clsInputValidate::ReadString();
            UserName = clsString::ToLower(UserName);
        }

        clsUser User1 = clsUser::Find(UserName);

        if (!User1.IsEmpty())
        {
            cout << "\nUser Found :-)\n";
        }
        else
        {
            cout << "\nUser Was not Found :-(\n";
        }

        User1.Print();
    }
};