#pragma once
#include<iostream>
#include "clsDate.h"
#include "clsString.h"


using namespace std;

class clsInputValidate
{
private:
	template <typename TN> static string _GetTypeName(TN TypeName)
	{
		if constexpr (is_same_v<TN, int>)return "Int";
		else if constexpr (is_same_v<TN, double>)return "Double";
		else if constexpr (is_same_v<TN, float>)return "Float";
		else if constexpr (is_same_v<TN, short>)return "Short";
		else if constexpr (is_same_v<TN, bool>)return "Boolean";
		else if constexpr (is_same_v<TN, char>)return "Char";
		else return "String";
	}
public:
	template<typename TN> static bool IsNumberBetween(TN Number, TN From, TN To)
	{
		return ((Number >= From) && (Number <= To));
	}
	
	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
	{
		if (clsDate::IsDate1AfterDate2(From, To))
		{
			clsDate::SwapDates(From, To);
		}
		return  
			(
			(clsDate::IsDate1AfterDate2(Date,From) ||clsDate::IsDate1I_sSameTo_Date2(Date,From))
				&&
			(clsDate::IsDate1BeforeThanDate2(Date,To)||clsDate::IsDate1I_sSameTo_Date2(Date,To))
			);
	}

	static bool IsValideDate(clsDate Date)
	{
		return clsDate::Is_ValidDate(Date);
	}


	template <typename TN> static TN ReadNumber(string ErrorMessage = "", string ReadMessage = "")
	{
		if (ReadMessage != "")
		{
			cout << ReadMessage;
		}
		TN Number;

		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			if (ErrorMessage == "")
				ErrorMessage = "\n\tPlease Enter Valid " + _GetTypeName(Number) + " \t:";
			cout << ErrorMessage;
		}

		return Number;
	}
	static string ReadString(string ReadMessage = "")
	{
		if (ReadMessage != "")
		{
			cout << ReadMessage;
		}
		string MyString;
		getline(cin >> ws, MyString);
		return MyString;
	}
	static char ReadChar(string ReadMessage = "")
	{
		if (ReadMessage != "")
		{
			cout << ReadMessage;
		}
		char MyChar;
		(cin >> MyChar);
		cin.ignore();
		return MyChar;
	}

	template <typename TN> static TN ReadNumberBetween(TN From, TN To, string ErrorSpaceMessage = "", string ErrorMessage = ""
		, string ReadMessage = "")
	{



		if (ReadMessage != "")
		{
			cout << ReadMessage;
		}
		TN X = ReadNumber<TN>(ErrorMessage);

		while (!IsNumberBetween<TN>(X, From, To))
		{
			if (ErrorMessage == "")
				ErrorMessage = "\n\tPlease Enter Valid " + _GetTypeName(X) + " \t:";

			if (ErrorSpaceMessage == "")
				ErrorSpaceMessage = "\n\tPlease Enter Number In Range (" + to_string(From) + "-" + to_string(To) + "):\t";

			cout << ErrorSpaceMessage;
			X = ReadNumber<TN>(ErrorMessage);
		}
		return X;
	}
};

