#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>

#include "clsUtil.h"
#include "clsString.h"
#include "clsPerson.h"
#include "clsDate.h"
#include "clsInputValidate.h"

class clsUser : public clsPerson
{
public :
	struct stLoginRegisterRecord {
		string DateTime;
		string UserName;
		string Password;
		short Permissiom;
	};
private:
	enum enMode {eEmptyMode=0 , eAddNewMode=2 , eUpdatedMode=3};
	enMode _Mode;
	bool _MarkedToDel = false;
	string _UserName;
	string _Password;
	short int _Permission;

	static string _ConvertUserObjectToLineRecord(clsUser User,string Sperator="#//#")
	{
		string Line = "";
		Line += User.FirstName + Sperator;
		Line += User.LastName + Sperator;
		Line += User.Email + Sperator;
		Line += User.Phone + Sperator;
		Line += User._UserName + Sperator;
		Line += clsUtil::EncryptText(User._Password,2) + Sperator;
		Line +=to_string(User._Permission);

		return Line;
	}
	static clsUser _ConvertUserLineRecordToObject(string Line, string Sperator = "#//#")
	{
		vector <string> Slice =clsString::Split_String_ToVectorStrings_ByThing(Line ,Sperator);
		clsUser TempUser(enMode::eUpdatedMode, Slice[4], clsUtil::DecryptText(Slice[5],2), stoi(Slice[6]), Slice[0], Slice[1], Slice[2], Slice[3]);
		return TempUser;
	}

	static vector<clsUser> _LoadUsersDataFromFile()
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);
		vector<clsUser> vUser;
		if (MyFile.is_open())
		{
			string Line;
			
			while (getline(MyFile, Line))
			{
				clsUser TempUser = _ConvertUserLineRecordToObject(Line);
				vUser.push_back(TempUser);
			}
			MyFile.close();
		}
		return vUser;
	}
	static void _SaveUsersDataToFile(vector<clsUser> vUser)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out);
		if (MyFile.is_open())
		{
			for (clsUser& User : vUser)
			{
				if (User._MarkedToDel != true)
				{
					string Line = _ConvertUserObjectToLineRecord(User);
					MyFile << Line << endl;
				}
			}
			MyFile.close();
		}
	}
	
	static void _AddDataLineToFile(string Line)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << Line << endl;

			MyFile.close();
		}

	}


	void _Update()
	{
		vector <clsUser> vUser = _LoadUsersDataFromFile();

		for (clsUser& User : vUser)
		{
			if (User.UserName == _UserName)
			{
				User = *this;
				break;
			}
		}
		_SaveUsersDataToFile(vUser);
	}
	void _AddNew()
	{
		_AddDataLineToFile(_ConvertUserObjectToLineRecord(*this));
	}
	static clsUser _GetEmptyUserObject()
	{
		return clsUser(enMode::eEmptyMode,"","",0,"","","","");
	}
	string _PrepareLoginRecord(string Sperator="#//#")
	{
		string Line = "";
		Line += clsDate::GetSystemDateTimeString() + Sperator;
		Line += UserName + Sperator;
		Line += clsUtil::EncryptText(Password,2) + Sperator;
		Line += to_string(Permission);

		return Line;
	}
	static clsUser::stLoginRegisterRecord _ConvertRegisterLineToRegisterRecord(string line)
	{
		vector <string> Data = clsString::Split_String_ToVectorStrings_ByThing(line, "#//#");
		stLoginRegisterRecord Record;
		Record.DateTime = Data.at(0);
		Record.UserName = Data.at(1);
		Record.Password = clsUtil::DecryptText(Data.at(2),2);
		Record.Permissiom = stoi(Data.at(3));
		return Record;
	}
	static vector<string>  _LoadRegisterLoginListFromFile()
	{
		fstream MyFile;
		vector <string> Registers;

		MyFile.open("LoginRegisters.txt", ios::in);

		if (MyFile.is_open())
		{
			string line;
			while (getline(MyFile, line))
			{
				Registers.push_back(line);
			}
		}
		return Registers;
	}
	
