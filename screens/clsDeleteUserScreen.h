#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../models/clsUser.h"
#include "../lib/clsInputValidate.h"
#include "../lib/clsString.h"

using namespace std;

class clsDeleteUserScreen : protected clsScreen
{
public:
    static void ShowDeleteUserScreen()
    {
        _DrawScreenHeader("\tDelete User Screen");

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
        User1.Print();

        cout << "\nAre you sure you want to delete this User? [Y/N]? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            if (User1.Delete())
            {
                cout << "\nUser Deleted Successfully :-)\n";
                User1.Print();
            }
            else
            {
                cout << "\nError User Was not Deleted\n";
            }
        }
        else
        {
            cout << "\nUser Deletion Cancelled.\n";
        }
    }
};