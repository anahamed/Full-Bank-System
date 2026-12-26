#pragma once
#include "Global.h"
#include "clsUser.h"
#include "clsDate.h"
#include <iostream>

using namespace std;

class clsScreen
{
private:
	static void _PrintDateandUser()
	{
		cout << "\t\t\t\t\t\t    User:  " << CurrentUser.UserName <<"\n";
		cout << "\t\t\t\t\t\t    Date:  " 
			 <<clsDate::PrintDateInFormats(clsDate::GetStringSystemDate(), "dd/mm/yyyy") << "\n\n" << endl;
	}
protected:
	static void _DrawScreenHeader(string Title,string SubTitle="")
	{
		system("cls");
		cout << "\t\t\t\t\t______________________________________";
		cout << "\n\n\t\t\t\t\t  " << Title;
		if (SubTitle != "")
		{
			cout << "\n\t\t\t\t\t  " << SubTitle;
		}
		cout << "\n\t\t\t\t\t______________________________________\n\n";
		_PrintDateandUser();
	}

	static bool checkAccessRights(clsUser::enPermissions Permission)
	{
		if (CurrentUser.CheckAccessPermissions(Permission))
		{
			return true;
		}
		else
		{
			cout << "\t\t\t\t\t______________________________________";
			cout << "\n\n\t\t\t\t\t  Access Denied! Contact your Admin.";
			cout << "\n\t\t\t\t\t______________________________________\n\n";
			return false;
		}
	}
};

