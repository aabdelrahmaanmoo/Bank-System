#include <iostream>
#include "../models/clsUser.h"
#include "clsScreen.h"
#include <iomanip>
using namespace std;

class clsLoginRegisterScreen : protected clsScreen
{
private:
    static void _PrintLoginRegisterRecordLine(clsUser::stLoginRegisterRecord LoginRegisterRecord)
    {
        cout << "| " << setw(15) << left << LoginRegisterRecord.Date;
        cout << "| " << setw(10) << left << LoginRegisterRecord.Time;
        cout << "| " << setw(20) << left << LoginRegisterRecord.UserName;
        cout << "| " << setw(15) << left << LoginRegisterRecord.Permissions;
    }

public:
    static void ShowLoginRegisterScreen()
    {
        vector<clsUser::stLoginRegisterRecord> vUsers = clsUser::GetLoginRegisterList();

        string Title = "Register Login Screen";

        _DrawScreenHeader(Title);

        cout << "\n\t\t\t\t\t(" << vUsers.size() << ") Login.";

        cout << "| " << left << setw(15) << "Date";
        cout << "| " << left << setw(10) << "Time";
        cout << "| " << left << setw(20) << "UserName";
        cout << "| " << left << setw(15) << "Permissions";
        cout << "\n_________________________________________________________________________________________________________\n"
             << endl;

        if (vUsers.size() == 0)
            cout << "\t\t\t\tNo Users Login the System!";
        else
            for (clsUser::stLoginRegisterRecord User : vUsers)
            {
                _PrintLoginRegisterRecordLine(User);
                cout << endl;
            }
        cout << "_________________________________________________________________________________________________________\n"
             << endl;
    }
};