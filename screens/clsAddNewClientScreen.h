#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../lib/clsString.h"
#include "../models/clsBankClient.h"
#include "../lib/clsInputValidate.h"
#include "clsClientUIHelper.h"

using namespace std;

class clsAddNewClientScreen : protected clsScreen
{
public:
    static void ShowAddNewClientScreen()
    {
        _DrawScreenHeader("Add New Client Screen");

        cout << "\nPlease Enter Account Number: ";
        string AccountNumber = clsInputValidate::ReadString();
        AccountNumber = clsString::ToUpper(AccountNumber);

        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number Is Already Used, Choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
            AccountNumber = clsString::ToUpper(AccountNumber);
        }

        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

        clsClientUIHelper::ReadClientInfo(NewClient);

        clsBankClient::enSaveResults SaveResult;
        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case clsBankClient::enSaveResults::svSucceeded:
        {
            cout << "\nAccount Added Successfully :-)\n";
            NewClient.Print();
            break;
        }
        case clsBankClient::enSaveResults::svFaildEmptyObject:
        {
            cout << "\nError: account was not saved because it's Empty!";
            break;
        }
        case clsBankClient::enSaveResults::svFaildAccountNumberExists:
        {
            cout << "\nError: account was not saved because account number is already used!\n";
            break;
        }
        }
    }
};