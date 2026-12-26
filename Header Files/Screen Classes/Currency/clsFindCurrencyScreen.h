#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"
#include <iostream>
using namespace std;

class clsFindCurrencyScreen : public clsScreen
{
private:
	static void _PrintCurrencyCard(clsCurrency C)
	{
		cout << "\n\tCurrency Card\n";
		cout << "\t____________________________\n";
		cout << "\tCountry    : " << C.Country <<"\n";
		cout << "\tCode       : " << C.CurrencyCode <<"\n";
		cout << "\tName       : " << C.CurrencyName <<"\n";
		cout << "\tRate(1$) = : " << C.GetRate() <<"\n";
		cout << "\t____________________________\n";

	}

public:
	static void FindCurrencyScreen()
	{
		_DrawScreenHeader("\tFind Currency Screen");
		short Choice = clsInputValidate::ReadNumberBetween<short>(1,2, "\tPlease,Choose Valid Choise,\n\tFind By: [1] Code or [2] Country?\t","", "\tFind By: [1] Code or [2] Country?\t");
		if (Choice == 1)
		{
			string Code = clsInputValidate::ReadString("\tPlease Enter Currency Code\t");
			clsCurrency Currency = clsCurrency::FindByCode(Code);
			while (Currency.IsEmpty())
			{
				Code = clsInputValidate::ReadString("\tCurrency Not Found Try Again :-(\t");
				Currency = clsCurrency::FindByCode(Code);
			}
			cout << "\n\n\tCurrency Found -:)" << endl;
			_PrintCurrencyCard(Currency);
		}
		else
		{
			string CountryName = clsInputValidate::ReadString("\tPlease Enter Country Name\t");
			clsCurrency Currency = clsCurrency::FindByCountry(CountryName);
			while (Currency.IsEmpty())
			{
				CountryName = clsInputValidate::ReadString("\tCurrency Not Found Try Again :-(\t");
				Currency = clsCurrency::FindByCountry(CountryName);
			}
			cout << "\n\n\tCurrency Found -:)" << endl;
			_PrintCurrencyCard(Currency);
		}
	}
};

