
#pragma once
#include <iostream>
#include <string>
#include "clsString.h"
#include "ClsDate.h"

class ClsInputValidate
{

public:

	static bool IsNumberBetween(short Number, short From, short To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsNumberBetween(int Number, int From, int To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;

	}



	static bool IsNumberBetween(double Number, double From, double To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsDateBetween(ClsDate Date, ClsDate From, ClsDate To)
	{
		//Date>=From && Date<=To
		if ((ClsDate::IsDate1AfterDate2(Date, From) || ClsDate::IsDate1EqualDate2(Date, From))
			&&
			(ClsDate::IsDate1BeforeDate2(Date, To) || ClsDate::IsDate1EqualDate2(Date, To))
			)
		{
			return true;
		}

		//Date>=To && Date<=From
		if ((ClsDate::IsDate1AfterDate2(Date, To) || ClsDate::IsDate1EqualDate2(Date, To))
			&&
			(ClsDate::IsDate1BeforeDate2(Date, From) || ClsDate::IsDate1EqualDate2(Date, From))
			)
		{
			return true;
		}

		return false;
	}



	

	template <typename T> 
	static  T ReadNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		T Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}


	 template <typename T>
	 static  T ReadNumberBetween(T From, T To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		T Number = ReadNumber<T>(ErrorMessage);

		while (!IsNumberBetween(Number, From, To)) {
			cout << ErrorMessage;
			Number = ReadNumber<T>(ErrorMessage);
		}
		return Number;
	}
	

	static bool IsValideDate(ClsDate Date)
	{
		return	ClsDate::IsValidateDate (Date);
	}

	static string ReadString()
	{
		string  S1 = "";
		
		getline(cin >> ws, S1);
		return S1;
	}
};

