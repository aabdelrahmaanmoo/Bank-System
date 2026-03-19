#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../models/clsBankClient.h"
#include "../lib/clsInputValidate.h"

using namespace std;

class clsWithdrawScreen : protected clsScreen
{
public:
    static void ShowWithdrawScreen()
    {
        _DrawScreenHeader("\t   Withdraw Screen");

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

        cout << "\nPlease enter withdraw amount? ";
        double Amount = clsInputValidate::ReadDblNumber();

        while (Amount > Client1.getAccountBalance())
        {
            cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client1.getAccountBalance();
            cout << "\nPlease enter another amount? ";
            Amount = clsInputValidate::ReadDblNumber();
        }

        cout << "\nAre you sure you want to perform this transaction? [Y/N]? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            if (Client1.Withdraw(Amount))
            {
                cout << "\nAmount Withdrawn Successfully.\n";
                cout << "\nNew Balance Is: " << Client1.getAccountBalance() << "\n";
            }
            else
            {
                cout << "\nCannot withdraw, Insufficient Balance!\n";
            }
        }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }
    }
};