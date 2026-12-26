#pragma once
#include "clsScreen.h"
#include <iomanip>
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsUsersListScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

using namespace std;

class clsManageUsersCreen :protected clsScreen
{
private:
	enum enManageUsersOptions
	{
		eListUsers = 1, eAddUser = 2, eDeleteUser = 3,
		eUpdateUser = 4, eFindUser = 5, eMainMenu = 6,
	};

	static enManageUsersOptions _ReadManageUsersOption()
	{
		cout << setw(37) << left << "" << "Choose What You Want To Do [1 to 6]?\t";
		short Choice = clsInputValidate::ReadNumberBetween<short>(1, 6,"\tEnter Number Between 1 to 6 ? \t");
		return (enManageUsersOptions)Choice;
	}

	static void _GoBackToManageUsersMenu()
	{
		cout << endl << "\tPress Any Key To Go Back To Manage Users Menu...";
		system("pause>nul");
		system("cls");
		ShowManageUsersScreen();

	}

	static void _ShowUsersListScreen()
	{
		/*cout << "\tThis Will Show Users List Screen...";*/
		clsUsersListScreen::ShowUserList();
	}
	static void _ShowAddNewUserScreen()
	{
		/*cout << "\tThis Will Show Add New User Screen...";*/
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}
	static void _ShowDeleteUserScreen()
	{
		//cout << "\tThis Will Show Delete Cleints Screen...";
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}
	static void _ShowUpdateUserScreen()
	{
		//cout << "\tThis Will Show Update Clients Screen...";
		clsUpdateeUserScree::ShowUpdateUserScreen();
	}
	static void _ShowFindUserScreen()
	{
		//cout << "\tThis Will Show Find Client Screen...";
		clsFindUserScreen::ShowFindUserScreen();
	}

	static void _PerformManageUsersOption(enManageUsersOptions Option)
	{
		switch (Option)
		{
		case enManageUsersOptions::eListUsers:
			system("cls");
			_ShowUsersListScreen();
			_GoBackToManageUsersMenu();
			break;
		case enManageUsersOptions::eAddUser:
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToManageUsersMenu();
			break;
		case enManageUsersOptions::eDeleteUser:
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToManageUsersMenu();
			break;
		case enManageUsersOptions::eUpdateUser:
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToManageUsersMenu();
			break;
		case enManageUsersOptions::eFindUser:
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUsersMenu();
			break;
		case enManageUsersOptions::eMainMenu:
			break;
		}
	}
public:
	static void ShowManageUsersScreen()
	{
		if (!clsScreen::checkAccessRights(clsUser::enPermissions::permManageUsersMenue))
		{
			return;
		}
		clsScreen::_DrawScreenHeader("\t    Manage Users Menu");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t  Manage Users Menu\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] Show Users List.\n";
		cout << setw(37) << left << "" << "\t[2] Add New User.\n";
		cout << setw(37) << left << "" << "\t[3] Delete User.\n";
		cout << setw(37) << left << "" << "\t[4] Update User Info.\n";
		cout << setw(37) << left << "" << "\t[5] Find User.\n";
		cout << setw(37) << left << "" << "\t[6] Main Menu.\n";
		cout << setw(37) << left << "" << "===========================================\n";
		_PerformManageUsersOption(_ReadManageUsersOption());
	}
};