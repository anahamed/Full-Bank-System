#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "clsString.h"

using namespace std;

class clsCurrency
{
private:
	enum enMode { Empty = 0, Update = 1 };
	enMode _Mode;
	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;

	static string _ConvertCurrecnyObjectToLine(clsCurrency C, string Delim = "#//#")
	{
		string CurrenceyLine = "";
		CurrenceyLine += C.Country + Delim;
		CurrenceyLine += C.CurrencyCode + Delim;
		CurrenceyLine += C.CurrencyName + Delim;
		CurrenceyLine += to_string(C.GetRate());
		return CurrenceyLine;
	}
	static clsCurrency _ConvertCurrencyLineToObject(string Line, string Delim = "#//#")
	{
		vector <string> vecCurrency = clsString::Split_String_ToVectorStrings_ByThing(Line, Delim);

		return clsCurrency(enMode::Update, vecCurrency[0], vecCurrency[1], vecCurrency[2], stof(vecCurrency[3]));
	}

	static vector <clsCurrency> _LoadCurrencyDataFromFile()
	{
		vector <clsCurrency> vecCurrency;
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertCurrencyLineToObject(Line);
				vecCurrency.push_back(Currency);
			}
			MyFile.close();
		}
		return vecCurrency;
	}
	static void _SaveCurrencyDataToFile(vector <clsCurrency>& vecCurrency)
	{
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::out);
		if (MyFile.is_open())
		{
			string Line;

			for (clsCurrency& C : vecCurrency)
			{
				Line = _ConvertCurrecnyObjectToLine(C, "#//#");
				MyFile << Line << endl;
			}
			MyFile.close();
		}
	}

	void _Update()
	{
		vector <clsCurrency> vecCurrency = _LoadCurrencyDataFromFile();
		for (clsCurrency& C : vecCurrency)
		{
			if (this->CurrencyCode == C.CurrencyCode)
			{
				C = *this;
				break;
			}
		}
		_SaveCurrencyDataToFile(vecCurrency);
	}
	static clsCurrency _GetEmptyCurrency()
	{
		return clsCurrency(enMode::Empty, "", "", "", 0);
	}

public:
	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
	{
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}
	clsCurrency()
	{
		_Mode = enMode::Empty;
	}
	bool IsEmpty()
	{
		return (_Mode == enMode::Empty);
	}

	string GetCountry()
	{
		return _Country;
	}
	__declspec(property(get = GetCountry)) string Country;

	string GetCurrencyCode()
	{
		return _CurrencyCode;
	}
	__declspec(property(get = GetCurrencyCode)) string CurrencyCode;

	string GetCurrencyName()
	{
		return _CurrencyName;
	}
	__declspec(property(get = GetCurrencyName)) string CurrencyName;

	void UpdateRate(float NewRate)
	{
		_Rate = NewRate;
		_Update();
	}
	float GetRate()
	{
		return _Rate;
	}

	static clsCurrency FindByCode(string CurrencyCode)
	{
		CurrencyCode = clsString::String_ToUpper(CurrencyCode);
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertCurrencyLineToObject(Line);
				if (CurrencyCode == clsString::String_ToUpper(Currency.CurrencyCode))
				{
					MyFile.close();
					return Currency;
				}
			}
			MyFile.close();
		}
		return _GetEmptyCurrency();
	}
	static clsCurrency FindByCountry(string Country)
	{
		Country = clsString::String_ToUpper(Country);
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertCurrencyLineToObject(Line);
				if (Country == clsString::String_ToUpper(Currency.Country))
				{
					MyFile.close();
					return Currency;
				}
			}
			MyFile.close();
		}
		return _GetEmptyCurrency();
	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		clsCurrency C = FindByCode(CurrencyCode);
		return (!C.IsEmpty());
	}
	static vector <clsCurrency> GetCurrencyList()
	{
		return _LoadCurrencyDataFromFile();
	}
	float ConvertToUSD(float Ammount)
	{
		return float(Ammount / GetRate());
	}

	float ConvertToOtherCurrency(clsCurrency ConvertTo,float Ammount)
	{
		if (ConvertTo.CurrencyCode == "USD")
			return ConvertToUSD(Ammount);

		return float(ConvertToUSD(Ammount)*ConvertTo.GetRate());
	}
};

