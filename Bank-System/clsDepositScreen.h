#pragma once
#include<iostream>
#include"clsBankClient.h"
#include"ClsInputValidate.h"
#include"clsPerson.h"
#include"clsScreen.h"
#include"ClsDate.h"


using namespace std;




class clsDepositScreen : protected clsScreen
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

    static void ShowDepositScreen()
    {
        _DrawScreenHeader("\t Deposit Screen");

        string AccountNumber = "";

        AccountNumber = _ReadAccountNumber();

        while (!clsBankClient::IsClientExist(AccountNumber)) {

            cout << "\n This Account Number [" << AccountNumber << "] was not found :( .\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        double Amount;
        cout << "\nHow Much do you wanna Deposit in this account ? :\n";
        Amount = ClsInputValidate::ReadNumber<double>();

        cout << " \nAre you sure you wanna this transaction (y/n) ?:\n ";
        char Answer = 'n';
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y') 
        {
            Client.Deposit(Amount);
                cout << "\n Amount Deposited successfuly :)\n";
                cout << "\nNew Balance Is: " << Client.AccountBalance;
            

         }
        else {

            cout << "\nOperation was cancelled.\n";
        }





    }










};

