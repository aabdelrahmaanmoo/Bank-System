#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../models/clsBankClient.h"
#include "../lib/clsInputValidate.h"

using namespace std;

class clsDeleteClientScreen : protected clsScreen
{
public:
    static void ShowDeleteClientScreen()
    {
        _DrawScreenHeader("\tDelete Client Screen");

        cout << "\nPlease Enter Account Number: ";
        string AccountNumber = clsInputValidate::ReadString();
        AccountNumber = clsString::ToUpper(AccountNumber);

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
            AccountNumber = clsString::ToUpper(AccountNumber);
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);

        Client1.Print();

        cout << "\nAre you sure you want to delete this client? [Y/N]";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            if (Client1.Delete())
            {
                cout << "\nClient Deleted Successfully :-)\n";
                Client1.Print();
            }
            else
            {
                cout << "\nError Client Was not Deleted\n";
            }
        }
        else
        {
            cout << "\nClient Deletion Cancelled.\n";
        }
    }
};