#pragma once
#include<iostream>
#include"clsBankClient.h"
#include<iomanip>
#include"clsScreen.h"
#include"ClsUtility.h"
#include"ClsDate.h"



using namespace std;

class clsTotalBalancesScreen : protected clsScreen
{

private:
	static void _PrintClientRecordBalanceLine(clsBankClient Client)
    {

        cout << setw(25) << left << "" << "| " << setw(15) << left << Client.AccountNumber();
        cout << "| " << setw(40) << left << Client.FullName();
        cout << "| " << setw(12) << left << Client.AccountBalance;

    }

public:

    static void ShowTotalBalances()
    {
        vector<clsBankClient> vClients = clsBankClient::GetclientsList();
        cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client (s)";
        cout << setw(25) << left << "" << "\n\t\t_______________________________________________________";
        cout << "__________________________\n" << endl;

        cout << setw(25) << left << "" << "| " << setw(15) << left << "AccountNumber";
        cout << "| " << setw(40) << left << "Client Name";
        cout << "| " << setw(12) << left << "AccountBalance";
        cout << setw(25) << left << "" << "\n\t\t_______________________________________________________";
        cout << "__________________________\n" << endl;

        double TotalBalances = clsBankClient::GetTotalBalances();

        if (vClients.size() == 0)
            cout << "\t\t\t\tno Clients Available In the System  go add New Clients :)";
        else
        {
            for (clsBankClient Client : vClients) {
                _PrintClientRecordBalanceLine(Client);
                cout << endl;
            }
            cout << setw(25) << left << "" << "\n\t\t_______________________________________________________";
            cout << "__________________________\n" << endl;
            cout << setw(8) << left << "" << "\t\t\t\t\t\t\t     Total Balances = " << TotalBalances << endl;
            cout << setw(8) << left << "" << "\t\t\t\t  ( " << ClsUtility::NumberToText(TotalBalances) << ")";
        }

    }




};

