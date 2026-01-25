#pragma once
#include<iostream>
#include<string>
#include<vector>
#include"clsString.h"
#include"clsPerson.h"
#include<fstream>
#include"ClsDate.h"




using namespace std;


class clsBankClient:public clsPerson
{

private:

	enum enMode{enEmptyMode=0,enUpdateMode=1,enAddNewMode=2};

	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool  _MarkForDelete = false;

	struct stTransferLog;

	static clsBankClient _ConvertLineToClientObject(string Line, string Seperator = "#//#") {

		vector< string> vClientData;
		vClientData = clsString::Split(Line, Seperator);

		  return clsBankClient (enMode::enUpdateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3],
			vClientData[4], vClientData[5], stod(vClientData[6]));
	}


	static string _ConvertClientObjectToLine(clsBankClient Client, string Seperator = "#//#") {

		string sClientRecord = "";

		sClientRecord += Client.FirstName + Seperator;
		sClientRecord += Client.LastName + Seperator;
		sClientRecord += Client.Email + Seperator;
		sClientRecord += Client.Phone + Seperator;
		sClientRecord += Client.AccountNumber() + Seperator;
		sClientRecord += Client.PinCode + Seperator;
		sClientRecord += to_string(Client.AccountBalance);

		return sClientRecord;
	}

	static stTransferLog _convertTransferLineToObject(string Line, string Seperator = "#//#")
	{
		stTransferLog stTransferReacord;
		vector<string> vtransferData = clsString::Split(Line, Seperator);
		stTransferReacord.Date = vtransferData[0];
		stTransferReacord.dAccountNumber = vtransferData[1];
		stTransferReacord.SAccountNumber = vtransferData[2];
		stTransferReacord.Amount = stoi(vtransferData[3]);
		stTransferReacord.dAccountBalance = stoi(vtransferData[4]);
		stTransferReacord.sAccountBalance = stoi(vtransferData[5]);
		stTransferReacord.UserName = vtransferData[6];

		return stTransferReacord;
	}
	
	  string _convertTransferLogToRecordFile( double Amount,clsBankClient DestinationClient,
		  string UserName,string Seperator = "#//#")
	{
		

		string TransferRecord = "";
		TransferRecord += ClsDate::getSystemDateWithString() + Seperator;

		TransferRecord += AccountNumber() + Seperator;
		TransferRecord += DestinationClient.AccountNumber() + Seperator;
		TransferRecord += to_string(Amount)+ Seperator;
		TransferRecord += to_string(AccountBalance) + Seperator;
		TransferRecord += to_string(DestinationClient.AccountBalance) + Seperator;
		TransferRecord += UserName ;

		return TransferRecord;

	}
	  void _TransferLog(double Amount, clsBankClient DestinationClient, string UserName) {

		  string sDataLine = _convertTransferLogToRecordFile(Amount, DestinationClient, UserName);
		  fstream MyFile;
		  MyFile.open("TransferLog.txt", ios::out | ios::app);

		  if (MyFile.is_open()) {

			  MyFile << sDataLine << endl;
			  MyFile.close();
		  }
	  }
	

	static vector< clsBankClient> _LoadClientDataFromFile() {

		vector< clsBankClient>vClients;

		fstream MyFile;

		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line)) 
			{

				clsBankClient Client = _ConvertLineToClientObject(Line);

				vClients.push_back(Client);
			}

			MyFile.close();

		}

		return vClients;


	}
	
	static void _SaveClientsDataToFile(vector<clsBankClient> vClients) {

		fstream MyFile;

		MyFile.open("Clients.txt", ios::out);

		string DataLine;

		if (MyFile.is_open()) 
		{
			for (clsBankClient C : vClients) 
			{
				if (C.MarkForDelete() == false) {

					DataLine = _ConvertClientObjectToLine(C);
					MyFile << DataLine << endl;
				}

				

			}

			MyFile.close();

		}
	}

	void _Update() {

		vector <clsBankClient> _vClients;

		_vClients = _LoadClientDataFromFile();

		for (clsBankClient& C : _vClients) {

			if (C.AccountNumber() == AccountNumber()) {


				C = *this;

				break;

			}
		}

		_SaveClientsDataToFile(_vClients);
	}


	void _AddNew()
	{
		_AddDataToFile(_ConvertClientObjectToLine(*this));

	}

	void _AddDataToFile(string sDataLine) {

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		if (MyFile.is_open()) {

			MyFile << sDataLine << endl;
			MyFile.close();
		}
	}


    static clsBankClient _GetEmptyClientObject() {

		return clsBankClient(enMode::enEmptyMode, "", "", "", "", "", "", 0);
	}


