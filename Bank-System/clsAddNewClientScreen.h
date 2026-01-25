#pragma once
#include<iostream>
#include"clsPerson.h"
#include"clsBankClient.h"
#include"ClsInputValidate.h"
#include"clsScreen.h"
#include<iomanip>
#include"ClsDate.h"


using namespace std;

class clsAddNewClientScreen : protected clsScreen
{


private:

	static void _ReadClientInfo(clsBankClient& Client) {


        cout << " \n Enter Your First Name : ";
        Client.FirstName = ClsInputValidate::ReadString();

        cout << "\n Enter your Last Name : ";
        Client.LastName = ClsInputValidate::ReadString();

        cout << "\n Enter Your Email :";
        Client.Email = ClsInputValidate::ReadString();

        cout << "\n Enter your Phone Number :";
        Client.Phone = ClsInputValidate::ReadString();

        cout << " \n Enter Your Code Pin :  ";
        Client.PinCode = ClsInputValidate::ReadString();


        cout << "\n Enter Your Account  Balance : ";
        Client.AccountBalance = ClsInputValidate::ReadNumber<float>();


    }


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
   static   void ShowAddNewClientScreen()
    {
       if (!checkAccesRights(clsUser::enPermissions::pAddNewClient))
       {
           return;
       }
      
        _DrawScreenHeader("\t Add New Client Screen");
        string AccountNumber = "";

        cout << "\n Please enter Account Number :";
        AccountNumber = ClsInputValidate::ReadString();

        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n Account Number is Aleardy Used,Choose another one : ";
            AccountNumber = ClsInputValidate::ReadString();
        }

        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);
        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResults SaveResult;

        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case clsBankClient::enSaveResults::svSucceeded:
        {
            cout << "\n Account Addeded Successfuly  :) \n";
            _PrintClient(NewClient);
            break;

        }
        case clsBankClient::enSaveResults::svFailEmptyObject:
        {
            cout << "\n Error account was Not saved because it's Empty";
            break;
        }
        case clsBankClient::enSaveResults::svFaildAccountnumberExists:
        {
            cout << "\n Error account was not saved because account number is used !\n";
            break;

        }

        }

    }





























};

