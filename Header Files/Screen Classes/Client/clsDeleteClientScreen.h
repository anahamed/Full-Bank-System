#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;

class clsDeleteClientScreen : protected clsScreen
{
private:
    static void _Print(clsBankClient Client)
    {
        cout << "\n\tClient Card:";
        cout << "\n\t_______________________________";
        cout << "\n\tFirstName   :" << Client.FirstName;
        cout << "\n\tLastName    :" << Client.LastName;
        cout << "\n\tFull Name   :" << Client.FullName();
        cout << "\n\tEmail       :" << Client.Email;
        cout << "\n\tPhone       :" << Client.Phone;
        cout << "\n\tAcc. Number :" << Client.AccountNumber;
        cout << "\n\tPassword    :" << Client.PinCode;
        cout << "\n\tBalance     :" << Client.AccountBalance;
        cout << "\n\t_______________________________" << endl;

    }
public:
    static void ShowDeleteClientScreen()
    {
        if (!clsScreen::checkAccessRights(clsUser::enPermissions::permDeleteClient))
        {
            return;
        }

        _DrawScreenHeader("\t Delete Client Screen");
        string ClientAccountNumber = clsInputValidate::ReadString("\tPlease Enter The Client Account Number:\t");
        while (!clsBankClient::IsClientExist(ClientAccountNumber))
        {
            ClientAccountNumber = clsInputValidate::ReadString("\tClient Account With This Number Is Not Existed, Please Try Another One:\t");
        }
        
        clsBankClient Client = clsBankClient::Find(ClientAccountNumber);
        
        _Print(Client);

        char Answer = clsInputValidate::ReadChar("\n\tAre You Sure You Want To Update This Client Account(y/n):\t");
        if (Answer == 'y' || Answer == 'Y')
        {
            if (Client.Delete())
            {
                cout << "\n\tClient Account Deleted Successfully" << endl;
                _Print(Client);
            }
            else
            {
                cout << "\n\tErorr, Client Account Had Not Delete" << endl;
            }
        }
    }
};

