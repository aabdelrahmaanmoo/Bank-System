#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "../lib/clsString.h"
#include "../lib/clsDate.h"
using namespace std;

class clsUser : public clsPerson
{
public:
    struct stLoginRegisterRecord
    {
        string Date;
        string Time;
        string UserName;
        int Permissions;
    };

private:
    //==================== 1. Enums & Properties ====================
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddNewMode = 2
    };
    enMode _Mode;
    string _UserName;
    string _Password;
    int _Permissions;
    bool _MarkedForDelete = false;
    //==================== 2. Private Data Conversions ====================
    static clsUser _ConvertLinetoUserObject(string Line, string Seperator = "#//#")
    {
        vector<string> vUserData = clsString::Split(Line, Seperator);

        return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2],
                       vUserData[3], vUserData[4], vUserData[5], stoi(vUserData[6]));
    }
    static string _ConverUserObjectToLine(clsUser User, string Seperator = "#//#")
    {
        string UserRecord = "";
        UserRecord += User.getFirstName() + Seperator;
        UserRecord += User.getLastName() + Seperator;
        UserRecord += User.getEmail() + Seperator;
        UserRecord += User.getPhone() + Seperator;
        UserRecord += User.getUserName() + Seperator;
        UserRecord += User.getPassword() + Seperator;
        UserRecord += to_string(User.getPermissions());

        return UserRecord;
    }
    static clsUser _GetEmptyUserObject()
    {
        return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }
    string _PrepareLogInRecord(string Seperator = "#//#")
    {
        string LoginRecord = "";
        LoginRecord += clsDate::DateToString(clsDate()) + Seperator;
        LoginRecord += clsDate::GetSystemTime() + Seperator;
        LoginRecord += getUserName() + Seperator;
        LoginRecord += to_string(getPermissions());

        return LoginRecord;
    }
    static stLoginRegisterRecord _ConvertLoginRegisterLineToRecord(string Line, string Seperator = "#//#")
    {
        stLoginRegisterRecord LoginRegisterRecord;

        vector<string> LoginRegisterDataLine = clsString::Split(Line, Seperator);

        LoginRegisterRecord.Date = LoginRegisterDataLine[0];
        LoginRegisterRecord.Time = LoginRegisterDataLine[1];
        LoginRegisterRecord.UserName = LoginRegisterDataLine[2];
        LoginRegisterRecord.Permissions = stoi(LoginRegisterDataLine[3]);

        return LoginRegisterRecord;
    }
    //==================== 3. Private File Operations ====================
    static vector<clsUser> _LoadUsersDataFromFile()
    {
        vector<clsUser> vUsers;
        fstream MyFile;
        MyFile.open("Users.txt", ios::in); // read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObject(Line);
                vUsers.push_back(User);
            }
            MyFile.close();
        }
        return vUsers;
    }
    static void _SaveUsersDataToFile(vector<clsUser> vUsers)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out); // overwrite
        string DataLine;

        if (MyFile.is_open())
        {
            for (clsUser U : vUsers)
            {
                if (U.MarkedForDeleted() == false)
                {
                    DataLine = _ConverUserObjectToLine(U);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }
    }
    static void _AddDataLineToFile(string stDataLine)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }
    //==================== 4. Private Backend Operations ====================
    void _Update()
    {
        vector<clsUser> _vUsers = _LoadUsersDataFromFile();

        for (clsUser &U : _vUsers)
        {
            if (U.getUserName() == getUserName())
            {
                U = *this;
                break;
            }
        }
        _SaveUsersDataToFile(_vUsers);
    }
    void _AddNew()
    {
        _AddDataLineToFile(_ConverUserObjectToLine(*this));
    }

