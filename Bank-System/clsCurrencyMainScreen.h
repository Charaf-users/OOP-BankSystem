#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"ClsInputValidate.h"
#include"clsCurrencyListScreen.h"
#include"clsFindCurrencyScreen.h"
#include"clsUpdateCurrencyScreen.h"
#include"clsCurrencyCalculator.h"


using namespace std;

class clsCurrencyMainScreen : protected clsScreen
{
	 

private:

	enum enCurrency {elistCurrency=1,efindCurrency=2,eUpdate=3,eCurrencyCalculator=4,eMainMenu=5 };

	static  short _ReadCurrencyMenue()
	{
		cout << setw(37) << left << "" << " Enter What you want to do [1 to 5] :";
		short choice = ClsInputValidate::ReadNumberBetween<short>(1, 5, "Enter number Between 1 To 5");
		return choice;
	}
	static void _GoBackToCurrencyMainMenue()
	{
		cout << " \nPress any key to go back Currency Main Menu .....";	
		system("pause>0");
		ShowCurrencyMainScreen();
	}
	static void _ShowCurrencyListScreen()
	{
		//cout << " \Cuurency List Screen will be soon In progress .....\n\n";
		clsCurrencyListScreen::ShowCurrencyList();
	
	}
	static void _ShowFindScreen()
	{
		//cout << " \Find  Screen will be soon In progress .....\n\n";
		clsFindCurrencyScreen::showFindCurrencyScreen();
	}
	static void _ShowUpdateScreen()
	{
		//cout << " \n Update Screen will be soon In progress .....\n\n";
		clsUpdateCurrencyScreen::ShowUpdateScreen();

	}
	static void _ShowCurrencyCalculatorScreen()
	{
		//cout << " \nCurrency Calculator Screen will be soon In progress .....\n\n";
		clsCurrencyCalculator::ShowCurrencycalculatorScreen();
	}

	static void _PerformTransactionMenue(enCurrency Currency)
	{
		switch (Currency)
		{
		case enCurrency::elistCurrency:
		{
			system("cls");
			_ShowCurrencyListScreen();
			_GoBackToCurrencyMainMenue();
			break;
		}
		case enCurrency::efindCurrency:
		{
			system("cls");
			_ShowFindScreen();
			_GoBackToCurrencyMainMenue();
			break;
		}
		case enCurrency::eUpdate:
		{
			system("cls");
			_ShowUpdateScreen();
			_GoBackToCurrencyMainMenue();
			break;
		}
		case enCurrency::eCurrencyCalculator:
		{
			system("cls");
			_ShowCurrencyCalculatorScreen();
			_GoBackToCurrencyMainMenue();
			break;
		}
		case enCurrency::eMainMenu:
		{
			
		}
		}
	}



	public:
		static void ShowCurrencyMainScreen()

		{
			
			system("cls");
			_DrawScreenHeader("\t Currency Exchange Main Screen");
			cout << "\n\n";
			cout << setw(37) << left << "" << "==================================================\n";
			cout << setw(37) << left << "" << "\t\t    Currency Exchange Menue\n";
			cout << setw(37) << left << "" << "==================================================\n";
			cout << setw(37) << left << "" << " \t [1]  Currency List.\n";
			cout << setw(37) << left << "" << " \t [2]  Find.\n";
			cout << setw(37) << left << "" << " \t [3]  Update .\n";
			cout << setw(37) << left << "" << " \t [4]  Currency Calculator.\n";
			cout << setw(37) << left << "" << " \t [5]  Main Menu.\n";
			cout << setw(37) << left << "" << "==================================================\n";

			_PerformTransactionMenue((enCurrency)_ReadCurrencyMenue());

	}
	
};

