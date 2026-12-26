#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"
#include <iostream>
using namespace std;
class clsUpdateCurrencyRateScreen :
    public clsScreen
{
private:
	static void _PrintCurrencyCard(clsCurrency C)
	{
		cout << "\n\tCurrency Card\n";
		cout << "\t____________________________\n";
		cout << "\tCountry    : " << C.Country << "\n";
		cout << "\tCode       : " << C.CurrencyCode << "\n";
		cout << "\tName       : " << C.CurrencyName << "\n";
		cout << "\tRate(1$) = : " << C.GetRate() << "\n";
		cout << "\t____________________________\n";
	}
	static void _UpdateCurrencyRate(clsCurrency C)
	{
		cout << "\n\tUpdate Currency Rate:\t";
		cout << "\n\t_______________________\n";
		float NewRate = clsInputValidate::ReadNumber<float>("\n\tPlease Enter Valid Float Number\n","\n\tPlease Enter New Rate :\t");
		C.UpdateRate(NewRate);
		cout << "\n\tCurrency Rate Updated Successfully :-)\n";
		_PrintCurrencyCard(C);
	}
public:
	static bool UpdateCurrencyRateScreen()
	{
		_DrawScreenHeader("\Update Currency Rate Screen");

		string Code = clsInputValidate::ReadString("\tPlease Enter Currency Code\t");
		clsCurrency Currency = clsCurrency::FindByCode(Code);
		while (Currency.IsEmpty())
		{
			Code = clsInputValidate::ReadString("\tCurrency Not Found Try Again :-(\t");
			Currency = clsCurrency::FindByCode(Code);
		}
		_PrintCurrencyCard(Currency);
		
		char AnswerForUpdate =clsInputValidate::ReadChar("\n\tAre You Sure You Want To Udpate Currency Rate(y/n) ?\t");
		if (AnswerForUpdate == 'Y' || AnswerForUpdate == 'y')
		{
			_UpdateCurrencyRate(Currency);
			return true;
		}
		else
		{
			cout << "\n\n\tCurrency Rate Will Not Chnage" <<endl ;
			return false;
		}
	}
};

