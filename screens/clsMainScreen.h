#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "../lib/clsInputValidate.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsers.h"
#include "clsLoginRegisterScreen.h"
#include "../Global.h"

using namespace std;

class clsMainScreen : protected clsScreen
{
private:
    enum enMainMenueOptions
    {
        eExit = 0,
        eListClients = 1,
        eAddNewClient = 2,
        eDeleteClient = 3,
        eUpdateClient = 4,
        eFindClient = 5,
        eShowTransactionsMenue = 6,
        eManageUsers = 7,
        eRegisterLogIn = 8
    };

    static short _ReadMainMenueOption()
    {
        cout << "\nChoose what do you want to do? [1-8] [0] To Logout? ";
        short Choice = clsInputValidate::ReadShortNumberBetween(0, 8, "Enter Number between [0-8]? ");
        return Choice;
    }
    static void _GoBackToMainMenue()
    {
        cout << "Press any key to go back to Main Menue...\n";
        system("pause>0");
        ShowMainMenue();
    }

    static void _ShowAllClientsScreen()
    {
        if (!CurrentUser.CheckAccessPermission(clsUser::enPermissions::pListClients))
        {
            cout << "Access Denied! Contact your Admin.";
            return;
        }
        clsClientListScreen::ShowClientsList();
    }

    static void _ShowAddNewClientsScreen()
    {
        if (!CurrentUser.CheckAccessPermission(clsUser::enPermissions::pAddNewClient))
        {
            cout << "Access Denied! Contact your Admin.";
            return;
        }
        clsAddNewClientScreen::ShowAddNewClientScreen();
    }

    static void _ShowDeleteClientScreen()
    {
        if (!CurrentUser.CheckAccessPermission(clsUser::enPermissions::pDeleteClient))
        {
            cout << "Access Denied! Contact your Admin.";
            return;
        }
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }

    static void _ShowUpdateClientScreen()
    {
        if (!CurrentUser.CheckAccessPermission(clsUser::enPermissions::pUpdateClients))
        {
            cout << "Access Denied! Contact your Admin.";
            return;
        }
        clsUpdateClientScreen::ShowUpdateClientScreen();
    }

    static void _ShowFindClientScreen()
    {
        if (!CurrentUser.CheckAccessPermission(clsUser::enPermissions::pFindClient))
        {
            cout << "Access Denied! Contact your Admin.";
            return;
        }
        clsFindClientScreen::ShowFindClientScreen();
    }

    static void _ShowTransactionsMenue()
    {
        if (!CurrentUser.CheckAccessPermission(clsUser::enPermissions::pTranactions))
        {
            cout << "Access Denied! Contact your Admin.";
            return;
        }
        clsTransactionsScreen::ShowTransactionsMenue();
    }

    static void _ShowManageUsersMenue()
    {
        if (!CurrentUser.CheckAccessPermission(clsUser::enPermissions::pManageUsers))
        {
            cout << "Access Denied! Contact your Admin.";
            return;
        }
        clsManageUsersScreen::ShowManageUsersMenue();
    }
    static void _ShowLoginRegisterscreen()
    {
        if (!CurrentUser.CheckAccessPermission(clsUser::enPermissions::pRegisterLogIn))
        {
            cout << "Access Denied! Contact your Admin.";
            return;
        }
        clsLoginRegisterScreen::ShowLoginRegisterScreen();
    }

    static void _Logout()
    {
        CurrentUser = CurrentUser.Find("", "");
    }

    static void _PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
    {
        switch (MainMenueOption)
        {
        case enMainMenueOptions::eListClients:
        {
            system("cls");
            _ShowAllClientsScreen();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenueOptions::eAddNewClient:
            system("cls");
            _ShowAddNewClientsScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eDeleteClient:
            system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eUpdateClient:
            system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eFindClient:
            system("cls");
            _ShowFindClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eShowTransactionsMenue:
            system("cls");
            _ShowTransactionsMenue();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eManageUsers:
            system("cls");
            _ShowManageUsersMenue();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eRegisterLogIn:
            system("cls");
            _ShowLoginRegisterscreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eExit:
            system("cls");
            _Logout();
            break;
        }
    }

public:
    static void ShowMainMenue()
    {
        system("cls");

        _DrawScreenHeader("Main Screen");

        cout << "===========================================\n";
        cout << "\t\tMain Menue\n";
        cout << "===========================================\n";
        cout << "\t[1] Show Client List.\n";
        cout << "\t[2] Add New Client.\n";
        cout << "\t[3] Delete Client.\n";
        cout << "\t[4] Update Client Info.\n";
        cout << "\t[5] Find Client.\n";
        cout << "\t[6] Transactions.\n";
        cout << "\t[7] Manage Users.\n";
        cout << "\t[8] Login Register.\n";
        cout << "\t[0] Logout.\n";
        cout << "===========================================\n";

        _PerfromMainMenueOption((enMainMenueOptions)_ReadMainMenueOption());
    }
};