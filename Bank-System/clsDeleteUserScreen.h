#pragma once
#include<iostream>
#include"clsUser.h"
#include"ClsInputValidate.h"
#include"clsScreen.h"
#include"clsPerson.h"
#include"ClsDate.h"


using namespace std;
class clsDeleteUserScreen:protected clsScreen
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

    static void ShowDeleteUserScreen()
    {
        _DrawScreenHeader("\t Delete User Screen");

        string UserName = "";
        cout << "\nEnter The User Name :";
        UserName = ClsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\n User Name is not found [" << UserName << "] , Enter your User Name again :";
            UserName = ClsInputValidate::ReadString();
        }

        clsUser DeleteUser = clsUser::Find(UserName);

        _PrintUser(DeleteUser);

        cout << "\n Are you sure do you want to delete this User (y/n) :";
        char Answer = 'n';
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            if (DeleteUser.Delete()) {


                cout << "\n User Deleted Successfuly :)";
                _PrintUser(DeleteUser);
            }
        
            else
            {
               cout << "\n this User is not Deleted ,Operation Cancelled";
             }
        }
        

    }
};