public:
    //==================== 5. Constructor ====================
    clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone,
            string UserName, string Password, int Permissions) : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _UserName = UserName;
        _Password = Password;
        _Permissions = Permissions;
    }
    //==================== 6. Object State Methods ====================
    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }
    bool MarkedForDeleted()
    {
        return _MarkedForDelete;
    }
    //==================== 7. Getters & Setters ====================
    string getUserName()
    {
        return _UserName;
    }
    void setUserName(string UserName)
    {
        _UserName = UserName;
    }
    string getPassword()
    {
        return _Password;
    }
    void setPassword(string Password)
    {
        _Password = Password;
    }
    int getPermissions()
    {
        return _Permissions;
    }
    void setPermissions(int Permissions)
    {
        _Permissions = Permissions;
    }
    //==================== 8. Find - Exists Operations ====================
    static clsUser Find(string UserName)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::in); // read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObject(Line);
                if (User.getUserName() == UserName)
                {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return _GetEmptyUserObject();
    }
    static clsUser Find(string UserName, string Password)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::in); // read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObject(Line);
                if (User.getUserName() == UserName && User.getPassword() == Password)
                {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return _GetEmptyUserObject();
    }
    static bool IsUserExist(string UserName)
    {
        clsUser User = clsUser::Find(UserName);
        return (!User.IsEmpty());
    }
    //==================== 9. Save - Delete - AddNew Operations ====================
    enum enSaveResults
    {
        svFaildEmptyObject = 0,
        svSucceeded = 1,
        svFaildUserExists = 2
    };
    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:
        {
            return enSaveResults::svFaildEmptyObject;
        }
        case enMode::UpdateMode:
        {
            _Update();
            return enSaveResults::svSucceeded;
            break;
        }
        case enMode::AddNewMode:
        {
            if (clsUser::IsUserExist(_UserName))
            {
                return enSaveResults::svFaildUserExists;
            }
            else
            {
                _AddNew();
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }
            break;
        }
        }
        return enSaveResults::svFaildEmptyObject;
    }
    bool Delete()
    {
        vector<clsUser> _vUsers = _LoadUsersDataFromFile();

        for (clsUser &U : _vUsers)
        {
            if (U.getUserName() == _UserName)
            {
                U._MarkedForDelete = true;
                break;
            }
        }

        _SaveUsersDataToFile(_vUsers);
        *this = _GetEmptyUserObject();

        return true;
    }
    static clsUser GetAddNewUserObject(string UserName)
    {
        return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
    }
    //==================== 10. Global Data List Operations ====================
    static vector<clsUser> GetUsersList()
    {
        return _LoadUsersDataFromFile();
    }
    //==================== 12. Print ====================
    void Print()
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << getFirstName();
        cout << "\nLastName    : " << getLastName();
        cout << "\nFull Name   : " << FullName();
        cout << "\nEmail       : " << getEmail();
        cout << "\nPhone       : " << getPhone();
        cout << "\nUser Name   : " << _UserName;
        cout << "\nPassword    : " << _Password;
        cout << "\nPermissions : " << _Permissions;
        cout << "\n___________________\n";
    }
    //==================== 13. Permissions ====================
    enum enPermissions
    {
        eAll = -1,
        pListClients = 1,
        pAddNewClient = 2,
        pDeleteClient = 4,
        pUpdateClients = 8,
        pFindClient = 16,
        pTranactions = 32,
        pManageUsers = 64,
        pRegisterLogIn = 128
    };
    bool CheckAccessPermission(enPermissions Permission)
    {
        if (this->getPermissions() == enPermissions::eAll)
        {
            return true;
        }
        else if ((this->getPermissions() & Permission) == Permission)
        {
            return true;
        }
        else
            return false;
    }
    //==================== 14. Register LogIn ====================
    void RegisterLogIn()
    {

        string stDataLine = _PrepareLogInRecord();

        fstream MyFile;
        MyFile.open("RegisterLogin.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }
    static vector<stLoginRegisterRecord> GetLoginRegisterList()
    {
        vector<stLoginRegisterRecord> vLoginRegisterRecord;

        fstream File;
        File.open("RegisterLogin.txt", ios::in);

        if (File.is_open())
        {
            string Line;
            stLoginRegisterRecord LoginRegisterRecord;
            while (getline(File, Line))
            {
                LoginRegisterRecord = _ConvertLoginRegisterLineToRecord(Line);
                vLoginRegisterRecord.push_back(LoginRegisterRecord);
            }
            File.close();
        }
        return vLoginRegisterRecord;
    }
};