public:

	struct stTransferLog
	{
		string UserName;
		string Date;
		string SAccountNumber;
		string dAccountNumber;
		double Amount;
		double sAccountBalance;
		double dAccountBalance;

	};

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
		string AccountNumber, string PinCode, float AccountBalance) :clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;

	}



	bool IsEmpty() {
		return (_Mode == enMode::enEmptyMode);
	}

	bool MarkForDelete() {

		return _MarkForDelete;
	}



	string AccountNumber() {
		return _AccountNumber;
	}

	void SetPinCode(string PinCode) {
		_PinCode = PinCode;
	}

	string GetPinCode() {
		return _PinCode;
	}

	__declspec(property(get = GetPinCode, put = SetPinCode))string PinCode;

	void SetAccountBalance(float AccountBalance) {
		_AccountBalance = AccountBalance;
	}

	float GetAccountBalance() {
		return _AccountBalance;
	}

	__declspec(property(get = GetAccountBalance, put = SetAccountBalance))float AccountBalance;

	/*void Print() {

		cout << "\nInfo  CLient Card :";

		cout << "\n_________________________________________\n";

		cout << "\n First Name     : " << FirstName;
		cout << "\n Last Name      : " << LastName;
		cout << "\n Full Name      : " << FullName();
		cout << "\n Email          : " << Email;
		cout << "\n Phone          : " << Phone;
		cout << "\n Account Number : " << _AccountNumber;
		cout << "\n Password       : " << _PinCode;
		cout << "\n Balance        : " << _AccountBalance;

		cout << "\n_________________________________________\n";
	}*/
	
	static clsBankClient Find(string AccountNumber) {
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.AccountNumber() == AccountNumber) {
					MyFile.close();
					return Client;
				}
			}
			MyFile.close();

		}
		return _GetEmptyClientObject();
	}

	static clsBankClient Find(string AccountNumber, string PinCode) {
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);

				if (Client.AccountNumber() == AccountNumber && Client.PinCode==PinCode) {
					MyFile.close();
					return Client;
				}
			}
			MyFile.close();

		}
		return _GetEmptyClientObject();
	}

	enum enSaveResults{ svFailEmptyObject = 0  , svSucceeded = 1,svFaildAccountnumberExists=2};

	enSaveResults Save() {

		switch (_Mode) {

		case enMode::enEmptyMode: 
		{
			if (IsEmpty())
			{
				return enSaveResults::svFailEmptyObject;
			}
			
		}
		case enMode::enUpdateMode:
		{

			_Update();

			return enSaveResults::svSucceeded;

			break;
		}
		case enMode::enAddNewMode:
		{
			if (clsBankClient::IsClientExist(_AccountNumber)) {
				return enSaveResults::svFaildAccountnumberExists;
			}
			else 
			{
				_AddNew();
				_Mode = enMode::enUpdateMode;
				return enSaveResults::svSucceeded;
			}
			break;
		}
		}
	}



	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		return(!Client.IsEmpty());

	}


	bool Delete()
	{
		vector<clsBankClient>_vClients;

		_vClients = _LoadClientDataFromFile();

		for (clsBankClient& C : _vClients) {

			if (C.AccountNumber() == _AccountNumber)
			{
				C._MarkForDelete = true;
				break;
			}
		}
		_SaveClientsDataToFile(_vClients);

		*this = _GetEmptyClientObject();

		return true;

	}





	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::enAddNewMode, "", "", "", "", AccountNumber,"", 0);
	}

	static vector<clsBankClient> GetclientsList()
	{
		return _LoadClientDataFromFile();
	}


	static double GetTotalBalances()
	{
		vector<clsBankClient>vClients = clsBankClient::GetclientsList();

		double Totalebalances = 0;

		for (clsBankClient Client : vClients)
		{
			Totalebalances += Client.AccountBalance;
		}

		return Totalebalances;
	}


	void Deposit(double Amount) {
		_AccountBalance += Amount;
		Save();
	}

	bool Withdraw(double Amount)
	{
		if (Amount > _AccountBalance)
		{
			return false;
		}
		else {


			_AccountBalance -= Amount;
			Save();
		}
	}

	
 
     bool  Transfer(clsBankClient& DestinationClient ,double Amount, string UserName)
	{
	  
		 if (Amount > AccountBalance)
		 {
			 return false;
		}
		 Withdraw(Amount);
		 
		 DestinationClient.Deposit(Amount);
		 _TransferLog(Amount, DestinationClient, UserName);
		 return true;
	}

	 
	
	 static vector<stTransferLog> GetTransferLogList()
	 {
		 vector<stTransferLog> vTransferLog;

		 fstream MyFile;

		 MyFile.open("TransferLog.txt", ios::in);

		 if (MyFile.is_open())
		 {
			 string Line;
			 stTransferLog stTransferLogRecord;
			 while (getline(MyFile, Line))
			 {
				 stTransferLogRecord = _convertTransferLineToObject(Line);

				 vTransferLog.push_back(stTransferLogRecord);
			 }
			 MyFile.close();
		 }
		 return vTransferLog;
	 }








};

