#pragma once
#include <iostream>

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
    }
};