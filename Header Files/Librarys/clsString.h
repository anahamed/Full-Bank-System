#pragma once
#include <iostream>
#include <vector>
#include <string>

using namespace std;

enum enWhatToCountInString
{
	All = 0, All_Letters = 1, Capitla_Letter = 2, SmallLetter = 3,
	Special_Character = 4, Numbers = 5
};

class clsString
{
private:
	string _Value;
	static bool Is_Vowel_Letter(char MyChar)
	{
		MyChar = toupper(MyChar);
		return (MyChar == 'A' || MyChar == 'E' || MyChar == 'I' || MyChar == 'O' || MyChar == 'U');
	}
	static char MyChar_InvertCase(char MyChar)
	{
		if (isupper(MyChar))
		{
			return (char)tolower(MyChar);
		}
		else if (islower(MyChar))
		{
			return (char)toupper(MyChar);
		}

		return MyChar;
	}

public:
	clsString()
	{
		_Value = "";
	}
	clsString(string Value)
	{
		_Value = Value;
	}

	void SetValue(string Value)
	{
		_Value = Value;
	}
	string GetValue()
	{
		return _Value;
	}
	__declspec(property(get =GetValue ,put =SetValue))string Value;


	//Static Method To Calling Without Making Objects
	static string String_ToUpper(string Text)
	{
		for (short i = 0; i < Text.length(); i++)
		{

			Text[i] = (char)toupper(Text[i]);
		}

		return Text;
	}
	static string String_ToLower(string Text)
	{
		for (short i = 0; i < Text.length(); i++)
		{
			Text[i] = (char)tolower(Text[i]);
		}

		return Text;
	}
	static string Invert_StringLetters(string Text)
	{
		for (short i = 0; i < Text.length(); i++)
		{
			Text[i] = (char)MyChar_InvertCase(Text[i]);
		}

		return Text;
	}

	static short Count_CapitalLetter(string MyString)
	{
		short Count = 0;
		for (int i = 0; i < MyString.length(); i++)
		{
			if (isupper(MyString[i]))
				Count++;
		}
		return Count;
	}
	static short Count_SmallLetter(string MyString)
	{
		short Count = 0;
		for (int i = 0; i < MyString.length(); i++)
		{
			if (islower(MyString[i]))
				Count++;
		}
		return Count;
	}
	static short Count_Punc(string MyString)
	{
		short Count = 0;
		for (int i = 0; i < MyString.length(); i++)
		{
			if (ispunct(MyString[i]))
				Count++;
		}
		return Count;
	}
	static short Count_Numbers(string MyString)
	{
		short Count = 0;
		for (int i = 0; i < MyString.length(); i++)
		{
			if (isdigit(MyString[i]))
				Count++;
		}
		return Count;
	}

	static short Count_ThingInString(string MyString, enWhatToCountInString What_ShouldCount = enWhatToCountInString::All)
	{
		short Counter = 0;

		if (What_ShouldCount == enWhatToCountInString::All)
		{
			return MyString.length();
		}

		for (int i = 0; i < MyString.length(); i++)
		{
			if (isupper(MyString[i]) && (What_ShouldCount == enWhatToCountInString::All || What_ShouldCount == enWhatToCountInString::All_Letters || What_ShouldCount == enWhatToCountInString::Capitla_Letter))
			{
				Counter++;
			}
			else if (islower(MyString[i]) && (What_ShouldCount == enWhatToCountInString::All || What_ShouldCount == enWhatToCountInString::All_Letters || What_ShouldCount == enWhatToCountInString::SmallLetter))
			{
				Counter++;
			}
			else if (ispunct(MyString[i]) && (What_ShouldCount == enWhatToCountInString::All || What_ShouldCount == enWhatToCountInString::Special_Character))
			{
				Counter++;
			}
			else if (isdigit(MyString[i]) && (What_ShouldCount == enWhatToCountInString::All || What_ShouldCount == enWhatToCountInString::Numbers))
			{
				Counter++;
			}

		}

		return Counter;
	}
	static short Count_CharacterInString(string Text, char CharacterToCount)
	{
		short Counter = 0;
		for (short i = 0; i < Text.length(); i++)
		{
			if (Text[i] == CharacterToCount)
				++Counter;
		}

		return Counter;
	}
	static short Count_LetterInString_InCases(string Text, char CharacterToCount, bool MatchCase = true)
	{
		short Counter = 0;
		for (short i = 0; i < Text.length(); i++)
		{
			if (MatchCase)
			{
				if (Text[i] == CharacterToCount)
					++Counter;
			}
			else
			{
				if (isupper(Text[i]) || islower(Text[i]))
				{
					if (tolower(Text[i]) == tolower(CharacterToCount))
						++Counter;
				}
			}
		}

		return Counter;
	}

