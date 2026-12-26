#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "Global.h"
#include "clsUtil.h"
#include <fstream>
#include <vector>
#include <iostream>

class clsTransferScreen : protected clsScreen
{
private:
	static void _PrintClientCard(clsBankClient c)
	{
		cout << "\n\tClient Card:\n";
		cout << "\t________________________________________________" << endl;
		cout << "\tFull Name:\t" << c.FullName() << "\n";
		cout << "\tAcc. Number:\t" << c.AccountNumber << "\n";
		cout << "\tBalance:\t" << c.AccountBalance ;
		cout << "\n\t________________________________________________" << endl;
	}
	static clsBankClient _ReadClientAccountNumber(string Meeage,string MessageOfFail,clsBankClient c =clsBankClient::Find("0XXXXXX"))
	{
		clsBankClient Client = clsBankClient::Find(clsInputValidate::ReadString(Meeage));
		while (Client.IsEmpty()||Client.AccountNumber ==c.AccountNumber)
		{
			Client = clsBankClient::Find(clsInputValidate::ReadString(MessageOfFail));
		}

		return Client;
	}

public:
	static bool ShowTransferScreen()
	{
		_DrawScreenHeader("\t  Transfer Screen");
		clsBankClient ClientTransferFrom = _ReadClientAccountNumber("\n\tPlease Enter Account Number To Transfer From:\t", "\tPlease Enter (Valid) Account Number To Transfer From:\t");
		_PrintClientCard(ClientTransferFrom);
		cout << endl;
		clsBankClient ClientTransferTo = _ReadClientAccountNumber("\tPlease Enter Account Number To Transfer To:\t", "\tPlease Enter (Valid) Account Number To Transfer To:\t", ClientTransferFrom);
		_PrintClientCard(ClientTransferTo);


		double Ammount = clsInputValidate::ReadNumberBetween<double>(0,ClientTransferFrom.AccountBalance, "\n\tAmmount Exceeds the Avaliable Balance,Enter Another Ammount:\t","","\n\tEnter Transfer Annount:\t");

		char Answer = clsInputValidate::ReadChar("\n\tAre You Sure You Want To Perform This Operation(y/n):\t");

		if (Answer == 'Y' || Answer == 'y')
		{
			if (ClientTransferFrom.Transfer(Ammount,ClientTransferTo))
			{
				cout << "\n\tTransfer Done Successfully\n";
				_PrintClientCard(ClientTransferFrom);
				cout << endl;
				_PrintClientCard(ClientTransferTo);
				cout << endl;
				return true;
			}
			else
			{
				cout << "\n\tTransfer Failed\n";
				_PrintClientCard(ClientTransferFrom);
				cout << endl;
				_PrintClientCard(ClientTransferTo);
				cout << endl;
				return false;
			}
		}
		else
		{
			cout << "\n\tThis Operation Canceld" << endl;
			_PrintClientCard(ClientTransferFrom);
			cout << endl;
			_PrintClientCard(ClientTransferTo);
			cout << endl;
			return false;
		}
	}

};

