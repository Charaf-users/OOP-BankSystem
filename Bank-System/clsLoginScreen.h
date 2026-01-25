#pragma once
#include<iostream>
#include<iomanip>
#include"clsPerson.h"
#include"clsScreen.h"
#include"clsMainScreen.h"
#include"clsUser.h"
#include"Global.h"
#include"ClsDate.h"

class clsLoginScreen : protected clsScreen
{

private:
	static bool _Login()
	{
		bool loginFailed = false;
		string UserName, Password;
		short counter = 0;
		do {
			
			

			if (loginFailed)
			{
				counter++;
				cout << "\n UserName/Password Is Invalid !\n";
				cout << "\nyou have " << counter - 3 << " Trials to login .\n ";
				

			}
			if (counter == 3)
			{
				cout << "\nYou have been Locked after 3 More trials .";
				return false;
			 }


				cout << "\nEnter Your UserName :";
				cin >> UserName;
				cout << "\nEnter Your Password :";
				cin >> Password;
			

			currentUser = clsUser::Find(UserName, Password);

			loginFailed = currentUser.IsEmpty();

		} while (loginFailed);
		currentUser.RegisterLoginFile();
		clsMainScreen::ShowMainMenue();
		return true;
	}


public:

	static bool showLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t Login Screen");
		 return _Login();
	}
};

