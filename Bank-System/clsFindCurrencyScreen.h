#pragma once
#include<iostream>
#include"clsScreen.h"
#include"ClsInputValidate.h"
#include"clsCurrency.h"

using namespace std;

class clsFindCurrencyScreen : protected clsScreen
{
private:

 

    static void _PrintCurrency(clsCurrency Currency) {

        cout << "\n \nCurrency Card :";

        cout << "\n_________________________________________\n";

        cout << "\n Country            : " << Currency.Country();
        cout << "\n currency Code      : " << Currency.CurrencyCode();
        cout << "\n Currency Name      : " << Currency.CurrencyName();
        cout << "\n Rate               : " << Currency.Rate();
        cout << "\n_________________________________________\n";
    }
    

    static void _showresults(clsCurrency Currency)
    {
        if (!Currency.IsEmpty())
        {
            cout << "\n currency Found :)";
            _PrintCurrency(Currency);
        }
        else {
            cout << "\n currency  not Found :(";
        }
    }
public :
    static void showFindCurrencyScreen()
    {
        _DrawScreenHeader("\t Find Currency Screen");
       
        short Answer=1;
        cout << "\n Find By : [1] Code or [2] country ? ";
        cin >> Answer;
      
        if (Answer == 1)
        {
            string CurrencyCode = "";
            cout << "\n Please Enter Currency Code :";
            CurrencyCode = ClsInputValidate::ReadString();
            clsCurrency  Currency = clsCurrency::FindbyCurrencyCode(CurrencyCode);
            _showresults(Currency);


        }
        else
        {
            string Counrty = "";
            cout << "\n Please Enter Country :";
            Counrty = ClsInputValidate::ReadString();
            clsCurrency  Currency = clsCurrency::FindBycountry(Counrty);
            _showresults(Currency);
        }
       

    }
};

