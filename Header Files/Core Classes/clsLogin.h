#pragma once
#include "clsScreen.h"
#include "clsMainScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
#include "Global.h"

#include <iostream>

using namespace std;

class clsLogin : public clsScreen
{
private:
	static bool _Login()
	{
		short LoginFaildCounter = 0;
		bool LoginFaild = false;
		string UserName, Password;
		do
		{
			if (LoginFaild)
			{
				LoginFaildCounter++;
				cout << "\n\tInvalid Username\\Password!!\n";
				cout << "\tYou Have " <<3-LoginFaildCounter<<" Trial(s) To Login.\n\n";

				if (LoginFaildCounter == 3)
				{
					cout << "\tYou are Locked After 3 Faild Trials " << endl;
					return false;
				}
			}
			UserName = clsInputValidate::ReadString("\tEnter Username:\t");
			Password = clsInputValidate::ReadString("\tEnter Password:\t");
			CurrentUser = clsUser::FindUser(UserName,Password);

			LoginFaild = CurrentUser.IsEmpty();
	
		} while (LoginFaild);
		CurrentUser.RegisterLogin();
		clsMainScreen::ShowMainMenuScreen();
		return true;

	}
public:
	static bool ShowLoginScreen()
	{
		system("cls");
		clsScreen::_DrawScreenHeader("\t       Login Screen");
		return _Login();
	}
};

