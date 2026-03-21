#pragma once
#include <iostream>
#include "../lib/clsDate.h"
#include "../Global.h"

using namespace std;

class clsScreen
{
protected:
    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        cout << "___________________________________________\n\n";
        cout << "\t\t" << Title;
        if (SubTitle != "")
        {
            cout << "\n\t\t" << SubTitle;
        }
        cout << "\n___________________________________________\n\n";

        cout << "\tUser: " << CurrentUser.getUserName() << endl;
        cout << "\tDate: " << clsDate::DateToString(clsDate()) << endl;

        cout << "\n\n";
    }
};