	static short Count_Vowel_InString(string MyString)
	{
		short Counter = 0;

		for (int i = 0; i < MyString.length(); i++)
		{
			if (Is_Vowel_Letter(MyString[i]))
				Counter++;
		}

		return Counter;
	}
	static void Print_Vowels_InString(string MyString)
	{

		for (int i = 0; i < MyString.length(); i++)
		{
			if (Is_Vowel_Letter(MyString[i]))
				cout << MyString[i] << "\t";
		}
		cout << endl;
	}

	static void Print_EachWord_InLine(string MyString)
	{
		cout << "\n\nYour String Words Are:\n\n";

		bool IsFirstLetter = true;

		for (int i = 0; i < MyString.length(); i++)
		{
			if (IsFirstLetter && MyString[i] != ' ')
			{
				cout << endl;
			}

			if (MyString[i] != ' ')
				cout << MyString[i];

			IsFirstLetter = ((MyString[i] == ' ') ? true : false);
		}

		cout << endl << endl;
	}
	static short Count_WordsInString(string MyString)
	{
		short Counter = 0;

		string Delim = " ";
		short Pos;
		string Word = "";

		while ((Pos = MyString.find(Delim)) != std::string::npos)
		{
			Word = MyString.substr(0, Pos);

			if (Word != "")
			{
				++Counter;
			}

			MyString.erase(0, Pos + Delim.length());
		}

		if (MyString != "")
			++Counter;

		return Counter;
	}
	static vector <string> Split_String_ToVectorStrings_ByThing(string MyString, string Delim)
	{

		vector <string> StringVector;
		short Pos;
		string Word = "";

		while ((Pos = MyString.find(Delim)) != std::string::npos)
		{
			Word = MyString.substr(0, Pos);

			if (Word != "")
			{
				StringVector.push_back(Word);
			}

			MyString.erase(0, Pos + Delim.length());
		}

		if (MyString != "")
			StringVector.push_back(MyString);

		return StringVector;
	}

	static string Trim_Right(string MyString)
	{
		for (short i = MyString.length() - 1; i >= 0; i--)
		{
			if (MyString[i] != ' ')
			{
				return MyString.substr(0, i + 1);
			}
		}

		return "";
	}
	static string Trim_Left(string MyString)
	{

		for (short i = 0; i < MyString.length(); i++)
		{
			if (MyString[i] != ' ')
			{
				return MyString.substr(i, MyString.length() - 1);
			}
		}

		return "";
	}
	static string Trim(string MyString)
	{

		return Trim_Left(Trim_Right(MyString));
	}

	static string Join_String_FromVectorStrings_ByThing(vector <string> StringVector, string Delim)
	{

		string MyString = "";
		string Word = "";

		for (string& Word : StringVector)
		{
			MyString += Word + Delim;
		}

		return MyString.substr(0, MyString.length() - Delim.length());
	}
	static string ReversString_InDelim(string MyString, string Delim)
	{

		vector <string> StringVector = Split_String_ToVectorStrings_ByThing(MyString, " ");

		MyString = "";

		vector <string>::iterator MyIterator = StringVector.end();

		while (MyIterator != StringVector.begin())
		{
			--MyIterator;
			MyString += *MyIterator + Delim;
		}

		return MyString.substr(0, MyString.length() - Delim.length());
	}

