#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>

#include "clsString.h"
#include "clsPerson.h"
#include "clsInputValidate.h"

using namespace std;
class clsBankClient :public clsPerson
{
public:
	struct strTransferLogRecord
	{
		string DateTime;
		string Source_AccountNumber;
		string Destination_Accountnumber;
		double Ammount;
		double Source_AccountBalance;
		double Destination_AccountBalance;
		string CurrentUserName;
	};
private:
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	enMode _Mode;


	string _AccountNumber;
	string _PinCode;
	double _AccountBalance;
	bool _MarkedToDelete;

	static clsBankClient _ConvertLineToClientObject(string Line, string Seperator = "#//#")
	{
		vector <string> vClientData;
		vClientData = clsString::Split_String_ToVectorStrings_ByThing(Line, Seperator);

		return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3]
			, vClientData[4], vClientData[5], stod(vClientData[6]));
	}
	static string _ConvertClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
	{
		string Line = Client.FirstName;
		Line += Seperator + Client.LastName;
		Line += Seperator + Client.Email;
		Line += Seperator + Client.Phone;
		Line += Seperator + Client.AccountNumber;
		Line += Seperator + Client.PinCode;
		Line += Seperator + to_string(Client.AccountBalance);

		return Line;
	}

	static vector <clsBankClient> _LoadClientsDataFromFile()
	{
		vector <clsBankClient> vClients;

		fstream ClientsFile;
		ClientsFile.open("Clients.txt", ios::in);

		if (ClientsFile.is_open())
		{
			string ClientLine;

			while (getline(ClientsFile, ClientLine))
			{
				clsBankClient Client = _ConvertLineToClientObject(ClientLine);
				vClients.push_back(Client);
			}
			ClientsFile.close();
		}
		return vClients;

	}
	static void _SaveClientsDataToFile(vector <clsBankClient> vClients)
	{
		fstream ClientsFile;
		ClientsFile.open("Clients.txt", ios::out);

		if (ClientsFile.is_open())
		{
			for (clsBankClient& Client : vClients)
			{
				if (Client._MarkedToDelete == false)
				{
					string ClientLine = _ConvertClientObjectToLine(Client);
					ClientsFile << ClientLine << endl;
				}
			}
			ClientsFile.close();
		}

	}

	void _Update()
	{
		vector <clsBankClient> vClients = _LoadClientsDataFromFile();

		for (clsBankClient& Client : vClients)
		{
			if (Client.AccountNumber == AccountNumber)
			{
				Client = *this;
				break;
			}
		}

		_SaveClientsDataToFile(vClients);
	}
	void _AddNew()
	{
		_AddDataLineToFile(_ConvertClientObjectToLine(*this));
	}

	static void _AddDataLineToFile(string DataLine)
	{
		fstream ClientsFile;
		ClientsFile.open("Clients.txt", ios::out | ios::app);

		if (ClientsFile.is_open())
		{
			ClientsFile << DataLine << endl;

			ClientsFile.close();
		}
	}
	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0, false);
	}
	string _PrepareTransferLogRecord(clsBankClient Destination, double Ammount, string Delim = "#//#")
	{
		string Line = clsDate::GetSystemDateTimeString() + Delim;
		Line += AccountNumber + Delim;
		Line += Destination.AccountNumber + Delim;
		Line += to_string(Ammount) + Delim;
		Line += to_string(AccountBalance) + Delim;
		Line += to_string(Destination.AccountBalance) + Delim;
		Line += CurrentUser.UserName;
		return Line;
	}
	void _RegisterTransferLog(clsBankClient Destination, double Ammount)
	{
		string	Line = _PrepareTransferLogRecord(Destination, Ammount);
		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);
		if (MyFile.is_open())
		{
			MyFile << Line << endl;
			MyFile.close();
		}
	}
	static strTransferLogRecord _ConvertLineRegisterToRecord(string Line)
	{
		strTransferLogRecord TransferRegisterRecord;
		vector <string> Reocrd = clsString::Split_String_ToVectorStrings_ByThing(Line, "#//#");
		TransferRegisterRecord.DateTime = Reocrd[0];
		TransferRegisterRecord.Source_AccountNumber = Reocrd[1];
		TransferRegisterRecord.Destination_Accountnumber = Reocrd[2];
		TransferRegisterRecord.Ammount = stod(Reocrd[3]);
		TransferRegisterRecord.Source_AccountBalance = stod(Reocrd[4]);
		TransferRegisterRecord.Destination_AccountBalance = stod(Reocrd[5]);
		TransferRegisterRecord.CurrentUserName = Reocrd[6];
		return TransferRegisterRecord;
	}
