#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include <iostream>
#include "clsInputValidate.h"
#include <iomanip>

using namespace std;

class clsFindUserScreen : public clsScreen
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
	static void ShowFindUserScreen()
	{
		_DrawScreenHeader("\tFind User Screen");
		string UserName = clsInputValidate::ReadString("\tPlaese Enter UserName:\t");
		while (!clsUser::IsUserExist(UserName))
		{
			UserName = clsInputValidate::ReadString("\n\tUser Is Not Find, Choose another one:\t");
		}
		clsUser UserToFind = clsUser::FindUser(UserName);

		if (!UserToFind.IsEmpty())
		{
			cout << "\n\tUser Found -:)\n";
		}
		else
		{
			cout << "\n\tUser Was Not Found -:(\n";
		}
		_Print_UserCard(UserToFind);

		
	}
};