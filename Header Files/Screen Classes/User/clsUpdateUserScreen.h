#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include <iostream>
#include "clsInputValidate.h"
#include <iomanip>

using namespace std;

class clsUpdateeUserScree : public clsScreen
{
private:
	static void  _Print_UserCard(clsUser User)
	{
		cout << "\n\t_____________________________\n";
		cout << "\tClient Info Card:";
		cout << "\n\t_____________________________\n";
		cout << "\tFirst Name :\t" << User.FirstName << endl;
		cout << "\tLast Name  :\t" << User.LastName << endl;
		cout << "\tFullName   :\t" << User.FullName() << endl;
		cout << "\tEmail      :\t" << User.Email << endl;
		cout << "\tPhone      :\t" << User.Phone << endl;
		cout << "\tUser Name  :\t" << User.UserName << endl;
		cout << "\tPassword   :\t" << User.Password << endl;
		cout << "\tPermissions:\t" << User.Permission << endl;
		cout << "\t_____________________________\n";
	}
	static short _ReadPermissions()
	{
		short PermissionS = 0;
		cout << "\n\t_____________________________" << endl;
		cout << "\tEnter Permissions\n";
		char Answer = clsInputValidate::ReadChar("\tDo You Want To Give Full Access (y/n):\t");
		if (Answer == 'Y' || Answer == 'y')
		{
			return -1;
		}

		cout << "\n\tDo you want to give access to : \n\n ";


		Answer = clsInputValidate::ReadChar("\tShow Client List (y/n):\t");
		if (Answer == 'Y' || Answer == 'y')
		{
			PermissionS += clsUser::enPermissions::permShowClientList;
		}

		Answer = clsInputValidate::ReadChar("\tAdd New Client (y/n):\t");
		if (Answer == 'Y' || Answer == 'y')
		{
			PermissionS += clsUser::enPermissions::permAddNewClient;
		}

		Answer = clsInputValidate::ReadChar("\tDelete Client (y/n):\t");
		if (Answer == 'Y' || Answer == 'y')
		{
			PermissionS += clsUser::enPermissions::permDeleteClient;
		}

		Answer = clsInputValidate::ReadChar("\tUpdate Client Info (y/n):\t");
		if (Answer == 'Y' || Answer == 'y')
		{
			PermissionS += clsUser::enPermissions::permUpdateClient;
		}
		Answer = clsInputValidate::ReadChar("\tFind Client (y/n):\t");
		if (Answer == 'Y' || Answer == 'y')
		{
			PermissionS += clsUser::enPermissions::permFindClient;
		}
		Answer = clsInputValidate::ReadChar("\n\tTransaction Menu (y/n):\t");
		if (Answer == 'Y' || Answer == 'y')
		{
			PermissionS += clsUser::enPermissions::permTransactionMenu;
		}
		Answer = clsInputValidate::ReadChar("\tManage Users Menue (y/n):\t");
		if (Answer == 'Y' || Answer == 'y')
		{
			PermissionS += clsUser::enPermissions::permManageUsersMenue;
		}
		Answer = clsInputValidate::ReadChar("\tShow Login Registers List (y/n):\t");
		if (Answer == 'Y' || Answer == 'y')
		{
			PermissionS += clsUser::enPermissions::permShowLoginRegistersScreen;
		}
		Answer = clsInputValidate::ReadChar("\tCurrency Exchange Menu (y/n):\t");
		if (Answer == 'Y' || Answer == 'y')
		{
			PermissionS += clsUser::enPermissions::permCurrencyExchangeMenu;
		}
		return PermissionS;
	}
	static void  _Read_UserInfo(clsUser& User)
	{
		User.FirstName = clsInputValidate::ReadString("\n\tPlease Enter FirstName:\t");
		User.LastName = clsInputValidate::ReadString("\tPlease Enter LastName:\t");
		User.Email = clsInputValidate::ReadString("\n\tPlease Enter Email:\t");
		User.Phone = clsInputValidate::ReadString("\tPlease Enter Phone:\t");

		User.Password = clsInputValidate::ReadString("\n\tPlease Enter Password:\t");
		User.Permission = _ReadPermissions();

	}
public:
	static void ShowUpdateUserScreen()
	{
		_DrawScreenHeader("\tUpdate User Screen");
		string UserName = clsInputValidate::ReadString("\tPlaese Enter UserName:\t");
		while (!clsUser::IsUserExist(UserName))
		{
			UserName = clsInputValidate::ReadString("\n\tUserName Is Not Find, Choose another one:\t");
		}
		clsUser UserToUpdate = clsUser::FindUser(UserName);


		_Print_UserCard(UserToUpdate);
		char Answer = clsInputValidate::ReadChar("\tAre You Sure You Want To Update This User(Y/N):\t");

		if (Answer == 'y' || Answer == 'Y')
		{
			_Read_UserInfo(UserToUpdate);
			clsUser::enSaveResult SaveResult =UserToUpdate.Save();

			switch (SaveResult)
			{
				case clsUser::enSaveResult::eSaveSucceeded:
				{
					cout << "\n\tUser Updated Successfully" << endl;
					_Print_UserCard(UserToUpdate);
					break;
				}
				case clsUser::enSaveResult::eSaveFaildEmptyOject:
				{
					cout << "\n\tError, User Wasnot Saved Because it is empty" << endl;
					break;
				}
			}
		}
		else
		{
			cout << "\n\tUser Will Not Update" << endl;
		}
	}
};