	static string ReplaceMatcheCase(string OriginalString, string ToPut, string ToReplace)
	{
		short Pos;

		while ((Pos = OriginalString.find(ToReplace)) != std::string::npos)
		{
			OriginalString = OriginalString.substr(0, Pos) + ToPut + OriginalString.substr(Pos + ToReplace.length(), OriginalString.length() - 1);
		}

		return OriginalString;
	}
	static string Replace_DoNot_MatchCase(string OriginalString, string ToPut, string ToReplace)
	{

		string UpperMyOriginal = String_ToUpper(OriginalString);

		short Pos = UpperMyOriginal.find(String_ToUpper(ToReplace));

		while (Pos != std::string::npos)
		{

			OriginalString = OriginalString.substr(0, Pos) + ToPut + OriginalString.substr(Pos + ToReplace.length(), OriginalString.length() - 1);

			UpperMyOriginal = UpperMyOriginal.substr(0, Pos) + ToPut.substr(0, ToPut.length() - 1) + "m" + UpperMyOriginal.substr(Pos + ToReplace.length(), UpperMyOriginal.length() - 1);

			Pos = UpperMyOriginal.find(String_ToUpper(ToReplace));
		}

		return OriginalString;
	}
	static string ReplaceWord_Do_OrNot_MatchCase(string OriginalString, string ToPut, string ToReplace, bool Match = true)
	{
		if (Match)
			return ReplaceMatcheCase(OriginalString, ToPut, ToReplace);
		else
			return Replace_DoNot_MatchCase(OriginalString, ToPut, ToReplace);
	}

	static 	string ReadString(string Message ="Please ENter Text\n")
	{
		string String;
		cout << Message;
		getline(cin, String);

		return String;
	}

	//Non Static For Quick Calling

	void String_ToUpper()
	{
		_Value = String_ToUpper(_Value);
	}
	void String_ToLower()
	{
		_Value = String_ToLower(_Value);
	}
	void Invert_StringLetters()
	{
		_Value = Invert_StringLetters(_Value);
	}

	short Count_CapitalLetter()
	{
		return Count_CapitalLetter(_Value);
	}
	short Count_SmallLetter()
	{
		return Count_SmallLetter(_Value);
	}
	short Count_Punc()
	{
		return Count_Punc(_Value);
	}
	short Count_Numbers()
	{
		return Count_Numbers(_Value);
	}

	short Count_ThingInString(enWhatToCountInString What_ShouldCount = enWhatToCountInString::All)
	{
		return Count_ThingInString(_Value , What_ShouldCount);
	}
	short Count_CharacterInString(char CharacterToCount)
	{
		return  Count_CharacterInString(_Value, CharacterToCount);
	}
	short Count_LetterInString_InCases(char CharacterToCount, bool MatchCase = true)
	{
		return  Count_LetterInString_InCases(_Value, CharacterToCount, MatchCase);
	}

	short Count_Vowel_InString()
	{
		return Count_Vowel_InString(_Value);
	}
	void Print_Vowels_InString()
	{
		Print_Vowels_InString(_Value);
	}

	void Print_EachWord_InLine()
	{
		return Print_EachWord_InLine(_Value);
	}
	short Count_WordsInString()
	{
		return Count_WordsInString(_Value);
	}
	vector <string> Split_String_ToVectorStrings_ByThing(string Delim)
	{
		return Split_String_ToVectorStrings_ByThing(_Value, Delim);
	}

	void Trim_Right()
	{
		_Value = Trim_Right(_Value);
	}
	void Trim_Left()
	{
		_Value = Trim_Left(_Value);
	}
	void Trim()
	{
		_Value = Trim(_Value);
	}

	void ReversString_InDelim(string Delim)
	{
		_Value= ReversString_InDelim(_Value, Delim);
	}

	void ReplaceMatcheCase(string ToPut, string ToReplace)
	{
		_Value = ReplaceMatcheCase(_Value, ToPut, ToReplace);
	}
	void Replace_DoNot_MatchCase(string ToPut, string ToReplace)
	{
		_Value = Replace_DoNot_MatchCase(_Value, ToPut, ToReplace);
	}
	void ReplaceWord_Do_OrNot_MatchCase(string ToPut, string ToReplace, bool Match = true)
	{
		_Value = ReplaceWord_Do_OrNot_MatchCase(_Value, ToPut, ToReplace, Match);
	}

	void ReadMyString(string Message="Please ENter Text\n")
	{
		_Value = ReadString(Message);
	}

};

