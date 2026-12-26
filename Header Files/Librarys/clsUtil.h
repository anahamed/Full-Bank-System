#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <cmath>
#include "clsDate.h"
using namespace std;


class clsUtil
{
public:
	static void Srand()
	{
		srand((unsigned)time(NULL));
	}

	enum enCharacterType
	{
		SmallLetters = 1, CapitalLetter = 2, DigitNumber = 3, SpecialCharacter = 4, MixChars = 5
	};

	static int RandomNumberInRange(int From, int To)
	{
		int RandNumber = rand() % (To - From + 1) + From;

		return RandNumber;
	}
	static int ReadNumberInRange(string Message, int From, int To)
	{
		int Number;
		do {
			cout << Message << endl;
			cin >> Number;
		} while (Number < From || Number > To);

		return Number;
	}


	static void Print_ArrayElements(int Array[], int& NumberOfElements)
	{
		for (int i = 0; i < NumberOfElements; i++)
		{
			cout << " " << Array[i];
		}
		cout << endl;
	}

	static string EncryptText(string Text, short EncryptionKey = 2)
	{
		for (int i = 0; i <= Text.length(); i++)
		{
			Text[i] = char(int(Text[i]) + EncryptionKey);
		}

		return Text;
	}
	static string DecryptText(string Text, short EncryptionKey = 2)
	{
		for (int i = 0; i <= Text.length(); i++)
		{
			Text[i] = char(int(Text[i]) - EncryptionKey);
		}

		return Text;
	}


	static char GetRandomCharacter(enCharacterType CharacterType)
	{
		if (CharacterType == enCharacterType::MixChars)
		{
			CharacterType = enCharacterType(RandomNumberInRange(1, 3));
		}
		switch (CharacterType)
		{
		case enCharacterType::CapitalLetter:
			return char(RandomNumberInRange(65, 90));
			break;
		case enCharacterType::SmallLetters:
			return char(RandomNumberInRange(97, 122));
			break;
		case enCharacterType::SpecialCharacter:
			return char(RandomNumberInRange(33, 47));
			break;
		default:
			return char(RandomNumberInRange(48, 57));
			break;
		}
	}

	static string Generate_Word(enCharacterType CharacterType, short Length)
	{
		string Word = "";

		for (int i = 1; i <= Length; i++)
		{
			Word += GetRandomCharacter(CharacterType);
		}

		return Word;
	}
	static string Generate_Key(enCharacterType CharacterType, short Length)
	{
		string Key;

		for (int i = 1; i <= Length; i++)
		{
			Key += Generate_Word(CharacterType, 4);
			if (i == Length)
				return Key;
			Key += "-";
		}

	}
	static void Generate_Keys(int Keys_Number, enCharacterType CharacterType)
	{
		cout << endl << endl;
		for (int i = 1; i <= Keys_Number; i++)
		{
			cout << "Key [" << i << "] : " << Generate_Key(CharacterType, 4) << endl;
		}
	}


	static void Swap(int& a, int& b)
	{
		int Temp = a;
		a = b;
		b = Temp;
	}
	static void Swap(double& a, double& b)
	{
		double Temp = a;
		a = b;
		b = Temp;
	}
	static void Swap(float& a, float& b)
	{
		float Temp = a;
		a = b;
		b = Temp;
	}
	static void Swap(char& a, char& b)
	{
		char Temp = a;
		a = b;
		b = Temp;
	}
	static void Swap(string& a, string& b)
	{
		string Temp = a;
		a = b;
		b = Temp;
	}
	static void Swap(bool& a, bool& b)
	{
		bool Temp = a;
		a = b;
		b = Temp;
	}
	static void Swap(clsDate& a, clsDate& b)
	{
		clsDate Temp = a;
		a = b;
		b = Temp;
	}

