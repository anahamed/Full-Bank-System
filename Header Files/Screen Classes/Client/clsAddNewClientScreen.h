#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsScreen.h"

using namespace std;

class clsAddNewClientScreen :protected clsScreen
{
private:
    static void _ReadClientInfo(clsBankClient& Client)
    {

        Client.FirstName = clsInputValidate::ReadString("\n\tEnter FirstName: ");
        Client.LastName = clsInputValidate::ReadString("\tEnter LastName: ");
        Client.Email = clsInputValidate::ReadString("\tEnter Email: ");
        Client.Phone = clsInputValidate::ReadString("\tEnter Phone: ");
        Client.PinCode = clsInputValidate::ReadString("\tEnter PinCode: ");

        cout << endl;
        Client.AccountBalance = clsInputValidate::ReadNumber<double>("\tInvallid Input, Please Try Again\n", "\tEnter Account Balance: ");
    }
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
    static void ShowAddNewClientScreen()
    {
        if (!clsScreen::checkAccessRights(clsUser::enPermissions::permAddNewClient))
        {
            return;
        }
        clsScreen::_DrawScreenHeader("\t  Add New Client Screen");

        string ClientAccountNumber = clsInputValidate::ReadString("\tPlease Enter The Client Account Number:\t");
        while (clsBankClient::IsClientExist(ClientAccountNumber))
        {
            ClientAccountNumber = clsInputValidate::ReadString("\tThis Account Number Is Already Used, Please Try Another One\n");
        }

        clsBankClient Client = clsBankClient::GetAddNewClientObject(ClientAccountNumber);

        _ReadClientInfo(Client);

        clsBankClient::enSaveFileResult SaveFileResult;

        SaveFileResult = Client.Save();

        switch (SaveFileResult)
        {
        case clsBankClient::enSaveFileResult::svSucceeded:
        {
            cout << "\n\t__________________________________________________\n\tNew Client Account Saved Successfully :-)\n";
            _Print(Client);
            break;
        }
        case clsBankClient::enSaveFileResult::svFaildEmptyObject:
        {
            cout << "\n\t__________________________________________________\n\tError, Account Was Not Updated Because It Is Empty\n";
            break;
        }
        case clsBankClient::enSaveFileResult::svFaildClientExist:
        {
            cout << "\n\t__________________________________________________\n\tError,There Is An Account With This Account Number \n";
            break;
        }
        }
    }

};

