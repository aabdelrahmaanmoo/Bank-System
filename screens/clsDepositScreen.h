#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../models/clsBankClient.h"
#include "../lib/clsInputValidate.h"

using namespace std;

class clsDepositScreen : protected clsScreen
{
public:
    static void ShowDepositScreen()
    {
        _DrawScreenHeader("Deposit Screen");

        cout << "\nPlease Enter Account Number: ";
        string AccountNumber = clsInputValidate::ReadString();
        AccountNumber = clsString::ToUpper(AccountNumber);

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
            cout << "Please Enter Account Number: ";
            AccountNumber = clsInputValidate::ReadString();
            AccountNumber = clsString::ToUpper(AccountNumber);
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        Client1.Print();

        cout << "\nPlease enter deposit amount? ";
        double Amount = clsInputValidate::ReadDblNumber();

        cout << "\nAre you sure you want to perform this transaction? [Y/N]? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            Client1.Deposit(Amount);
            cout << "\nAmount Deposited Successfully.\n";
            cout << "\nNew Balance Is: " << Client1.getAccountBalance() << "\n";
        }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }
    }
};