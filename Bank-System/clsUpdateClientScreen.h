#pragma once

#include<iostream>
#include"clsPerson.h"
#include"clsBankClient.h"
#include"ClsInputValidate.h"
#include"clsScreen.h"
#include<iomanip>
#include"ClsDate.h"




using namespace std;






class clsUpdateClientScreen : protected clsScreen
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
    static void ShowUpdateClientScreen()
    {
        if (!checkAccesRights(clsUser::enPermissions::pUpdateClients))
        {
            return;
        }
       
        _DrawScreenHeader("\t Update Client Screen ");

        string AccountNumber = "";

        cout << "\nPlease Enter Client Account Number : ";
        AccountNumber = ClsInputValidate::ReadString();


        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number is Not Found ,choose Onther One :";
            AccountNumber = ClsInputValidate::ReadString();
        }


        clsBankClient UpdateClient = clsBankClient::Find(AccountNumber);
         _PrintClient(UpdateClient);
         cout << "\nAre you sure you want to update this client y/n? ";

         char Answer = 'n';
         cin >> Answer;

         if (Answer == 'y' || Answer == 'Y')
         {
             cout << "\n Update Client Info :";
             cout << "\n______________________________________\n";

             _ReadClientInfo(UpdateClient);
             //ReadClientInfo(Client1);
             clsBankClient::enSaveResults SaveResult;


             SaveResult = UpdateClient.Save();

             switch (SaveResult)
             {
             case clsBankClient::enSaveResults::svSucceeded:
             {
                 cout << "\n Account Updated Successfully :) \n";
                 _PrintClient(UpdateClient);
                 break;

             }
             case clsBankClient::enSaveResults::svFailEmptyObject:
             {
                 cout << "\n Error account was not saved because is Empty try again  :(";
                 break;

             }
             }
         }


    }



























};

