#pragma once
#include<iostream>
#include<iomanip>
#include"ClsInputValidate.h"
#include"clsBankClient.h"
#include"clsScreen.h"
#include"clsUsersListScreen.h"
#include"clsAddNewUserScreen.h"
#include"clsDeleteUserScreen.h"
#include"clsUpdateUserScreen.h"
#include"clsFindUserScreen.h"
#include"clsUser.h"
#include"ClsDate.h"



using namespace std;

class clsManageUsersScreen : protected clsScreen
{


private:

	enum enManageUser{elistusers=1,eAddNewUser=2,eDeleteUser=3,
	                   eUpdateUser=4,eFindUser=5,eMainMenu=6};


	static short _ReadManageUserMenue() {
		cout << setw(37) << left << "" << " Choose what you want to do [1 to 6] : ";
		short choice = ClsInputValidate::ReadNumberBetween<short>(1, 6, "Enter number between 1 to 6 :");
		return choice;
	}

	static void _GoBackToManageUserMenue() {

		cout << "\n Press any key to go back to Manage User Menue........";
		system("pause>0");
		ShowManageUserScreen();
	}

	static void _showUsersListScreen()
	{
		//cout << "\n Users Lists Screen it will be Soon In Progress ......\n";
		clsUsersListScreen::ShowUsersList();
	}
	static void _showAddNewUsersScreen()
	{
		//cout << "\n Add New user Screen it will be Soon In Progress ......\n";
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}
	static void _showDeleteUsersScreen()
	{
		//cout << "\n Delete user Screen it will be Soon In Progress ......\n";
		clsDeleteUserScreen::ShowDeleteUserScreen();

	}
	static void _showUpdateUsersScreen()
	{
		//cout << "\n Update user Screen it will be Soon In Progress ......\n";

		clsUpdateUserScreen::ShowUpdateUserScreen();
	}

	static void _showfindUsersScreen()
	{
		//cout << "\n  Find Users  Screen it will be Soon In Progress ......\n";
		clsFindUserScreen::ShowFindUserScreen();
	}

	static void _PerformManageUserMenue(enManageUser ManageUserOption)
	{
		switch (ManageUserOption)
		{
		case enManageUser::elistusers:
		{
			system("cls");
			_showUsersListScreen();
			_GoBackToManageUserMenue();
			break;
		}
		case enManageUser::eAddNewUser:
		{
			system("cls");
			_showAddNewUsersScreen();
			_GoBackToManageUserMenue();
			break;
		}
		case enManageUser::eDeleteUser:
		{
			system("cls");
			_showDeleteUsersScreen();
			_GoBackToManageUserMenue();
			break;
		}
		case enManageUser::eUpdateUser:
		{
			system("cls");
			_showUpdateUsersScreen();
			_GoBackToManageUserMenue();
			break;
		}
		case enManageUser::eFindUser:
		{
			system("cls");
			_showfindUsersScreen();
			_GoBackToManageUserMenue();
			break;
		}
		case enManageUser::eMainMenu:
		{

		}
		}
	}
public:
	static void ShowManageUserScreen()
	{
		if (!checkAccesRights(clsUser::enPermissions::pManageUsers))
		{
			return;
		}
		system("cls");
		_DrawScreenHeader("\t\t Manage User Main Screen");
		cout << "\n\n";
		cout << setw(37) << left << "" << "==================================================\n";
		cout << setw(37) << left << "" << "\t\t       Manage User Menue \n";
		cout << setw(37) << left << "" << "==================================================\n";
		cout << setw(37) << left << "" << " \t [1]  Show Users List.\n";
		cout << setw(37) << left << "" << " \t [2]  Add New User.\n";
		cout << setw(37) << left << "" << " \t [3]  Delete User.\n";
		cout << setw(37) << left << "" << " \t [4]  Update User Info.\n";
		cout << setw(37) << left << "" << " \t [5]  Find User.\n";
		cout << setw(37) << left << "" << " \t [6]  Main Menu.\n";
		cout << setw(37) << left << "" << "==================================================\n";


		_PerformManageUserMenue((enManageUser)_ReadManageUserMenue());
	 }















































};

