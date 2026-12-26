#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsPerson.h"
#include "clsInputValidate.h"
#include <iostream>
class clsFindClientScreen :    protected clsScreen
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
    static void ShowFindClientScreen()
    {
        if (!clsScreen::checkAccessRights(clsUser::enPermissions::permFindClient))
        {
            return;
        }
        _DrawScreenHeader("\t  Find Client Screen");

        string ClientAccountNumber = clsInputValidate::ReadString("\tPlease Enter The Client Account Number:\t");
        while (!clsBankClient::IsClientExist(ClientAccountNumber))
        {
            ClientAccountNumber = clsInputValidate::ReadString("\tAccount Number is not Found, Choose Another On:\t");
        }

        clsBankClient Client = clsBankClient::Find(ClientAccountNumber);

        if (!Client.IsEmpty())
        {
            cout << "\n\tClient Find -:)\n";
            _Print(Client);
        }
        else
        {
            cout << "\n\tClient Was not Find -:)\n";
        }
    }
};

