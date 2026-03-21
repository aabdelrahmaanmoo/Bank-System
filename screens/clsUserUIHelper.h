#pragma once
#include <iostream>
#include "../models/clsUser.h"
#include "../lib/clsInputValidate.h"

using namespace std;

class clsUserUIHelper
{
public:
    static int ReadPermissionsToSet()
    {
        int Permissions = 0;
        char Answer = 'n';

        cout << "\nDo you want to give full access? [Y/N] ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            return -1;
        }

        cout << "\nDo you want to give access to : \n ";

        cout << "\nShow Client List? [Y/N] ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
            Permissions += 1;

        cout << "\nAdd New Client? [Y/N] ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
            Permissions += 2;

        cout << "\nDelete Client? [Y/N] ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
            Permissions += 4;

        cout << "\nUpdate Client? [Y/N] ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
            Permissions += 8;

        cout << "\nFind Client? [Y/N] ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
            Permissions += 16;

        cout << "\nTransactions? [Y/N] ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
            Permissions += 32;

        cout << "\nManage Users? [Y/N] ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
            Permissions += 64;

        cout << "\nRegister LogIn List? [Y/N] ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
            Permissions += 128;

        return Permissions;
    }

    static void ReadUserInfo(clsUser &User)
    {
        cout << "\nEnter FirstName: ";
        User.setFirstName(clsInputValidate::ReadString());

        cout << "\nEnter LastName: ";
        User.setLastName(clsInputValidate::ReadString());

        cout << "\nEnter Email: ";
        User.setEmail(clsInputValidate::ReadString());

        cout << "\nEnter Phone: ";
        User.setPhone(clsInputValidate::ReadString());

        cout << "\nEnter Password: ";
        User.setPassword(clsInputValidate::ReadString());

        cout << "\nEnter Permissions: ";
        User.setPermissions(ReadPermissionsToSet());
    }
};