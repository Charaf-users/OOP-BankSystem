#pragma once
#include<iostream>
#include"clsPerson.h"
#include"clsBankClient.h"
#include"clsScreen.h"
#include"ClsInputValidate.h"
#include"ClsDate.h"




using namespace std;




class clsFindClientScreen : protected clsScreen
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


public :

    static void ShowFindClientScreen()
    {
        if (!checkAccesRights(clsUser::enPermissions::pFindClient)) {
            return;
        }
        _DrawScreenHeader("\t Find Client Screen");

        string AccountNumber = "";
        cout <<" \nPlease Enter Client Account Number : ";

        AccountNumber = ClsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << " \nAccount Number is not Found , Please Enter again:\n";
            AccountNumber = ClsInputValidate::ReadString();
        }
        clsBankClient FindClient = clsBankClient::Find(AccountNumber);

        if (!FindClient.IsEmpty()) {
            cout << "\n Client is found :)\n";
        }
        else {
            cout << "\n Client was not Found :( \n";
        }

        _PrintClient(FindClient);
    }



};

