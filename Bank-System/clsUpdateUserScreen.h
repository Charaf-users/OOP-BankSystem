#pragma once
#include<iostream>
#include"clsPerson.h"
#include"ClsInputValidate.h"
#include"clsScreen.h"
#include"clsUser.h"
#include"ClsDate.h"


using namespace std;

class clsUpdateUserScreen : protected clsScreen
{
private:
    static void _ReadUserInfo(clsUser& User)
    {
        cout << "\nEnter FirstName: ";
        User.FirstName = ClsInputValidate::ReadString();

        cout << "\nEnter LastName: ";
        User.LastName = ClsInputValidate::ReadString();

        cout << "\nEnter Email: ";
        User.Email = ClsInputValidate::ReadString();

        cout << "\nEnter Phone: ";
        User.Phone = ClsInputValidate::ReadString();

        cout << "\nEnter Password: ";
        User.Password = ClsInputValidate::ReadString();

        cout << "\nEnter Permission: ";
        User.Permissions = _ReadPermissionsToSet();
    }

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

    static int _ReadPermissionsToSet()
    {

        int Permissions = 0;
        char Answer = 'n';


        cout << "\nDo you want to give full access? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            return -1;
        }

        cout << "\nDo you want to give access to : \n ";

        cout << "\nShow Client List? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {


            Permissions += clsUser::enPermissions::pListClients;
        }

        cout << "\nAdd New Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pAddNewClient;
        }

        cout << "\nDelete Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pDeleteClient;
        }

        cout << "\nUpdate Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pUpdateClients;
        }

        cout << "\nFind Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pFindClient;
        }

        cout << "\nTransactions? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pTranactions;
        }

        cout << "\nManage Users? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pManageUsers;
        }
        cout << "\nRegister Login ? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pRegisterScreen;
        }

        return Permissions;


    }

    public:
        static void ShowUpdateUserScreen()
        {
            _DrawScreenHeader("\t Update User Screen");

            string UserName = "";

            cout << "\n Enter User  UserName :";
            UserName = ClsInputValidate::ReadString();

            while (!clsUser::IsUserExist(UserName))
            {
                cout << "\n This User Name is not found [" << UserName << "] , Enter Again :";
                UserName = ClsInputValidate::ReadString();

            }

            clsUser UpdateUser = clsUser::Find(UserName);

            _PrintUser(UpdateUser);

            cout << "\n Are you sure do you want to update this User (y/n) :";
            char Answer = 'n';
            cin >> Answer;
            
            if (Answer == 'y' || Answer == 'Y')
            {
                cout << "\n Update User Info :";
                cout << "\n__________________________";

                _ReadUserInfo(UpdateUser);


                clsUser::enSaveResults SaveResult;

                SaveResult = UpdateUser.Save();

                switch (SaveResult)
                {
                case clsUser::enSaveResults::svSucceeded:
                {
                    cout << "\n User Updated successfuly :)";
                    _PrintUser(UpdateUser);
                    break;
                }
                case clsUser::enSaveResults::svFaildEmptyObject:
                {
                    cout << "\nError User was not saved because it's Empty";
                    break;

                }
              
                }


            }

        }
};

