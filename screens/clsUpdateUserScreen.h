#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../models/clsUser.h"
#include "../lib/clsInputValidate.h"
#include "../lib/clsString.h"
#include "clsUserUIHelper.h"

using namespace std;

class clsUpdateUserScreen : protected clsScreen
{
public:
    static void ShowUpdateUserScreen()
    {
        _DrawScreenHeader("\tUpdate User Screen");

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

        cout << "\nAre you sure you want to update this User? y/n? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            cout << "\n\nUpdate User Info:";
            cout << "\n____________________\n";

            clsUserUIHelper::ReadUserInfo(User1);

            clsUser::enSaveResults SaveResult;
            SaveResult = User1.Save();

            switch (SaveResult)
            {
            case clsUser::enSaveResults::svSucceeded:
            {
                cout << "\nUser Updated Successfully :-)\n";
                User1.Print();
                break;
            }
            case clsUser::enSaveResults::svFaildEmptyObject:
            {
                cout << "\nError User was not saved because it's Empty";
                break;
            }
            }
        }
        else
        {
            cout << "\nUpdate Cancelled.\n";
        }
    }
};