#pragma once
#include<iostream>
#include"clsBankClient.h"
#include"ClsInputValidate.h"
#include"clsPerson.h"
#include"clsScreen.h"
#include"ClsDate.h"



using namespace std;


class clsWithdrawScreen : protected clsScreen
{

private:

    static void _PrintClient(clsBankClient Client) {

        cout << "\n CLient Card :";

        cout << "\n_________________________________________\n";

        cout << "\n First Name     : " << Client.FirstName;
        cout << "\n Last Name      : " << Client.LastName;
        cout << "\n Full Name      : " << Client.FullName();
        cout << "\n Email          : " << Client.Email;
        cout << "\n Phone          : " << Client.Phone;
        cout << "\n Account Number : " << Client.AccountNumber();
        cout << "\n Password       : " << Client.PinCode;
        cout << "\n Balance        : " << Client.AccountBalance;

        cout << "\n_________________________________________\n";
    }

    static string _ReadAccountNumber()
    {
        string AccountNumber = "";
        cout << "\nEnter Your Account Number ? :";
        cin >> AccountNumber;

        return AccountNumber;
    }

public:
    static void ShowWithdrawScreen()
    {
        _DrawScreenHeader("\t Withdraw Screen");

        string AccountNumber = "";
        AccountNumber = _ReadAccountNumber();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "This Account Number [" << AccountNumber << "] was not found :(\n";
            AccountNumber = _ReadAccountNumber();
        }
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        double Amount = 0;

        cout << "\n How much you want withraw in this one :";
        Amount = ClsInputValidate::ReadNumber<double>();

        cout << " \nAre you sure want to do this transaction (y/n) ?: ";
        char Answer = 'n';
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            if (Client.Withdraw(Amount))
            {
                cout << "\nAmount Withdrew Successfully.\n";
                cout << "\nNew Balance Is: " << Client.AccountBalance;
            }
            else
            {
                cout << "\nCannot withdraw, Insuffecient Balance!\n";
                cout << "\nAmout to withdraw is: " << Amount;
                cout << "\nYour Balance is: " << Client.AccountBalance;

            }
        }
        else {
            cout << "\nthis Operation is Cancelled";
        }
        
     }


















};

