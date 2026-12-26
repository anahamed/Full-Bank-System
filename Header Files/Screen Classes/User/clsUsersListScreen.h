#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"

using namespace std;

class clsUsersListScreen :protected clsScreen
{
private:
    static void _PrintUserLine(clsUser User)
    {
        cout << setw(8) << left << "" << "| " << setw(12) << left << User.UserName;
        cout << "| " << setw(25) << left << User.FullName();
        cout << "| " << setw(15) << left << User.Phone;
        cout << "| " << setw(20) << left << User.Email;
        cout << "| " << setw(10) << left << User.Password;
        cout << "| " << setw(12) << left << User.Permission << endl;
    }
public:
    static void ShowUserList()
    {
        vector <clsUser> vUsers = clsUser::GetUsersList();
        string Title = "\t    Users List Screen";
        string SubTitle = to_string(vUsers.size()) + "User(s).";

        clsScreen::_DrawScreenHeader(Title, "\t\t" + SubTitle);

        cout << setw(8) << "" << "_______________________________________________________________________________________________________________\n";
        cout << setw(8) << left << "" << "| " << setw(12) << left << "User Name";
        cout << "| " << setw(25) << left << "Full Name";
        cout << "| " << setw(15) << left << "Phone";
        cout << "| " << setw(20) << left << "Email";
        cout << "| " << setw(10) << left << "Password";
        cout << "| " << setw(12) << left << "Perission" << endl;
        cout << setw(8) << "" << "_______________________________________________________________________________________________________________\n";

        if (vUsers.size() <= 0)
        {
            cout << "\n\n\t\t\t\tThe System Has not Any User\n" << endl;
        }
        else
        {
            for (clsUser User : vUsers)
            {
                _PrintUserLine(User);
            }
        }


        cout << setw(8) << "" << "_______________________________________________________________________________________________________________\n";


    }
};

