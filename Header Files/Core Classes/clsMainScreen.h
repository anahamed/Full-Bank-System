#pragma once
#include "clsScreen.h"
#include <iomanip>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsClientsListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionScreen.h"
#include "Global.h"
#include "clsManageUsersCreen.h"
#include "clsLoginRegisterListScreen.h"
#include "clsCurrencyMainScreen.h"

using namespace std;

class clsMainScreen :protected clsScreen
{
private:
	enum enMainMenuOptions
	{
		eListClients = 1, eAddClient = 2, eDeleteClient = 3,
		eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenu = 6,
		eManageUsers = 7, eLoginRegisters =8,eCurrencyExchangeMenu =9 ,eLogOut = 10
	};

	static enMainMenuOptions _ReadMainMenuOption()
	{
		cout << setw(37) << left << "" << "Choose What You Want To Do [1 to 10]?\t";
		short Choice = clsInputValidate::ReadNumberBetween<short>(1, 10, "\tEnter Number Between 1 to 10?\t");
		return (enMainMenuOptions)Choice;
	}

	static void _GoBackToMainMenu()
	{
		cout << endl << "\tPress Any Key To Go Back To Main Menu...";
		system("pause>nul");
		system("cls");
		ShowMainMenuScreen();

	}

	static void _ShowAllClientsScreen()
	{
		//cout << "This Is Show Client List Screen";
		clsClientsListScreen::ShowClientList();
	}
	static void _ShowAddNewClientsScreen()
	{
		/*cout << "This Will Show Add New Clients Screen";*/
		clsAddNewClientScreen::ShowAddNewClientScreen();
	}
	static void _ShowDeleteClientsScreen()
	{
		//cout << "This Will Show Delete Cleints Screen";
		clsDeleteClientScreen::ShowDeleteClientScreen();
	}
	static void _ShowUpdateClientsScreen()
	{
		//cout << "This Will Show Update Clients Screen";
		clsUpdateClientScreen::ShowUpdateClientScreen();
	}
	static void _ShowFindClientScreen()
	{
		//cout << "This Will Show Find Client Screen";
		clsFindClientScreen::ShowFindClientScreen();
	}
	static void _ShowTransactionMenu()
	{

		//cout << "This Will Show Transaction Menu";
		clsTransactionScreen::ShowTransactionScreen();
	}
	static void _ShowManageUsersMenu()
	{
		//cout << "This Will Show Manage Users Menu";
		clsManageUsersCreen::ShowManageUsersScreen();
	}
	static void _ShowEndScreen()
	{
		cout << "\n__________________________________________________\n"
			<< "                  Program Ends :-)"
			<< "\n     Press any key to go back to login"
			<< endl << "__________________________________________________\n";
		system("pause>nul");
	}
	static void _ShowLoginRegistersScreen()
	{
		clsLoginRegisterListScreen::ShowRegisterLoginListScreen();
	}

	static void _Logout()
	{
		CurrentUser = clsUser::FindUser("", "");
		_ShowEndScreen();
	}

	static void _ShowCurrencyExchangeMenu()
	{
		//cout << "This Will Show Currency ExchangeScreen";
		clsCurrencyMainScreen::ShowCurrencyExchangMenuScreen();
	}
	static void _PerformMainMenuOption(enMainMenuOptions Option)
	{
		switch (Option)
		{
		case enMainMenuOptions::eListClients:
			system("cls");
			_ShowAllClientsScreen();
			_GoBackToMainMenu();
			break;
		case enMainMenuOptions::eAddClient:
			system("cls");
			_ShowAddNewClientsScreen();
			_GoBackToMainMenu();
			break;
		case enMainMenuOptions::eDeleteClient:
			system("cls");
			_ShowDeleteClientsScreen();
			_GoBackToMainMenu();
			break;
		case enMainMenuOptions::eUpdateClient:
			system("cls");
			_ShowUpdateClientsScreen();
			_GoBackToMainMenu();
			break;
		case enMainMenuOptions::eFindClient:
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMenu();
			break;
		case enMainMenuOptions::eShowTransactionsMenu:
			system("cls");
			_ShowTransactionMenu();
			_GoBackToMainMenu();
			break;
		case enMainMenuOptions::eManageUsers:
			system("cls");
			_ShowManageUsersMenu();
			_GoBackToMainMenu();
			break;
		case enMainMenuOptions::eLoginRegisters:
			system("cls");
			_ShowLoginRegistersScreen();
			_GoBackToMainMenu();
			break;
		case enMainMenuOptions::eCurrencyExchangeMenu:
			system("cls");
			_ShowCurrencyExchangeMenu();
			_GoBackToMainMenu();
			break;
		case enMainMenuOptions::eLogOut:
			system("cls");
			_Logout();
			break;
		}
	}
public:
	static void ShowMainMenuScreen()
	{
		system("cls");
		clsScreen::_DrawScreenHeader("\t\tMain Menu");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t\tMain Menu\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1]  Show Clients List.\n";
		cout << setw(37) << left << "" << "\t[2]  Add New Client.\n";
		cout << setw(37) << left << "" << "\t[3]  Delete Client.\n";
		cout << setw(37) << left << "" << "\t[4]  Update Client Info.\n";
		cout << setw(37) << left << "" << "\t[5]  Find Client.\n";
		cout << setw(37) << left << "" << "\t[6]  Transactions.\n";
		cout << setw(37) << left << "" << "\t[7]  Manage Users.\n";
		cout << setw(37) << left << "" << "\t[8]  Login Registers .\n";
		cout << setw(37) << left << "" << "\t[9]  Currency Exchange.\n";
		cout << setw(37) << left << "" << "\t[10] Logout.\n";
		cout << setw(37) << left << "" << "===========================================\n";
		_PerformMainMenuOption(_ReadMainMenuOption());
	}
};
