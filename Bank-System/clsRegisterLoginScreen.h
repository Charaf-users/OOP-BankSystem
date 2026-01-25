#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsUser.h"
#include"clsPerson.h"


using namespace std;



class clsRegisterloginScreen : protected clsScreen {
private:
    static void _PrintregisterLoginRecordLine(clsUser::stRegisterLoginRecord stRegisterLogin)
    {

        cout << setw(8) << left << "" << "| " << setw(35) << left << stRegisterLogin.Date;
        cout << "| " << setw(20) << left << stRegisterLogin.UserName;
        cout << "| " << setw(20) << left << stRegisterLogin.Password;
        cout << "| " << setw(10) << left << stRegisterLogin.Permission;


    }

public:
    static void ShowLoginRegisterList()
    {
        if (!checkAccesRights(clsUser::enPermissions::pRegisterScreen))
        {
            return;
        }

        vector <clsUser::stRegisterLoginRecord> vRegisterLogin = clsUser::GetRegisterList();

        string Title = "\t  Register Login Record Screen";
        string SubTitle = "\t    (" + to_string(vRegisterLogin.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(35) << "Date/Time";
        cout << "| " << left << setw(20) << "UserName";
        cout << "| " << left << setw(20) << "Password";
        cout << "| " << left << setw(10) << "Permission";

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

        if (vRegisterLogin.size() == 0)
            cout << "\t\t\t\tNo Users Available In the System!";
        else

            for (clsUser::stRegisterLoginRecord Record : vRegisterLogin)
            {

                _PrintregisterLoginRecordLine(Record);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;
    }
};