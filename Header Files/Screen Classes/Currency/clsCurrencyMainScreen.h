#pragma once
#include "clsScreen.h"
#include <iomanip>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsCurenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"

using namespace std;
class clsCurrencyMainScreen : public clsScreen
{

private:
	enum enCurrencyExchangeOptions
	{
		eListCurrencies = 1, eFindCurrency = 2, eUpdateCurrencyRate = 3,
		eCurrencyCalculator = 4, eShowMainMenuScreen = 5
	};

	static enCurrencyExchangeOptions _ReadTransactionOption()
	{
		cout << setw(37) << left << "" << "Choose What You Want To Do [1 to 5]?\t";
		short Choice = clsInputValidate::ReadNumberBetween<short>(1, 5, "\tEnter Number Between 1 to 5?\t");
		return (enCurrencyExchangeOptions)Choice;
	}

	static void _GoBackToCurrencyExchangeScreen()
	{
		cout << endl << "\n\tPress Any Key To Go Back To Currencies Screen...";
		system("pause>nul");
		system("cls");
		ShowCurrencyExchangMenuScreen();
	}

	static void _ShowCurrenciesList()
	{
		//cout << "This Will Show Currencies List Screen\n";
		clsCurenciesListScreen::ShowCurrenciesList();
	}
	static void _ShowFindCurrency()
	{
		//cout << "This Will Show Find CurrencyScreen\n";
		clsFindCurrencyScreen::FindCurrencyScreen();
	}
	static void _ShowUpdateCurrencyRate()
	{
		//cout << "This Is Will Show Update Rate Screen\n";
		clsUpdateCurrencyRateScreen::UpdateCurrencyRateScreen();
	}
	static void _ShowCurrencyCalculator()
	{
		//cout << "This Will Show Currency Calculator Screen \n";
		clsCurrencyCalculatorScreen::CurrencyCalculatorScreen();
	}

	static void _PerformMainMenuCurrenciesOptions(enCurrencyExchangeOptions Option)
	{
		switch (Option)
		{
		case enCurrencyExchangeOptions::eListCurrencies:
			system("cls");
			_ShowCurrenciesList();
			_GoBackToCurrencyExchangeScreen();
			break;
		case enCurrencyExchangeOptions::eFindCurrency:
			system("cls");
			_ShowFindCurrency();
			_GoBackToCurrencyExchangeScreen();
			break;
		case enCurrencyExchangeOptions::eUpdateCurrencyRate:
			system("cls");
			_ShowUpdateCurrencyRate();
			_GoBackToCurrencyExchangeScreen();
			break;
		case enCurrencyExchangeOptions::eCurrencyCalculator:
			system("cls");
			_ShowCurrencyCalculator();
			_GoBackToCurrencyExchangeScreen();
			break;
		case enCurrencyExchangeOptions::eShowMainMenuScreen:
			break;
		}
	}
public:
	static void ShowCurrencyExchangMenuScreen()
	{
		if (!clsScreen::checkAccessRights(clsUser::enPermissions::permCurrencyExchangeMenu))
		{
			return;
		}
		clsScreen::_DrawScreenHeader("    Currancy Exhange Main Screen");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\tCurrency Exhange Menue\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
		cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
		cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
		cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
		cout << setw(37) << left << "" << "\t[5] Main Menu.\n";
		cout << setw(37) << left << "" << "===========================================\n";
		_PerformMainMenuCurrenciesOptions(_ReadTransactionOption());
	}
};

