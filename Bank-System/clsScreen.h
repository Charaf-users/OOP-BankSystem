#pragma once
#include<iostream>
#include"clsUser.h"
#include"Global.h"
#include"ClsDate.h"



using namespace std;

class clsScreen

{

protected:


	static void _DrawScreenHeader(string Title, string subTitle = "")
	{
		cout << "\t\t\t\t\t==================================================";
		        cout << "\n\n\t\t\t\t\t " << Title;
		if (subTitle != "")
		{
			cout << "\n\t\t\t\t\t " << subTitle;
		}
	    cout << "\n\n\t\t\t\t\t==================================================\n";
		
		ClsDate Date = ClsDate::GetSystemDate();
		cout << "\n\t\t\t\t\t User :" << currentUser.UserName;
		cout << "\n\t\t\t\t\t Date :" << Date.DateTostring();
		
		
		
	}

	static bool checkAccesRights(clsUser::enPermissions Permission)
	{
		if (!currentUser.checkAccesPermission(Permission))
		{
			cout << "\t\t\t\t\t==================================================";
			cout << "\n\n\t\t\t\t\t Access Denied ! Contact Your Admin";
			cout << "\n\t\t\t\t\t==================================================\n\n";
			return false;
		}
		else {
			return true;
		}

	}
	
};

