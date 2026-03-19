#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../lib/clsString.h"
#include "../models/clsBankClient.h"
#include "../lib/clsInputValidate.h"
#include "clsClientUIHelper.h"

using namespace std;

class clsUpdateClientScreen : protected clsScreen
{
public:
    static void ShowUpdateClientScreen()
    {
        _DrawScreenHeader("\tUpdate Client Screen");

        cout << "\nPlease Enter client Account Number: ";
        string AccountNumber = clsInputValidate::ReadString();
        AccountNumber = clsString::ToUpper(AccountNumber);

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
            AccountNumber = clsString::ToUpper(AccountNumber);
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        Client.Print();

        cout << "\n\nUpdate Client Info:";
        cout << "\n____________________\n";
        clsClientUIHelper::ReadClientInfo(Client);

        clsBankClient::enSaveResults SaveResult;
        SaveResult = Client.Save();

        if (SaveResult == clsBankClient::enSaveResults::svSucceeded)
        {
            cout << "\nAccount Updated Successfully :-)\n";
            Client.Print();
        }
        else if (SaveResult == clsBankClient::enSaveResults::svFaildEmptyObject)
        {
            cout << "\nError account was not saved because it's Empty!\n";
        }
    }
};