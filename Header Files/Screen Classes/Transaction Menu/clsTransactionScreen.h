#pragma once
#include "clsScreen.h"
#include <iomanip>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"


using namespace std;

class clsTransactionScreen :protected clsScreen
{
private:
	enum enTransactionsOptions
	{
		eDeposit = 1, eWithdarw = 2, eShowListBalances = 3,
		eShowTransfer=4,eShowTransferLogRegister =5 ,eShowMainMenuScreen = 6
	};

	static enTransactionsOptions _ReadTransactionOption()
	{
		cout << setw(37) << left << "" << "Choose What You Want To Do [1 to 6]?\t";
		short Choice = clsInputValidate::ReadNumberBetween<short>(1, 6, "\tEnter Number Between 1 to 6?\t");
		return (enTransactionsOptions)Choice;
	}

	static void _GoBackToTransactionScreen()
	{
		cout << endl << "\n\tPress Any Key To Go Back To Transactios Screen...";
		system("pause>nul");
		system("cls");
		ShowTransactionScreen();

	}

	static void _ShowDepositScreen()
	{
		/*cout << "This Is Show Deposit Screen";*/
		clsDepositScreen::ShowDepositScreen();
	}
	static void _ShowWithdrawScreen()
	{
		/*cout << "This Will Show Withdraw Screen";*/
		clsWithdrawScreen::ShowWithdrawScreen();

	}
	static void _ShowTotalBalancesScreen()
	{
		//cout << "This Will Show Total Balances Screen";
		clsTotalBalancesScreen::SowClientsTotalBalances();
	}
	static void _ShowTransferScreen()
	{
		/*cout << "This Is Show Transfer Screen";*/
		clsTransferScreen::ShowTransferScreen();
	}
	static void _ShowTransferLogRegisterScreen()
	{
		/*cout << "This Is Show Transfer Log Register Screen";*/
		clsTransferLogScreen::ShowTransferLogListScreen();
	}
	static void _PerformMainMenuOption(enTransactionsOptions Option)
	{
		switch (Option)
		{
		case enTransactionsOptions::eDeposit:
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionScreen();
			break;
		case enTransactionsOptions::eWithdarw:
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionScreen();
			break;
		case enTransactionsOptions::eShowListBalances:
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionScreen();
			break;
		case enTransactionsOptions::eShowTransfer:
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionScreen();
			break;
		case enTransactionsOptions::eShowTransferLogRegister:
			system("cls");
			_ShowTransferLogRegisterScreen();
			_GoBackToTransactionScreen();
			break;
		case enTransactionsOptions::eShowMainMenuScreen:
			break;
		}
	}
public:
	static void ShowTransactionScreen()
	{
		if (!clsScreen::checkAccessRights(clsUser::enPermissions::permTransactionMenu))
		{
			return;
		}
		clsScreen::_DrawScreenHeader("\t  Transaction Screen");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\tTransaction Screen\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] Deposit.\n";
		cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
		cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
		cout << setw(37) << left << "" << "\t[4] Transfer.\n";
		cout << setw(37) << left << "" << "\t[5] Transfe Log.\n";
		cout << setw(37) << left << "" << "\t[6] Main Menu.\n";
		cout << setw(37) << left << "" << "===========================================\n";
		_PerformMainMenuOption(_ReadTransactionOption());
	}
};

