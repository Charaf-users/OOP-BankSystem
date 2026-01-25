#pragma once

#include<iostream>
#include<iomanip>
#include"ClsInputValidate.h"
#include"clsScreen.h"
#include"clsClientListScreen.h"
#include"clsAddNewClientScreen.h"
#include"clsDeleteClientScreen.h"
#include"clsUpdateClientScreen.h"
#include"clsFindClientScreen.h"
#include"clsTransactionsScreen.h"
#include"clsManageUsersScreen.h"
#include"clsLoginScreen.h"
#include"Global.h"
#include"ClsDate.h"
#include"clsRegisterLoginScreen.h"
#include"clsCurrencyMainScreen.h"


using namespace std;



class clsMainScreen: protected clsScreen
{

private:
	enum enMainMenuOption {
		eListClients=1,eAddNewClient=2,eDeleteClient=3,
		eUpdateClient=4,eFindClient=5,eShowTransactionsMenu=6,
		eManageusers=7,eLoginRogister=8,eCurrencyExchange=9, eLogOut = 10
	};

	static short _ReadMainMenuOption()
	{
		cout << setw(37) << left << "" << " Choose what do you want to do ? [1 to 10] : ";
		short choice =  ClsInputValidate::  ReadNumberBetween<short>(1, 10, "Enter Number between 1 to 10 ?: ");
		return choice;
	}
	static void _GoBackToMainMenue()
	{
		cout << setw(37) << left << "" << "\n\n Press any Key to go back to Main Menue ...\n";
		system("pause>0");
		ShowMainMenue();
	}
	static void _ShowAllClientsScreen()
	{
		//cout << "\n Client List Screen will be here soon .....\n";
		clsClientListScreen::ShowClientList();
	}
	static void _ShowAddNewClientsScreen()
	{
		//cout << "\n  Add New Client  Screen will be here soon .....\n";
		clsAddNewClientScreen::ShowAddNewClientScreen();
	}
	static void _ShowDeleteClientsScreen()
	{
		//cout << "\n Delete Client Screen will be here soon .....\n";
		clsDeleteClientScreen::ShowDeleteClientScreen();
	}
	static void _ShowUpdateClientsScreen()
	{
		//cout << "\n Update Client Screen will be here soon .....\n";
		clsUpdateClientScreen::ShowUpdateClientScreen();
	}
	static void _ShowFindClientsScreen()
	{
		//cout << "\n Find Screen will be here soon .....\n";
		clsFindClientScreen::ShowFindClientScreen();

	}
	static void _ShowTransactionsMenu()
	{
		//cout << "\n Transactions Screen will be here soon .....\n";

		clsTransactionsScreen::ShowTransactionMenue();
	}
	static void _ShowManageUsersMenu()
	{
		//cout << "\n Manage users Screen will be here soon .....\n";
		clsManageUsersScreen::ShowManageUserScreen();
	}
	static void _ShowRegisterLoginScreen()
	{
		//cout << "\nLogin Register screen will be here soon .....\n";
		clsRegisterloginScreen::ShowLoginRegisterList();
	}
	static void _ShowCurrencyExchangeScreen()
	{
		//cout << "\Currency Exchange screen will be here soon .....\n";
		clsCurrencyMainScreen::ShowCurrencyMainScreen();
	}

	static void _LogOut()
	{
		currentUser = clsUser::Find("", "");
	}

	static void _PerformMainMenueOption(enMainMenuOption MainMenuOption)
	{
		switch (MainMenuOption)
		{
		case enMainMenuOption::eListClients:
		{
			system("cls");
			_ShowAllClientsScreen();
			_GoBackToMainMenue();
			break;
		}
		case enMainMenuOption::eAddNewClient:
		{
			system("cls");
			_ShowAddNewClientsScreen();
			_GoBackToMainMenue();
			break;
		}
		case enMainMenuOption::eDeleteClient:
		{
			system("cls");
			_ShowDeleteClientsScreen();
			_GoBackToMainMenue();
			break;
		}
		case enMainMenuOption::eUpdateClient:
		{
			system("cls");
			_ShowUpdateClientsScreen();
			_GoBackToMainMenue();
			break;
		}
		case enMainMenuOption::eFindClient:
		{
			system("cls");
			_ShowFindClientsScreen();
			_GoBackToMainMenue();
			break;
		}
		case enMainMenuOption::eShowTransactionsMenu:
		{
			system("cls");
			_ShowTransactionsMenu();
			_GoBackToMainMenue();
			break;
		}
		case enMainMenuOption::eManageusers:
		{
			system("cls");
			_ShowManageUsersMenu();
			_GoBackToMainMenue();
			break;
		}
		case enMainMenuOption::eLoginRogister:
		{
			system("cls");
			_ShowRegisterLoginScreen();
			_GoBackToMainMenue();
			break;

		}
		case enMainMenuOption::eCurrencyExchange:
		{
			system("cls");
			_ShowCurrencyExchangeScreen();
			_GoBackToMainMenue();
			break;

		}
		case enMainMenuOption::eLogOut:
		{
			system("cls");
			_LogOut();
			
			break;
		}
		}
	}
	public:
		static void ShowMainMenue() {
			system("cls");
			_DrawScreenHeader("\t  Welcome To Bank System Screen");
			cout << "\n\n";
		    cout << setw(37) << left << "" << " ==================================================\n";
			cout << setw(37) << left << "" << "\t\t\t Main Menu Screen\n";
			cout << setw(37) << left << "" << " ==================================================\n";
			cout << setw(37) << left << "" << " \t [1]  Show Client List.\n";
			cout << setw(37) << left << "" << " \t [2]  Add New Client.\n";
			cout << setw(37) << left << "" << " \t [3]  Delete Client.\n";
			cout << setw(37) << left << "" << " \t [4]  Update Client Info.\n";
			cout << setw(37) << left << "" << " \t [5]  Find client.\n";
			cout << setw(37) << left << "" << " \t [6]  Transactions.\n";
			cout << setw(37) << left << "" << " \t [7]  Manage Users.\n";
			cout << setw(37) << left << "" << " \t [8]  Login Register.\n";
			cout << setw(37) << left << "" << " \t [9]  Currency Exchange.\n";
			cout << setw(37) << left << "" << " \t [10] LogOut.\n";
			cout << setw(37) << left << "" << "==================================================\n";


			_PerformMainMenueOption((enMainMenuOption)_ReadMainMenuOption());

		}

};

