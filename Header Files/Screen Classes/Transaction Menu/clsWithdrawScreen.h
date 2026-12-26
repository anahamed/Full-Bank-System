#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include <iostream>

using namespace std;

class clsWithdrawScreen :protected clsScreen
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
    static void ShowWithdrawScreen()
    {
        _DrawScreenHeader("\t    Withdraw Screen");

        string ClientAccountNumber = clsInputValidate::ReadString("\tPlease Enter Client Account Number:\t");
        while (!clsBankClient::IsClientExist(ClientAccountNumber))
        {
            ClientAccountNumber = clsInputValidate::ReadString("\tAccount Number is not Found, Try Again:\t");
        }

        clsBankClient Client = clsBankClient::Find(ClientAccountNumber);
        _Print(Client);

        double WithdrawAmount = clsInputValidate::ReadNumberBetween<double>(0,Client.AccountBalance,"","\tPlease Enter Valid Double:\t", "\n\tPlease Enter Withdraw Amount : \t");

        char Answer = clsInputValidate::ReadChar("\nAre You Sure You Want to Perform This Transaction (y/n):\t");

        if (Answer == 'Y' || Answer == 'y')
        {
            if(Client.Withdraw(WithdrawAmount))
            {            
                cout << "\n\tAmount Deposited Successfully.\n";
                cout << "\n\tNew Balance Is: " << Client.AccountBalance;
            }
            else
            {
                cout << "\n\tCannot withdraw, Insuffecient Balance! (the Withdraw Amount Bigger than The Balance).\n";
                cout << "\n\tAmout to withdraw is: " << WithdrawAmount;
                cout << "\n\tYour Balance is: " << Client.AccountBalance;
            }
        }
        else
        {
            cout << "\n\tOperation was cancelled.\n";
        }
    }
};

