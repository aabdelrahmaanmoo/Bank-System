#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "clsPerson.h"
#include "../lib/clsString.h"

using namespace std;

class clsBankClient : public clsPerson
{
private:
    //==================== 1. Enums & Properties ====================
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddNewMode = 2
    };

    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkedForDelete = false;
    //==================== 2. Private Data Conversions ====================
    static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
    {
        vector<string> vClientData = clsString::Split(Line, Seperator);

        return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
                             vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
    }
    static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
    {
        string ClientRecord = "";
        ClientRecord += Client.getFirstName() + Seperator;
        ClientRecord += Client.getLastName() + Seperator;
        ClientRecord += Client.getEmail() + Seperator;
        ClientRecord += Client.getPhone() + Seperator;
        ClientRecord += Client.getAccountNumber() + Seperator;
        ClientRecord += Client.getPinCode() + Seperator;
        ClientRecord += to_string(Client.getAccountBalance());

        return ClientRecord;
    }
    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }
    //==================== 3. Private File Operations ====================
    static vector<clsBankClient> _LoadClientsDataFromFile()
    {
        vector<clsBankClient> vClients;
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in); // read Mode
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                vClients.push_back(Client);
            }
            MyFile.close();
        }
        return vClients;
    }
    static void _SaveClientsDataToFile(vector<clsBankClient> vClients)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out); // overwrite

        string DataLine;

        if (MyFile.is_open())
        {
            for (clsBankClient C : vClients)
            {
                if (C.MarkedForDeleted() == false)
                {
                    DataLine = _ConverClientObjectToLine(C);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }
    }
    static void _AddDataLineToFile(string stDataLine)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }
    //==================== 4. Private Backend Operations ====================
    void _Update()
    {
        vector<clsBankClient> vClients;
        vClients = _LoadClientsDataFromFile();
        for (clsBankClient &C : vClients)
        {
            if (C.getAccountNumber() == getAccountNumber())
            {
                C = *this;
                break;
            }
        }
        _SaveClientsDataToFile(vClients);
    }
    void _AddNew()
    {
        _AddDataLineToFile(_ConverClientObjectToLine(*this));
    }

public:
    //==================== 5. Constructor ====================
    clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
                  string AccountNumber, string PinCode, float AccountBalance) : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;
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
    string getAccountNumber() // _Read Only_
    {
        return _AccountNumber;
    }
    void setAccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }
    float getAccountBalance()
    {
        return _AccountBalance;
    }
    void setPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }
    string getPinCode()
    {
        return _PinCode;
    }
    //==================== 8. Find - Exists Operations ====================
    static bool IsClientExist(string AccountNumber)
    {
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        return (!Client.IsEmpty());
    }
    static clsBankClient Find(string AccountNumber)
    {
        fstream File;
        File.open("Clients.txt", ios::in);
        if (File.is_open())
        {
            string Line;
            while (getline(File, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.getAccountNumber() == clsString::ToUpper(AccountNumber))
                {
                    File.close();
                    return Client;
                }
            }
            File.close();
        }
        return _GetEmptyClientObject();
    }
    static clsBankClient Find(string AccountNumber, string PinCode)
    {
        fstream File;
        File.open("Clients.txt", ios::in);
        if (File.is_open())
        {
            string Line;
            while (getline(File, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.getAccountNumber() == clsString::ToUpper(AccountNumber) && Client.getPinCode() == PinCode)
                {
                    File.close();
                    return Client;
                }
            }
            File.close();
        }
        return _GetEmptyClientObject();
    }
    //==================== 9. Save - Delete - AddNew Operations ====================
    static clsBankClient GetAddNewClientObject(string AccountNumber)
    {
        return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }
    enum enSaveResults
    {
        svFaildEmptyObject = 0,
        svSucceeded = 1,
        svFaildAccountNumberExists = 2
    };
    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:
            return enSaveResults::svFaildEmptyObject;

        case enMode::UpdateMode:
            _Update();
            return enSaveResults::svSucceeded;

        case enMode::AddNewMode:
            if (clsBankClient::IsClientExist(_AccountNumber))
            {
                return enSaveResults::svFaildAccountNumberExists;
            }
            else
            {
                _AddNew();
                _Mode = enMode::UpdateMode;

                return enSaveResults::svSucceeded;
            }
            break;
        }
        return enSaveResults::svFaildEmptyObject;
    }
    bool Delete()
    {
        vector<clsBankClient> vClients;
        vClients = _LoadClientsDataFromFile();

        for (clsBankClient &C : vClients)
        {
            if (C._AccountNumber == _AccountNumber)
            {
                C._MarkedForDelete = true;
                break;
            }
        }

        _SaveClientsDataToFile(vClients);
        *this = _GetEmptyClientObject();

        return true;
    }
    //==================== 10. Global Data List Operations ====================
    static vector<clsBankClient> GetClientsList()
    {
        return _LoadClientsDataFromFile();
    }
    static float GetTotalBalances()
    {
        vector<clsBankClient> vClients = clsBankClient::GetClientsList();
        double TotalBalances = 0;

        for (clsBankClient Client : vClients)
        {
            TotalBalances += Client.getAccountBalance();
        }
        return TotalBalances;
    }
    //==================== 11. Transactions ====================
    void Deposit(double Amount)
    {
        _AccountBalance += Amount;
        Save();
    }
    bool Withdraw(double Amount)
    {
        if (Amount > _AccountBalance)
        {
            return false;
        }
        else
        {
            _AccountBalance -= Amount;
            Save();
            return true;
        }
    }
    //==================== 12. Print ====================
    void Print()
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << getFirstName();
        cout << "\nLastName    : " << getLastName();
        cout << "\nFull Name   : " << FullName();
        cout << "\nEmail       : " << getEmail();
        cout << "\nPhone       : " << getPhone();
        cout << "\nAcc. Number : " << _AccountNumber;
        cout << "\nPassword    : " << _PinCode;
        cout << "\nBalance     : " << _AccountBalance;
        cout << "\n___________________\n";
    }
    //==================== 13. Transfer ====================
    bool Transfer(double Amount, clsBankClient &DestinationClient)
    {
        if (Amount > getAccountBalance())
        {
            return false;
        }

        this->Withdraw(Amount);

        DestinationClient.Deposit(Amount);

        return true;
    }
};