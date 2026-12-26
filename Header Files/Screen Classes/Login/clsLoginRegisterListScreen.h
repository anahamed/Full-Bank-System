#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"
#include <iomanip>
#include <iostream>

using namespace std;

class clsLoginRegisterListScreen : protected clsScreen
{
private:
	static void _PrintRegisterLine(clsUser::stLoginRegisterRecord Record)
	{
		cout << "\t| " << setw(30) << left << Record.DateTime 
			 << " | " << setw(20) << left << Record.UserName 
			 << " | "<< setw(20) << left << Record.Password 
			 << " | " << setw(20) << left << to_string(Record.Permissiom) << endl;
	}
	static void _PrintRegistersList(vector < clsUser::stLoginRegisterRecord> Registers)
	{
		for (clsUser::stLoginRegisterRecord& LoginRegister : Registers)
		{
			_PrintRegisterLine(LoginRegister);
		}
	}
public:
	static void ShowRegisterLoginListScreen()
	{
		if (!clsScreen::checkAccessRights(clsUser::permShowLoginRegistersScreen)) return;
		vector < clsUser::stLoginRegisterRecord> vecLoginRegisters = clsUser::GetLoginRegisterRecord();
		string Title = "\tLogin Register List Screen";
		string SubTitle = "\t\t" + to_string(vecLoginRegisters.size()) + " Record (s)";
		_DrawScreenHeader(Title, SubTitle);
		cout << "\n\t_________________________________________________________________________________________________\n";
		cout << "\t| " << setw(30) << left << "Date-Time" 
			 << " | " << setw(20) << left << "UserName"
			 << " | "<< setw(20) << left << "Password" 
			 << " | " << setw(20) << left << "Permission";
		cout << "\n\t_________________________________________________________________________________________________" << endl;
		if (vecLoginRegisters.size() > 0)
			_PrintRegistersList(vecLoginRegisters);
		else
			cout << "\t\t\t\tNo Logins Available In the System!\n";

		cout << "\t_________________________________________________________________________________________________" << endl;
	}
};