	static void ShuffleArray(int Array[10000], int ArrsLength)
	{
		int Temp = 0, j = 0;
		for (int i = 0; i < ArrsLength; i++)
		{
			Swap(Array[RandomNumberInRange(0, ArrsLength - 1)], Array[RandomNumberInRange(0, ArrsLength - 1)]);
		}
	}
	static void ShuffleArray(double Array[10000], int ArrsLength)
	{
		int Temp = 0, j = 0;
		for (int i = 0; i < ArrsLength; i++)
		{
			Swap(Array[RandomNumberInRange(0, ArrsLength - 1)], Array[RandomNumberInRange(0, ArrsLength - 1)]);
		}
	}
	static void ShuffleArray(string Array[10000], int ArrsLength)
	{
		int Temp = 0, j = 0;
		for (int i = 0; i < ArrsLength; i++)
		{
			Swap(Array[RandomNumberInRange(0, ArrsLength - 1)], Array[RandomNumberInRange(0, ArrsLength - 1)]);
		}
	}
	static void ShuffleArray(float Array[10000], int ArrsLength)
	{
		int Temp = 0, j = 0;
		for (int i = 0; i < ArrsLength; i++)
		{
			Swap(Array[RandomNumberInRange(0, ArrsLength - 1)], Array[RandomNumberInRange(0, ArrsLength - 1)]);
		}
	}
	static void ShuffleArray(bool Array[10000], int ArrsLength)
	{
		int Temp = 0, j = 0;
		for (int i = 0; i < ArrsLength; i++)
		{
			Swap(Array[RandomNumberInRange(0, ArrsLength - 1)], Array[RandomNumberInRange(0, ArrsLength - 1)]);
		}
	}
	static void ShuffleArray(char Array[10000], int ArrsLength)
	{
		int Temp = 0, j = 0;
		for (int i = 0; i < ArrsLength; i++)
		{
			Swap(Array[RandomNumberInRange(0, ArrsLength - 1)], Array[RandomNumberInRange(0, ArrsLength - 1)]);
		}
	}


	static void FillArray_WithRandomNumbers(int Array[], int NumberOfElements, int From, int To)
	{
		for (int i = 0; i < NumberOfElements; i++)
		{
			Array[i] = RandomNumberInRange(From, To);
		}
	}
	static void FillArray_WithRandomWords(string Array[], int NumberOfElements, enCharacterType CharacterType, short WordLength)
	{
		for (int i = 0; i < NumberOfElements; i++)
		{
			Array[i] = Generate_Word(CharacterType, WordLength);
		}
	}
	static void FillArray_WithRandomKeys(string Array[], int NumberOfElements, enCharacterType CharacterType, short KeyLength)
	{
		for (int i = 0; i < NumberOfElements; i++)
		{
			Array[i] = Generate_Key(CharacterType, KeyLength);
		}
	}

	static void Tabs(short NoOfTabs)
	{
		for (int i = 0; i < NoOfTabs; i++)
		{
			cout << "\t";
		}
	}
	static string NumberToText(int Number)
	{

		if (Number == 0)
		{
			return "";
		}

		if (Number >= 1 && Number <= 19)
		{
			string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven",
		"Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
		  "Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };

			return  arr[Number] + " ";

		}

		if (Number >= 20 && Number <= 99)
		{
			string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
			return  arr[Number / 10] + " " + NumberToText(Number % 10);
		}

		if (Number >= 100 && Number <= 199)
		{
			return  "One Hundred " + NumberToText(Number % 100);
		}

		if (Number >= 200 && Number <= 999)
		{
			return   NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
		}

		if (Number >= 1000 && Number <= 1999)
		{
			return  "One Thousand " + NumberToText(Number % 1000);
		}

		if (Number >= 2000 && Number <= 999999)
		{
			return   NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
		}

		if (Number >= 1000000 && Number <= 1999999)
		{
			return  "One Million " + NumberToText(Number % 1000000);
		}

		if (Number >= 2000000 && Number <= 999999999)
		{
			return   NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
		}

		if (Number >= 1000000000 && Number <= 1999999999)
		{
			return  "One Billion " + NumberToText(Number % 1000000000);
		}
		else
		{
			return   NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
		}


	}
	static string NumberToText(float Number)
	{
		int BeforPoint = (int)Number;
		short AfterPoint = float(Number - (float)BeforPoint) * 1000;
		if (Number > 0.9999)
		{
			string Text = NumberToText(BeforPoint);
			while (AfterPoint % 10 == 0 && AfterPoint != 0)
			{
				AfterPoint /= 10;
			}



			return  (AfterPoint == 0) ? Text : (Text + "Point " + NumberToText(AfterPoint));

		}
		else
		{
			while (AfterPoint % 10 == 0 && AfterPoint != 0)
			{
				AfterPoint /= 10;
			}

			return  "Zero Point " + NumberToText(AfterPoint);
		}

	}
};

