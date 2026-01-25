#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsPerson.h"
#include"ClsInputValidate.h"
#include"clsBankClient.h"
#include"Global.h"


using namespace std;

class clsTransferScreen : protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client) {

        cout << "\n CLient Card :";

        cout << "\n_________________________________________\n";



        cout << "\n Full Name      : " << Client.FullName();
        cout << "\n Account Number : " << Client.AccountNumber();
        cout << "\n Balance        : " << Client.AccountBalance;

        cout << "\n_________________________________________\n";
    }
    static string _ReadAccountNumber()
    {
        string AccountNumber = "";
   
        AccountNumber = ClsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber)) {

            cout << "\n This Account Number [" << AccountNumber << "] was not found :( .\n";
            AccountNumber = ClsInputValidate::ReadString();
        }


        return AccountNumber;
    }

    static double ReadAmount(clsBankClient SourceClient)
    {
        double Amount;
        cout << "\nEnter Transfer Amount ? :";
        Amount = ClsInputValidate::ReadNumber<double>();
        if (Amount > SourceClient.AccountBalance) {
            cout << "\n Amount Exceeds the Available Balance ,Enter another Amount :";
            Amount = ClsInputValidate::ReadNumber<double>();
        }
        return Amount;
    }
  
public:
    static void showTransferScreen()
    {
        _DrawScreenHeader("\t Deposit Screen");

        
        cout << "\n \n Please Enter  Account Number  To Transfer From  :";
       

        clsBankClient Client = clsBankClient::Find(_ReadAccountNumber());
        _PrintClient(Client);

        cout << " \n\nPlease Enter  Account Number  To Transfer To  :";

       
        clsBankClient Client2 = clsBankClient::Find(_ReadAccountNumber());
        _PrintClient(Client2);

        double Amount;
 
        Amount = ReadAmount(Client);


        cout << " \nAre you sure you wanna  Perform this Operation  (y/n) ?:";
        char Answer = 'n';
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            if (Client.Transfer( Client2, Amount,currentUser.UserName))
            {


                cout << "\n Transfer Done successfuly :)\n";
                _PrintClient(Client);

                _PrintClient(Client2);
            }
            else
            {

                cout << "\Transfer was Failled.\n";
            }


        }
        else {

            cout << "\nOperation was cancelled.\n";
        }
    }

};

