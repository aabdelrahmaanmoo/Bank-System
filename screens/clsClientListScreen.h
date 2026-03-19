#pragma once
#include <iostream>
#include "clsScreen.h"
#include "../models/clsBankClient.h"
#include "../lib/clsUtil.h"
#include <iomanip>

using namespace std;

class clsClientListScreen : protected clsScreen
{
private:
    static void PrintClientRecordLine(clsBankClient Client)
    {
        cout << "| " << setw(15) << left << Client.getAccountNumber();
        cout << "| " << setw(20) << left << Client.FullName();
        cout << "| " << setw(12) << left << Client.getPhone();
        cout << "| " << setw(30) << left << Client.getEmail();
        cout << "| " << setw(10) << left << Client.getPinCode();
        cout << "| " << setw(10) << left << Client.getAccountBalance();
    }

public:
    static void ShowClientsList()
    {
        vector<clsBankClient> vClients = clsBankClient::GetClientsList();

        string Title = "Client List Screen";

        _DrawScreenHeader(Title);

        cout << "\n\t\t\t\t\t(" << vClients.size() << ") Client(s).";

        cout << "\n_____________________________________________________________________________________________________________\n"
             << endl;
        cout << "| " << left << setw(15) << "Accout Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(30) << "Email";
        cout << "| " << left << setw(10) << "Pin Code";
        cout << "| " << left << setw(10) << "Balance";
        cout << "\n_____________________________________________________________________________________________________________\n"
             << endl;

        if (vClients.size() == 0)
            cout << "\t\tNo Clients Available In the System!";
        else
            for (clsBankClient Client : vClients)
            {

                PrintClientRecordLine(Client);
                cout << endl;
            }

        cout << "_____________________________________________________________________________________________________________\n"
             << endl;
        cout << "Total Balances = " << clsBankClient::GetTotalBalances() << endl;
        cout << clsUtil::NumberToText(clsBankClient::GetTotalBalances()) << endl;
        cout << "_____________________________________________________________________________________________________________\n"
             << endl;
    }
};