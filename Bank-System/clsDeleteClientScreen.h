#pragma once
#include<iostream>
#include"clsPerson.h"
#include"clsBankClient.h"
#include"ClsInputValidate.h"
#include"clsScreen.h"
#include"clsUser.h"
#include"Global.h"
#include"ClsDate.h"




using namespace std;

class clsDeleteClientScreen: protected clsScreen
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

public:

     static void   ShowDeleteClientScreen()
    {
         if (!checkAccesRights(clsUser::enPermissions::pDeleteClient))
         {
             return;
         }
         _DrawScreenHeader("\t Delete Client Screen");

        string AccountNumber = "";

        cout << "\n Please enter Account Number : ";
        AccountNumber = ClsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number is Not Found ,choose Onther One :";
            AccountNumber = ClsInputValidate::ReadString();
        }

        clsBankClient deleteClient = clsBankClient::Find(AccountNumber);
        _PrintClient(deleteClient);

        cout << "\n Are you sure you want to delete this client (y/n) : ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            if (deleteClient.Delete())
            {
                cout << "Client Deleted Successfully :)\n";
                _PrintClient(deleteClient);

            }
            else
            {
                cout << "\nError Client Was Not Deleted \n";
            }
        }
    }



















};

