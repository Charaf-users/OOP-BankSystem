#pragma once
#include<iostream>
#include<iomanip>
#include"ClsInputValidate.h"
#include"clsBankClient.h"
#include"clsPerson.h"
#include"clsScreen.h"
#include"clsDepositScreen.h"
#include"clsWithdrawScreen.h"
#include"clsTotalBalancesScreen.h"
#include"clsTransferScreen.h"
#include"clsTransferLogScreen.h"
#include"ClsDate.h"





using namespace std;
class clsTransactionsScreen : protected clsScreen
{
private:
	enum enTransactionMenueOption{eDeposit=1,eWithdraw=2,eTotalBalance=3,eTransfer=4,eTransferLog=5,eManiMenue=6};

	static short ReadTransactionMenue() {
		cout << setw(37) << left<< "" << " Choose what you want to do [1 to 6] : ";
		short choice = ClsInputValidate::ReadNumberBetween<short>(1, 6, "Enter number between 1 to 6 :");
		return choice;
	}
   
	static void _GoBackToTransactionMenue()
	{
		cout << "\t\n\n Press any key to go back to transaction Menu......";
		system("pause>0");
		ShowTransactionMenue();
	}

	static void _ShowDepositScreen()
	{
		//cout << " \nDeposit Screen will be soon In progress .....\n\n";
		clsDepositScreen::ShowDepositScreen();
	}
	static void _ShowWithdrawScreen()
	{
		//cout << "\n Withdraw Screen will be soon In progress .....\n\n";
		clsWithdrawScreen::ShowWithdrawScreen();
	}
	static void _ShowTotalBalancesScreen()
	{
		//cout << "\n TotalBalances Screen will be soon In progress .....\n\n";
		clsTotalBalancesScreen::ShowTotalBalances();
	}
	static void _ShowTransferScreen()
	{
		//cout << "\n Transfer Screen will be soon In progress .....\n\n";

		clsTransferScreen::showTransferScreen();
		
	}
	static void _ShowTransferLogScreen()
	{
		//cout << "\n Transfer  Log Screen will be soon In progress .....\n\n";
		clsTransferLogScreen::ShowTransferLogList();
		

	}


	static void _PerformTransactionMenue(enTransactionMenueOption TransactionMenueOption)
	{
		switch (TransactionMenueOption) {
		case enTransactionMenueOption::eDeposit:
		{
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionMenue();
			break;
		}
		case enTransactionMenueOption::eWithdraw:
		{
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionMenue();
			break;
		}
		case enTransactionMenueOption::eTotalBalance:
		{
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionMenue();
			break;
		}
		case enTransactionMenueOption::eTransfer:
		{
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionMenue();
			break;
		}
		case enTransactionMenueOption::eTransferLog:
		{
			system("cls");
			_ShowTransferLogScreen();
			_GoBackToTransactionMenue();
			break;
		}
		case enTransactionMenueOption::eManiMenue:
		{
			
		}
		}
		
	}
public:
	static void ShowTransactionMenue()

	{
		if (!checkAccesRights(clsUser::enPermissions::pTranactions))
		{
			return;
		}
		system("cls");
		_DrawScreenHeader("\t Transaction Main Screen");
		cout << "\n\n";
		cout << setw(37) << left << "" << "==================================================\n";
		cout << setw(37) << left << "" << "\t\t         transaction Menue\n";
		cout << setw(37) << left << "" << "==================================================\n";
		cout << setw(37) << left << "" << " \t [1]  Deposit.\n";
		cout << setw(37) << left << "" << " \t [2]  Withdraw.\n";
		cout << setw(37) << left << "" << " \t [3]  Total Balances.\n";
		cout << setw(37) << left << "" << " \t [4]  Transfer.\n";
		cout << setw(37) << left << "" << " \t [5]  Transfer Log.\n";
		cout << setw(37) << left << "" << " \t [6]  Main Menu.\n";
		cout << setw(37) << left << "" << "==================================================\n";

		_PerformTransactionMenue((enTransactionMenueOption)ReadTransactionMenue());


	 }



































};

