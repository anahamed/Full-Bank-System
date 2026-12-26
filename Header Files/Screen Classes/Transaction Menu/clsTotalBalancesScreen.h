#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include"clsUtil.h"
#include <iostream>

using namespace std;

class clsTotalBalancesScreen :protected clsScreen
{
private:
    static void _PrintClientBalance(clsBankClient Client)
    {
        cout << setw(25) << left << "" << "| " << left << setw(15) << Client.AccountNumber;
        cout << "|" << left << setw(40) << Client.FullName();
        cout << "|" << left << setw(12) << Client.AccountBalance << endl;
    }
public:
    static void SowClientsTotalBalances()
    {
        vector <clsBankClient> vClients = clsBankClient::GetClientsList();

        string Title = "\t  Balances List Screen";
        string SubTitle = "\t   (" + to_string(vClients.size()) + ") Client(s)";
        _DrawScreenHeader(Title, SubTitle);

        cout << setw(25) << left << "" << "\n\t\t_________________________________________________________________________________\n" << endl;

        cout << setw(25) << left << "" << "| " << left << setw(15) << "Accout Number";
        cout << "| " << left << setw(40) << "Client Name";
        cout << "| " << left << setw(12) << "Balance\n";
        cout << setw(25) << left << "" << "\n\t\t_________________________________________________________________________________\n" << endl;

        if (vClients.size() <= 0)
        {
            cout << "\n\n\t\t\t\tThe System Has not Any Client\n" << endl;
        }
        else
        {
            for (clsBankClient Client : vClients)
            {
                _PrintClientBalance(Client);
            }
        }
        cout << setw(25) << left << "" << "\n\t\t_________________________________________________________________________________\n" << endl;
        if (vClients.size() <= 0)
        {
            cout << "\n\n\t\t\t\t\tThe System Has not Any Client, So the Total Balance Is 0 Zero\n" << endl;
        }
        else
        {
            double TotalBalances = clsBankClient::GetClientsTotalBalances();
            cout << "\n\n\t\t\t\t\t\tTotal Balances = " << TotalBalances;
            cout << "\n\t\t\tTotal Balances Is: " << clsUtil::NumberToText((int)TotalBalances) << "\n" << endl;
            cout << setw(25) << left << "" << "\n\t\t_________________________________________________________________________________\n" << endl;
        }

    }
};

