#pragma once
#include<iostream>
#include"clsCurrency.h"
#include"clsScreen.h"
#include"ClsInputValidate.h"

using namespace std;

class clsUpdateCurrencyScreen: protected clsScreen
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
    static float _ReadRate()
    {
        float Rate = 0;
        cout << "\nEnter New Rate :";
         Rate = ClsInputValidate::ReadNumber<float>();
        return Rate;
        
     }

public:

    static  void ShowUpdateScreen()
    {

        _DrawScreenHeader("\t Update Currency Screen ");
        string CurrencyCode = "";
        cout << "\n Please enter Currency Code  : ";
        CurrencyCode = ClsInputValidate::ReadString();
        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << " \n Your Currency Code[" << CurrencyCode << "] is not found , Enter Again :";
            CurrencyCode = ClsInputValidate::ReadString();
        }
        clsCurrency Currency = clsCurrency::FindbyCurrencyCode(CurrencyCode);
        _PrintCurrency(Currency);

        cout << " \n Are you sure you want to update the rate of this Currency y/n ?";
        char Answer = 'n';
        cin >> Answer;
       

        if (Answer == 'Y' || Answer == 'y')
        {
            cout << " \n Update Currency Rate :\n";
            cout << "_________________________\n";
           
            
            Currency.updateRate(_ReadRate());
            cout << " \n Currency Updated successfully";
            _PrintCurrency(Currency);


           
        }
        else
        {
            cout << "\n Currency Not updated ";
        }
       
    }














};

