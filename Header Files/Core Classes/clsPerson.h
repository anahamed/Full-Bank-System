#pragma once
#include <iostream>
#include <string>
using namespace std;

class clsPerson
{
private:
	string _FirstName;
	string _LastName;
	string _Email;
	string _Phone;

public:
	clsPerson(string FirstName, string LastName, string Email, string Phone)
	{
		_FirstName = FirstName;
		_LastName = LastName;
		_Email = Email;
		_Phone = Phone;
	}

	string GetFirstName()
	{
		return _FirstName;
	}
	void Set_FirstName(string Value)
	{
		_FirstName = Value;
	}
	__declspec(property(get = GetFirstName, put = Set_FirstName))string FirstName;


	string GetLastName()
	{
		return _LastName;
	}
	void Set_LastName(string Value)
	{
		_LastName = Value;
	}
	__declspec(property(get = GetLastName, put = Set_LastName))string LastName;


	string GetEmail()
	{
		return _Email;
	}
	void Set_Email(string Value)
	{
		_Email = Value;
	}
	__declspec(property(get = GetEmail, put = Set_Email))string Email;

	string GetPhone()
	{
		return _Phone;
	}
	void Set_Phone(string Value)
	{
		_Phone = Value;
	}
	__declspec(property(get = GetPhone, put = Set_Phone))string Phone;

	string FullName()
	{
		return _FirstName + " " + _LastName;
	}
};

