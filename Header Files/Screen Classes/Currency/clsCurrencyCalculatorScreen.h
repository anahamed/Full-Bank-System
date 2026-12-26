#pragma once
#include "clsScreen.h"
#include <iomanip>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsCurrency.h"

using namespace std;

class clsCurrencyCalculatorScreen :public clsScreen
{
private:
	static void _PrintCurrencyCard(clsCurrency C,string Message="")
	{
		if(Message=="")
			cout << "\n\tCurrency Card\n";
		else
			cout << "\n\t"<<Message<<"\n";
		cout << "\t____________________________\n";
		cout << "\tCountry    : " << C.Country << "\n";
		cout << "\tCode       : " << C.CurrencyCode << "\n";
		cout << "\tName       : " << C.CurrencyName << "\n";
		cout << "\tRate(1$) = : " << C.GetRate() << "\n";
		cout << "\t____________________________\n";
	}

	static clsCurrency _GetCurrencyByCode(string Message,clsCurrency CurrencyFrom=clsCurrency())
	{
		string Code = clsInputValidate::ReadString(Message);
		clsCurrency Currency = clsCurrency::FindByCode(Code);
		while (Currency.IsEmpty()|| Currency.CurrencyCode==CurrencyFrom.CurrencyCode)
		{
			Code = clsInputValidate::ReadString("\tCurrency (Not Found)/(Reapeted) Try Again :-(\t");
			Currency = clsCurrency::FindByCode(Code);
		}
		return Currency;
	}

	static void _ExchangeCurrency(clsCurrency CurrencyFrom, clsCurrency CurrencyTo, float AmmountToExchange)
	{
		if (CurrencyFrom.CurrencyCode == "USD")
		{
			_PrintCurrencyCard(CurrencyFrom, "Convert From:");
			float AmmountInTo = AmmountToExchange * CurrencyTo.GetRate();

			cout << "\t" << fixed << setprecision(3) << AmmountToExchange << "  "<< CurrencyFrom.CurrencyCode 
				 << " = " << AmmountInTo << " "<< CurrencyTo.CurrencyCode << "\n";

			cout << "\t" << fixed << setprecision(3) << clsUtil::NumberToText(AmmountToExchange)
				<< CurrencyFrom.CurrencyCode << " = " << clsUtil::NumberToText(AmmountInTo) << CurrencyTo.CurrencyCode << "\n";
			
		}
		else
		{
			_PrintCurrencyCard(CurrencyFrom, "Convert From:");
			float AmmountInUSD = CurrencyFrom.ConvertToUSD(AmmountToExchange);

			cout << "\t" << fixed << setprecision(3) << AmmountToExchange << "  "
				<< CurrencyFrom.CurrencyCode << " = " << AmmountInUSD << " USD\n";
			if (CurrencyTo.CurrencyCode == "USD")
			{
				cout << "\t" << fixed << setprecision(3) << clsUtil::NumberToText(AmmountToExchange)
					 << CurrencyFrom.CurrencyCode << " = " << clsUtil::NumberToText(AmmountInUSD) <<"USD\n";
				return;
			}
			
			_PrintCurrencyCard(CurrencyTo, "Converting From USD To\n\n\tTo:");
			float AmmountToFrom = CurrencyFrom.ConvertToOtherCurrency(CurrencyTo,AmmountToExchange);

			cout << "\t" << fixed << setprecision(3)  << AmmountToExchange << "  " << CurrencyFrom.CurrencyCode 
				 << " = " << AmmountToFrom<< " " << CurrencyTo.CurrencyCode << "\n";

			cout << "\t"  << clsUtil::NumberToText(AmmountToExchange) << "" << CurrencyFrom.CurrencyCode
			     << " = " << clsUtil::NumberToText(AmmountToFrom) << CurrencyTo.CurrencyCode << "\n";
		}
	}
public:
	static void CurrencyCalculatorScreen()
	{
		char Continue = 'Y';
		while ((Continue == 'Y') || (Continue == 'y'))
		{
			_DrawScreenHeader("\tCalaculate Currency Screen");

			clsCurrency CurrencyFrom = _GetCurrencyByCode("\tPlease Enter Currency1 Code:\t");
			clsCurrency CurrencyTo = _GetCurrencyByCode("\n\tPlease Enter Currency2 Code:\t",CurrencyFrom);
			float AmmountToExchange = clsInputValidate::ReadNumber<float>("\tPlease Enter Valid Float Number:\t", "\n\tEnter Ammount To Exchange:\t");

			_ExchangeCurrency(CurrencyFrom, CurrencyTo, AmmountToExchange);
			Continue = clsInputValidate::ReadChar("\n\tDo You Want To Perform Another Exchange(y/n) ?\t");
		}
	}
};