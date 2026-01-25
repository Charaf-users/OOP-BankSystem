#pragma once
#include<iostream>
#include<string>
#include<iomanip>
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsPerson.h"

using namespace std;
class clsTransferLogScreen : protected clsScreen
{

private:
    static void _PrintTransferLogRecordLine(clsBankClient::stTransferLog stTransferLog)
    {

        cout << setw(8) << left << "" << "| " << setw(23) << left << stTransferLog.Date;
        cout << "| " << setw(8) << left << stTransferLog.SAccountNumber;
        cout << "| " << setw(8) << left << stTransferLog.dAccountNumber;
        cout << "| " << setw(8) << left << stTransferLog.Amount;
        cout << "| " << setw(10) << left << stTransferLog.sAccountBalance;
        cout << "| " << setw(10) << left << stTransferLog.dAccountBalance;
        cout << "| " << setw(8) << left << stTransferLog.UserName;


    }
public:
    static void ShowTransferLogList()
    {
     
        vector <clsBankClient::stTransferLog> vtransferLog = clsBankClient::GetTransferLogList();

        string Title = "\t  Transfer Log Record Screen";
        string SubTitle = "\t    (" + to_string(vtransferLog.size()) + ") Transfer (s).";

        _DrawScreenHeader(Title, SubTitle);
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(23) << "Date/Time";
        cout << "| " << left << setw(8) << "S.AccN";
        cout << "| " << left << setw(8) << "D.AccN";
        cout << "| " << left << setw(8) << "Amount";
        cout << "| " << left << setw(10) << "S.Balance";
        cout << "| " << left << setw(10) << "D.Balance";
        cout << "| " << left << setw(8) << "User";



        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

        if (vtransferLog.size() == 0)
            cout << "\t\t\t\tNo Users Available In the System!";
        else

            for (clsBankClient::stTransferLog Transfer : vtransferLog)
            {

                _PrintTransferLogRecordLine(Transfer);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;
    }
};

