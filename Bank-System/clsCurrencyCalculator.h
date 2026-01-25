#pragma once
#include<iostream>
#include"clsCurrency.h"
#include"clsScreen.h"
#include"ClsInputValidate.h"

using namespace std;
class clsCurrencyCalculator: protected clsScreen

{

private:

    static void _PrintCurrency(clsCurrency Currency,string Title=" Currency Card :") {

        cout << "\n "<<Title<<endl;

        cout << "\n_________________________________________\n";

        cout << "\n Country            : " << Currency.Country();
        cout << "\n currency Code      : " << Currency.CurrencyCode();
        cout << "\n Currency Name      : " << Currency.CurrencyName();
        cout << "\n Rate               : " << Currency.Rate();
        cout << "\n_________________________________________\n";
    }
    static clsCurrency _GetCurrency(string Message)
    {
        string CurrencyCode;
        cout << Message << endl;
        CurrencyCode = ClsInputValidate::ReadString();
        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {

            cout << " \n currency Code [" << CurrencyCode << "] is not found,Enter again: ";
            CurrencyCode = ClsInputValidate::ReadString();
        }
        clsCurrency Currency = clsCurrency::FindbyCurrencyCode(CurrencyCode);

        return Currency;

    }

    static float _ReadAmount()
    {
        float Amount = 0;
        cout << "\n Enter Amount To Exchange :";
        Amount = ClsInputValidate::ReadNumber<float>();
        return Amount;
    }
    static void _PerformCurrencyCalculator(float Amount , clsCurrency CurrencyFrom,clsCurrency CurrencyTo)

    {
        _PrintCurrency(CurrencyFrom, " Convert From ");
        float AmountInUSD = CurrencyFrom.ConvertToUSD(Amount);

        cout << Amount << " " << CurrencyFrom.CurrencyCode() << " = " << AmountInUSD << " USD \n";

        if (CurrencyTo.CurrencyCode() == "USD")
        {
            return;

        }

        cout << "\n Converting From USD To :";
        _PrintCurrency(CurrencyFrom, " Convert To ");

        float AmountInCurrencyTo = CurrencyFrom.ConvertformUsdToOther(Amount, CurrencyTo);

        cout << Amount << " " << CurrencyFrom.CurrencyCode() << " = " << AmountInCurrencyTo<<"  " << CurrencyTo.CurrencyCode();
     
      
       

    }

    
    

public :

    static  void ShowCurrencycalculatorScreen()
    {

       
       
         
        char Continue = 'y';
       
       while(Continue=='Y'|| Continue=='y')
        {

           system("cls");
           
           _DrawScreenHeader("\t Currency Calculator Screen");

           clsCurrency CurrencyFrom = _GetCurrency("\n Enter Your Fisrt Currency Code :");
           clsCurrency CurrencyTo = _GetCurrency("\n Enter Your Second Currency Code :");
           float Amount = _ReadAmount();
            
            _PerformCurrencyCalculator(Amount, CurrencyFrom, CurrencyTo);

            cout << "\n Do you want to perform onther calculation (y/n):";
           
            cin >> Continue;
            
            
       } 

     
    }
















};

