#pragma once
#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include"clsString.h"

using namespace std;

class clsCurrency
{
private:
	enum enMode{ EmptyMode=0,UpdateMode=1};
	enMode _Mode;
	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;



	static clsCurrency _ConvertLineToCurrencyObject(string Line, string Seperator = "#//#")
	{
		vector<string>vCurrencyData;
		vCurrencyData = clsString::Split(Line, Seperator);

		return clsCurrency(enMode::UpdateMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2],
			stod(vCurrencyData[3]));

	}

	static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
	{
		string CurrencyRecord = "";
		CurrencyRecord += Currency.Country() + Seperator;
		CurrencyRecord += Currency.CurrencyCode() + Seperator;
		CurrencyRecord += Currency.CurrencyName() + Seperator;
		CurrencyRecord += to_string(Currency.Rate());

		return CurrencyRecord;

	}
	static vector<clsCurrency> _loadCurrencyDataFromFile()
	{
		vector<clsCurrency>vCurrencyData;
		fstream MyFile;

		MyFile.open("Currency.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				vCurrencyData.push_back(Currency);

			}
			MyFile.close();
		}
		return vCurrencyData;
	 }

	static void _SaveCurrencyDataToFile(vector<clsCurrency>vCurrencyData)
	{
		fstream MyFile;

		MyFile.open("Currency.txt", ios::out);

		string DataLine;
		if (MyFile.is_open())
		{
			for (clsCurrency C : vCurrencyData)
			{
				DataLine = _ConvertCurrencyObjectToLine(C);
				MyFile << DataLine << endl;
			}
			MyFile.close();
		}
	}


	void _Update()
	{
		vector<clsCurrency> vCurrencyData;
		vCurrencyData=_loadCurrencyDataFromFile();

		for (clsCurrency& C : vCurrencyData)
		{
			if (C.CurrencyCode() == CurrencyCode())
			{
				C = *this;
				break;
			}
		}
		_SaveCurrencyDataToFile(vCurrencyData);

	}


	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}
	

public:
	clsCurrency(enMode Mode,string Country,string CurrencyCode,string CurrencyName,float Rate)
	{
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;

	}
	static vector<clsCurrency> GetAllUSDRates()
	{
		return _loadCurrencyDataFromFile();
	}

	bool IsEmpty()
	{
		return(_Mode == enMode::EmptyMode);
	}
	string Country()
	{
		return _Country;

	}
	string CurrencyCode()
	{
		return _CurrencyCode;

	}
	string CurrencyName()
	{
		return _CurrencyName;
	}

	void updateRate(float Rate)
	{
		_Rate = Rate;
		_Update();
	}
	float Rate()
	{
		return _Rate;
	}
	static clsCurrency FindbyCurrencyCode(string CurrencyCode)
	{
		CurrencyCode = clsString::UpperAllString(CurrencyCode);

		fstream MyFile;
		MyFile.open("Currency.txt", ios::in);

		if(MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				if (Currency.CurrencyCode() == CurrencyCode)
				{
					MyFile.close();
					return Currency;
				}
			}
			MyFile.close();
		}
		return _GetEmptyCurrencyObject();
	}

	static clsCurrency FindBycountry(string Country)
	{
		Country = clsString::UpperAllString(Country);
		fstream MyFile;
		MyFile.open("Currency.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				if (clsString::UpperAllString(Currency.Country()) == Country)
				{
					MyFile.close();
					return Currency;
				}
			}
			MyFile.close();
		}
		return _GetEmptyCurrencyObject();
	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		clsCurrency C1 = clsCurrency::FindbyCurrencyCode(CurrencyCode);
		return (!C1.IsEmpty());
	}

	static vector<clsCurrency> GetCurrencyList()
	{
		return _loadCurrencyDataFromFile();
	}
	 float ConvertToUSD(float Amount)
	{
		
	
			return (float)(Amount/ Rate());
	}

	 float ConvertformUsdToOther( float Amount,clsCurrency CurrencyTo)
	 {
		 float AmountInUSD = ConvertToUSD(Amount);
		 if (CurrencyTo.CurrencyCode() == "USD")
		 {
			 return AmountInUSD;
		 }
		 return(float)(AmountInUSD * CurrencyTo. Rate());

	 }

};

