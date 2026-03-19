#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../models/clsUser.h"
#include "../lib/clsInputValidate.h"
#include "clsUserUIHelper.h"

using namespace std;

class clsAddNewUserScreen : protected clsScreen
{
public:
    static void ShowAddNewUserScreen()
    {
        _DrawScreenHeader("Add New User Screen");

        cout << "\nPlease Enter UserName: ";
        string UserName = clsInputValidate::ReadString();
        UserName = clsString::ToLower(UserName);

        while (clsUser::IsUserExist(UserName))
        {
            cout << "\nUserName Is Already Used, Choose another one: ";
            UserName = clsInputValidate::ReadString();
            UserName = clsString::ToLower(UserName);
        }

        clsUser NewUser = clsUser::GetAddNewUserObject(UserName);

        clsUserUIHelper::ReadUserInfo(NewUser);

        clsUser::enSaveResults SaveResult;
        SaveResult = NewUser.Save();

        switch (SaveResult)
        {
        case clsUser::enSaveResults::svSucceeded:
        {
            cout << "\nUser Added Successfully :-)\n";
            NewUser.Print();
            break;
        }
        case clsUser::enSaveResults::svFaildEmptyObject:
        {
            cout << "\nError User was not saved because it's Empty";
            break;
        }
        case clsUser::enSaveResults::svFaildUserExists:
        {
            cout << "\nError User was not saved because UserName is used!\n";
            break;
        }
        }
    }
};