public:
	clsBankClient(enMode Mode, string FirstName, string LastName, string Phone, string Email,
		string AccountNumber, string PinCode, float AccountBalance, bool MarkedToDel = false)
		:clsPerson(FirstName, LastName, Phone, Email)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
		_MarkedToDelete = MarkedToDel;
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	bool MarkedToDelete()
	{
		return _MarkedToDelete;
	}

	string GetPinCode()
	{
		return _PinCode;
	}
	void Set_PinCode(string Value)
	{
		_PinCode = Value;
	}
	__declspec(property(get = GetPinCode, put = Set_PinCode))string PinCode;


	string GetAccountNumber()
	{
		return _AccountNumber;
	}
	__declspec(property(get = GetAccountNumber))string AccountNumber;


	double GetAccountBalance()
	{
		return _AccountBalance;
	}
	void Set_AccountBalance(double Value)
	{
		_AccountBalance = Value;
	}
	__declspec(property(get = GetAccountBalance, put = Set_AccountBalance))double AccountBalance;

	/*void Print()
	{
		cout << "\nClient Card:";
		cout << "\n_______________________________";
		cout << "\nFirstName   :" << FirstName;
		cout << "\nLastName    :" << LastName;
		cout << "\nFull Name   :" << FullName();
		cout << "\nEmail       :" << Email;
		cout << "\nPhone       :" << Phone;
		cout << "\nAcc. Number :" << _AccountNumber;
		cout << "\nPassword    :" << _PinCode;
		cout << "\nBalance     :" << _AccountBalance;
		cout << "\n_______________________________" <<endl;

	}*/

	static clsBankClient Find(string AccountNumber)
	{
		vector <clsBankClient> vClients;
		fstream MyFile;

		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (AccountNumber == Client.AccountNumber)
				{
					MyFile.close();
					return Client;
				}
				vClients.push_back(Client);
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}
	static clsBankClient Find(string AccountNumber, string PinCode)
	{
		vector <clsBankClient> vClients;
		fstream MyFile;

		MyFile.open("Clients", ios::in);

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (AccountNumber == Client.AccountNumber && PinCode == Client.PinCode)
				{
					MyFile.close();
					return Client;
				}
				vClients.push_back(Client);
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}

	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient TempClient = Find(AccountNumber);
		return  (!TempClient.IsEmpty());
	}

	enum enSaveFileResult { svFaildEmptyObject = 0, svFaildClientExist = 1, svSucceeded = 2 };

	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}
	clsBankClient GetAddNewClientObject()
	{
		clsBankClient::GetAddNewClientObject(_AccountNumber);
	}
	enSaveFileResult Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			return enSaveFileResult::svFaildEmptyObject;
		}
		case enMode::UpdateMode:
		{
			_Update();
			return enSaveFileResult::svSucceeded;
		}
		case enMode::AddNewMode:
		{
			if (IsClientExist(_AccountNumber))
			{
				return enSaveFileResult::svFaildClientExist;
			}
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveFileResult::svSucceeded;
			}
		}
		}
	}

	bool Delete()
	{
		vector <clsBankClient> vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C._MarkedToDelete = true;
				break;
			}
		}

		_SaveClientsDataToFile(vClients);
		*this = _GetEmptyClientObject();

		return true;
	}
	static vector <clsBankClient> GetClientsList()
	{
		return _LoadClientsDataFromFile();
	}
	static double GetClientsTotalBalances()
	{
		double Total = 0;
		vector <clsBankClient> vClients = _LoadClientsDataFromFile();
		for (clsBankClient Client : vClients)
		{
			Total += Client.AccountBalance;
		}
		return Total;
	}

	void Deposit(double Amount)
	{
		_AccountBalance += Amount;
		Save();
	}

	bool Withdraw(double Amount)
	{
		if (Amount <= _AccountBalance)
		{
			_AccountBalance -= Amount;
			Save();
			return true;
		}
		{
			return false;
		}
	}
	bool Transfer(double Ammount, clsBankClient& DestInation)
	{
		if (AccountBalance < Ammount)
			return false;

		Withdraw(Ammount);
		DestInation.Deposit(Ammount);
		_RegisterTransferLog(DestInation, Ammount);
		return true;
	}

	static vector <clsBankClient::strTransferLogRecord> GetTransferLogList()
	{
		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::in);
		vector <clsBankClient::strTransferLogRecord> vecRegister;
		if (MyFile.is_open())
		{
			string Line;
			strTransferLogRecord Log;
			while (getline(MyFile, Line))
			{
				Log = _ConvertLineRegisterToRecord(Line);
				vecRegister.push_back(Log);
			}
			MyFile.close();
		}
		return vecRegister;
	}
};

