#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../models/clsBankClient.h"
#include "../lib/clsString.h"
#include "../lib/clsInputValidate.h"
using namespace std;

class clsTransferScreen : protected clsScreen
{
private:
    static void _PrintTransferCard(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________________________________________\n";
        cout << "\nFull Name      : " << Client.FullName();
        cout << "\nAccount Number : " << Client.getAccountNumber();
        cout << "\nBalance        : " << Client.getAccountBalance();
        cout << "\n___________________________________________________\n";
    }

    static string _ReadAccountNumber(string Message)
    {
        string AccountNumber;
        cout << Message;
        AccountNumber = clsInputValidate::ReadString();
        AccountNumber = clsString::ToUpper(AccountNumber);

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
            AccountNumber = clsString::ToUpper(AccountNumber);
        }
        return AccountNumber;
    }

public:
    static void ShowTransferScreen()
    {
        _DrawScreenHeader("\tTransfer Screen");

        string AccountNumber1 = _ReadAccountNumber("\nPlease Enter Account Number To Transfer From: ");
        clsBankClient Client1 = clsBankClient::Find(AccountNumber1);
        _PrintTransferCard(Client1);

        string AccountNumber2 = _ReadAccountNumber("\nPlease Enter Account Number To Transfer To: ");
        while (AccountNumber1 == AccountNumber2)
        {
            cout << "\nYou cannot transfer to the same account! Choose another one.\n";
            AccountNumber2 = _ReadAccountNumber("\nPlease Enter Account Number To Transfer To: ");
        }
        clsBankClient Client2 = clsBankClient::Find(AccountNumber2);
        _PrintTransferCard(Client2);

        cout << "\nPlease enter Transfer Amount? ";
        double Amount = clsInputValidate::ReadDblNumber();

        while (Amount > Client1.getAccountBalance())
        {
            cout << "\nAmount Exceeds the available Balance, Enter another Amount? ";
            Amount = clsInputValidate::ReadDblNumber();
        }

        cout << "\nAre you sure you want to perform this operation? [Y/N]? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            if (Client1.Transfer(Amount, Client2))
            {
                cout << "\nTransfer done successfully.\n";
            }
            else
            {
                cout << "\nTransfer Failed.\n";
            }

            _PrintTransferCard(Client1);
            _PrintTransferCard(Client2);
        }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }
    }
};