#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include <iostream>
#include "clsInputValidate.h"
#include <iomanip>

using namespace std;

class clsDeleteUserScreen : public clsScreen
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
public:
	static void ShowDeleteUserScreen()
	{
		_DrawScreenHeader("Delete User Screen");
		string UserName = clsInputValidate::ReadString("\tPlaese Enter UserName:\t");
		while (!clsUser::IsUserExist(UserName))
		{
			UserName = clsInputValidate::ReadString("\n\tUserName Is Not Find, Choose another one:\t");
		}
		clsUser UserToDel = clsUser::FindUser(UserName);


		_Print_UserCard(UserToDel);
		char Answer = clsInputValidate::ReadChar("\tAre You Sure You Want To Delete This User(Y/N):\t");

		if (Answer == 'y' || Answer == 'Y')
		{
			if (UserToDel.Delete())
			{
				cout << "\n\tUser Deleted Successfully" << endl;
			}
			else
			{
				cout << "\n\tAn Eror Accorud User  Not Delete" << endl;
			}
		}
		else
		{
			cout << "\n\tUser Will Not Delete" << endl;
		}
	}
};