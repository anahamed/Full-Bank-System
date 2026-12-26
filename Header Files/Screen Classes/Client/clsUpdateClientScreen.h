#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;

class clsUpdateClientScreen : protected clsScreen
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
    static void _ReadClientInfo(clsBankClient& Client)
    {

        Client.FirstName = clsInputValidate::ReadString("\n\tEnter FirstName: ");
        Client.LastName = clsInputValidate::ReadString("\tEnter LastName: ");
        Client.Email = clsInputValidate::ReadString("\tEnter Email: ");
        Client.Phone = clsInputValidate::ReadString("\tEnter Phone: ");
        Client.PinCode = clsInputValidate::ReadString("\tEnter PinCode: ");

        cout << endl;
        Client.AccountBalance = clsInputValidate::ReadNumber<double>("Invallid Input, Please Try Again\n", "\tEnter Account Balance: ");
    }
public:
    static void ShowUpdateClientScreen()
    {
        if (!clsScreen::checkAccessRights(clsUser::enPermissions::permUpdateClient))
        {
            return;
        }

        _DrawScreenHeader("\t  Update Client Screen");

        string ClientAccountNumber = clsInputValidate::ReadString("\tPlease Enter The Client Account Number\t");
        while (!clsBankClient::IsClientExist(ClientAccountNumber))
        {
            ClientAccountNumber = clsInputValidate::ReadString("\tInvallid Account Number , Please Enter The Client Account Number\t");
        }

        clsBankClient Client = clsBankClient::Find(ClientAccountNumber);
        _Print(Client);

        

        char Answer = clsInputValidate::ReadChar("\n\tAre You Sure You Want To Update This Client Account(y/n):\t");

        if (Answer == 'y' || Answer == 'Y')
        {
            cout << "\n\n\tUpdate Client Info\n";
            cout << "\t__________________________________________________" << endl;
            _ReadClientInfo(Client);

            clsBankClient::enSaveFileResult SaveFileResult;

            SaveFileResult = Client.Save();

            switch (SaveFileResult)
            {
            case clsBankClient::enSaveFileResult::svSucceeded:
            {
                cout << "\n\t__________________________________________________\n\tAccount Updated Successfully :-)\n";
                _Print(Client);
                break;
            }
            case clsBankClient::enSaveFileResult::svFaildEmptyObject:
            {
                cout << "\n\t__________________________________________________\n\tError, Account Was Not Updated Because It Is Empty\n";
                break;
            }
            }
        }
    }
};

