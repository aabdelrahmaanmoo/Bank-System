#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../models/clsBankClient.h"
#include "../lib/clsUtil.h"
#include <iomanip>

using namespace std;

class clsTotalBalancesScreen : protected clsScreen
{
private:
    static void _PrintClientRecordBalanceLine(clsBankClient Client)
    {
        cout << "| " << setw(15) << left << Client.getAccountNumber();
        cout << "| " << setw(40) << left << Client.FullName();
        cout << "| " << setw(12) << left << Client.getAccountBalance();
    }

public:
    static void ShowTotalBalances()
    {
        vector<clsBankClient> vClients = clsBankClient::GetClientsList();

        string Title = "Balances List Screen";

        _DrawScreenHeader(Title);

        cout << "\n\t\t\t\t\t(" << vClients.size() << ") Client(s).";

        cout << "\n_____________________________________________________________________________________________________\n"
             << endl;
        cout << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(40) << "Client Name";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n_____________________________________________________________________________________________________\n"
             << endl;

        double TotalBalances = clsBankClient::GetTotalBalances();

        if (vClients.size() == 0)
            cout << "\t\tNo Clients Available In the System!";
        else
            for (clsBankClient Client : vClients)
            {
                _PrintClientRecordBalanceLine(Client);
                cout << endl;
            }

        cout << "_____________________________________________________________________________________________________\n"
             << endl;
        cout << "Total Balances = " << TotalBalances << endl;
        cout << clsUtil::NumberToText(TotalBalances) << endl;
        cout << "_____________________________________________________________________________________________________\n"
             << endl;
    }
};