public:
	enum enPermissions
	{
		eAll = -1, permShowClientList = 1, permAddNewClient = 2, permDeleteClient = 4,
		permUpdateClient = 8, permFindClient = 16, permTransactionMenu = 32,
		permManageUsersMenue = 64, permShowLoginRegistersScreen = 128, permCurrencyExchangeMenu = 256

	};

	
	clsUser(enMode Mode, string UserName, string Password, int Permission, string FirstName
		, string LastName, string Email, string Phone)
		:clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permission = Permission;
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::eEmptyMode);
	}

	short GetPermission()
	{
		return _Permission;
	}
	void SetPermission(short Permission)
	{
		_Permission = Permission;
	}
	__declspec(property(get = GetPermission, put = SetPermission))short Permission;

	string GetUserName()
	{
		return _UserName;
	}
	void SetUserName(string UserName)
	{
		_UserName = UserName;
	}
	__declspec(property(get = GetUserName, put = SetUserName))string UserName;

	string GetPassword()
	{
		return _Password;
	}
	void SetPassword(string Password)
	{
		_Password = Password;
	}
	__declspec(property(get = GetPassword, put = SetPassword))string Password;
	

	static clsUser FindUser(string UserName)
	{
		vector <clsUser> vUsers;
		fstream MyFile;

		MyFile.open("Users.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertUserLineRecordToObject(Line);
				if (UserName == User.UserName)
				{
					MyFile.close();
					return User;
				}
				vUsers.push_back(User);
			}
			MyFile.close();
		}
		return _GetEmptyUserObject();
	}
	static clsUser FindUser(string UserName,string Password)
	{
		fstream MyFile;

		MyFile.open("Users.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertUserLineRecordToObject(Line);
				User.Password = User.Password;
				if (UserName == User.UserName &&User.Password ==Password)
				{
					MyFile.close();
					return User;
				}
			}
			MyFile.close();
		}
		return _GetEmptyUserObject();
	}

	static bool IsUserExist(string UserName)
	{
		clsUser User = FindUser(UserName);
		return (!User.IsEmpty());
	}

	enum enSaveResult  { eSaveFaildEmptyOject = 0,eSaveSucceeded=1,eSaveFaildUserExist =2};

	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::eEmptyMode:
		{
			return enSaveResult::eSaveFaildEmptyOject;
		}
		case enMode::eAddNewMode:
		{
			if (IsUserExist(_UserName))
			{
				return enSaveResult::eSaveFaildUserExist;
			}
			else
			{
				_AddNew();
				_Mode = enMode::eUpdatedMode;
				return enSaveResult::eSaveSucceeded;
			}
		}
		case enMode::eUpdatedMode:
		{
			_Update();

			return enSaveResult::eSaveSucceeded;

		}
		}
	}

	bool Delete()
	{
		vector <clsUser> vUser = _LoadUsersDataFromFile();
		bool Deletit = false;

		for (clsUser& User : vUser)
		{
			if (User.UserName == _UserName)
			{
				User._MarkedToDel = true;
				Deletit = true;
				break;

			}
		}

		_SaveUsersDataToFile(vUser);
		*this = _GetEmptyUserObject();

		return Deletit;
	}

	static clsUser GetAddNewUserObject(string UserName)
	{
		return clsUser(enMode::eAddNewMode, UserName, "", 0, "", "", "", "");
	}
	static vector <clsUser> GetUsersList()
	{
		return _LoadUsersDataFromFile();
	}

	bool CheckAccessPermissions(enPermissions PermissionToCheck)
	{
		if (this->Permission == -1)
			return true;

		if (this->Permission & PermissionToCheck == PermissionToCheck)
			return true;
		else
			return false;
	}
	
	void RegisterLogin()
	{
		fstream MyFile;
		string DataLineToAdd = _PrepareLoginRecord();

		MyFile.open("LoginRegisters.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << DataLineToAdd << endl;
			MyFile.close();
		}
	}

	static vector <stLoginRegisterRecord> GetLoginRegisterRecord()
	{
		vector <string> vecLoginRegister = _LoadRegisterLoginListFromFile();
		vector <stLoginRegisterRecord> vecLoginRegisterRecord;
		for (string& LoginRegisterLine : vecLoginRegister)
		{
			vecLoginRegisterRecord.push_back(_ConvertRegisterLineToRegisterRecord(LoginRegisterLine));
		}
		return vecLoginRegisterRecord;
	}
};

