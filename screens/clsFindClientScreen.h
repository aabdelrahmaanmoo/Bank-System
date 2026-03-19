#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../lib/clsString.h"
#include "../models/clsBankClient.h"
#include "../lib/clsInputValidate.h"

using namespace std;

class clsFindClientScreen : protected clsScreen
{
public:
    static void ShowFindClientScreen()
    {
        _DrawScreenHeader("\tFind Client Screen");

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

        if (!Client1.IsEmpty())
        {
            cout << "\nClient Found :-)\n";
        }
        else
        {
            cout << "\nClient Was not Found :-(\n";
        }

        Client1.Print();
    }
};