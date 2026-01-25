#pragma once
#include<iostream>
#include"clsUser.h"
#include"clsScreen.h"
#include"ClsInputValidate.h"
#include"clsPerson.h"
#include"ClsDate.h"


using namespace std;

class clsFindUserScreen: protected clsScreen

{

private:

    static void _PrintUser(clsUser User)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName;
        cout << "\nLastName    : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nUser Name   : " << User.UserName;
        cout << "\nPassword    : " << User.Password;
        cout << "\nPermissions : " << User.Permissions;
        cout << "\n___________________\n";

    }

public:
    static void ShowFindUserScreen()
    {
        _DrawScreenHeader("\t Find User Screen ");
            string UserName = "";

            cout << "\nEnter User UserName :";
            UserName = ClsInputValidate::ReadString();

            while (!clsUser::IsUserExist(UserName))
            {
                cout << "\n User Name is not found ,Enter again :";
                UserName = ClsInputValidate::ReadString();

            }

            clsUser FindUser = clsUser::Find(UserName);

            if (!FindUser.IsEmpty())
            {
                cout << "\n User is found :).";
            }
            else {
                cout << "  \n User is not found :(";
            }
            _PrintUser(FindUser);
     }


};

