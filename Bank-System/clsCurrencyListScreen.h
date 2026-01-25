#pragma once
#include<iostream>
#include<iomanip>
#include"clsCurrency.h"
#include"clsScreen.h"
#include"ClsDate.h"



using namespace std;

class clsCurrencyListScreen: protected clsScreen
{
private:
    static   void PrintClientRecordLine(clsCurrency Currency)
    {

        cout << setw(8) << left << "" << "| " << setw(30) << left << Currency.Country();
        cout << "| " << setw(8) << left << Currency.CurrencyCode();
        cout << "| " << setw(45) << left << Currency.CurrencyName();
        cout << "| " << setw(10) << left << Currency.Rate();
       

    }
public:
    static void ShowCurrencyList()
    {
        

        vector<clsCurrency>vCurrency = clsCurrency::GetCurrencyList();
        string Title = "\t  Currencies List Screen ";
        string SubTitle = "\t     (" + to_string(vCurrency.size()) + ") Currency ";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "________________________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(30) << "Country";
        cout << "| " << left << setw(8) << "Code";
        cout << "| " << left << setw(45) << "Name";
        cout << "| " << left << setw(10) << "Rate/(1$)";
       
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "________________________________________________________\n" << endl;

        if (vCurrency.size() == 0)
            cout << "\t\t\t\tno Clients Available In the System  go add New Clients :)";
        else
        {
            for (clsCurrency Currency : vCurrency) {
                PrintClientRecordLine(Currency);
                cout << endl;
            }
            cout << setw(8) << left << "" << "\n\t_______________________________________________________";
            cout << "________________________________________________________\n" << endl;

        }




    }
};

