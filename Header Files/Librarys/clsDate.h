#pragma warning(disable :4996)
#pragma once
#include <iostream>
#include <iomanip> 
#include <vector>
#include <string>

using namespace std;

class clsDate 
{
	short int _Year=1900;
	short int _Day=1;
	short int _Month=1;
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
	static string String_ToUpper(string Text)
	{
		for (short i = 0; i < Text.length(); i++)
		{

			Text[i] = (char)toupper(Text[i]);
		}

		return Text;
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
	static int IntInRange(int From, int To, string Message)
	{
		int Number;
		do
		{
			cout << Message;
			cin >> Number;
		} while (Number <From || Number > To);
		return Number;

	}
	static int INT(string Message)
	{
		int Number;
		cout << Message;
		cin >> Number;
		return Number;
	}
public:
	clsDate()
	{
		time_t TimeNow = time(0);

		tm* TimeNow1 = localtime(&TimeNow);

		_Year = TimeNow1->tm_year + 1900;
		_Month = TimeNow1->tm_mon + 1;
		_Day = TimeNow1->tm_mday;
	}
	clsDate(short Year,short Days)
	{

		_Year = Year;
		while (true)
		{
			if (Days > NumberOfDaysInMonth(Year, _Month))
			{
				Days -= NumberOfDaysInMonth(Year, _Month);
				++_Month;
			}
			else
			{
				_Day = Days;
				break;
			}
		}
	}
	clsDate(short Year,short Month,short Day)
	{
		_Day = Day;
		_Month = Month;
		_Year = Year;
	}
	clsDate(string Date)
	{
		*this = ConvertStringToDate(Date);
	}
	static string GetSystemDateTimeString()
	{
		//system datetime string
		time_t t = time(0);
		tm* now = localtime(&t);

		short Day, Month, Year, Hour, Minute, Second;

		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;
		Hour = now->tm_hour;
		Minute = now->tm_min;
		Second = now->tm_sec;

		return (to_string(Day) + "/" + to_string(Month) + "/"
			+ to_string(Year) + " - "
			+ to_string(Hour) + ":" + to_string(Minute)
			+ ":" + to_string(Second));

	}

	short GetYear()
	{
		return _Year;
	}
	void SetYear(short Value)
	{
		_Year = Value;
	}
	__declspec(property(get = GetYear, put = SetYear)) short Year;

	short GetMonth()
	{
		return _Month;
	}
	void SetMonth(short Value)
	{
		_Month = Value;
	}
	__declspec(property(get = GetMonth, put = SetMonth)) short Month;

	short GetDay()
	{
		return _Day;
	}
	void SetDay(short Value)
	{
		_Day = Value;
	}
	__declspec(property(get = GetDay, put = SetDay)) short Day;

	enum ENDateCompare { Before = -1, Equal = 0, After = 1 };


	
	// --------------------------------------------------------------------------------------------------

	static bool IsLeapYear(short Year)
	{
		return((Year % 400 == 0) || ((Year % 4 == 0) && (Year % 100 != 0)));
	}
	bool IsLeapYear()
	{
		return(IsLeapYear(_Year));
	}

	static short NumberOfDaysInMonth(short Year, short Month)
	{
		int DaysInMonth[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

		return ((Month == 2) ? ((IsLeapYear(Year)) ? 29 : 28) : DaysInMonth[Month - 1]);
	}
	short NumberOfDaysInMonth()
	{
		return NumberOfDaysInMonth(_Year, _Month);
	}

	static short NoOfDaysFrom_YearBegaining(clsDate Date)
	{
		short DaysCounter = 0;
		for (int i = 1; i < Date.Month; i++)
		{
			DaysCounter += NumberOfDaysInMonth(Date.Year, i);
		}
		DaysCounter += Date.Day;
		return DaysCounter;
	}
	short NoOfDaysFrom_YearBegaining()
	{
		return NoOfDaysFrom_YearBegaining(*this);
	}

	static short NumberOfDaysInYear(short Year)
	{
		if (IsLeapYear(Year)) return 366;
		else return 365;
	}
	short NumberOfDaysInYear()
	{
		return NumberOfDaysInYear(_Year);
	}

	static string GetMonthName_ByItsOrder(short Month)
	{
		string MonthNames[13] = { "", "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };
		return MonthNames[Month];
	}
	string GetMonthName_ByItsOrder()
	{
		return GetMonthName_ByItsOrder(_Month);
	}

	static short GetDayIND(short Day, short Month, short Year)
	{
		short a = (14 - Month) / 12;
		short y = Year - a;
		short m = Month + 12 * a - 2;

		return ((Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7);


	}
	static short GetDayIND(clsDate Date)
	{

		return GetDayIND(Date.Day, Date.Month, Date.Year);

	}
	short GetDayIND()
	{
		return GetDayIND(_Day, _Month, _Year);
	}



	static string GetDayName_ByDayIND(short DayIND)
	{
		string DayNames[7] = { "Sun","Mon","Tue","Wen","The","Fri","Sat" };
		return DayNames[DayIND];
	}
	string GetDayName_ByDayIND()
	{
		return GetDayName_ByDayIND(GetDayIND());
	}

	static string GetDateInfo(clsDate Date, bool WithDayName = false)
	{
		if (!WithDayName)
		{
			string S = to_string(Date.Day) + "/";
			S += to_string(Date.Month) + "/";
			S += to_string(Date.Year);
			return S;
		}
		else
		{
			string S = GetDayName_ByDayIND(GetDayIND(Date)) + " , ";
			S += to_string(Date.Day) + "/";
			S += to_string(Date.Month) + "/";
			S += to_string(Date.Year);
			return S;
		}
	}
	string GetDateInfo(bool WithDayName = false)
	{
		return(GetDateInfo(WithDayName));
	}

	static void PrintMonthCalander(short Year, short Month)
	{

		short NoOfDaysInMonth = NumberOfDaysInMonth(Year, Month);
		short DayINDInWeek = GetDayIND(1, Month, Year);

		cout << "\n_______________" << GetMonthName_ByItsOrder(Month) << "_______________\n";

		cout << "\nSun  Mon  Tue  Wen  Thu  Fri  Sat" << endl;

		for (int i = 0; i < DayINDInWeek; i++)
		{
			if (i == 0)
				cout << setw(3) << "";
			else
				cout << setw(5) << "";

		}

		for (int i = 1; i <= NoOfDaysInMonth; i++)
		{
			if (DayINDInWeek == 0)
				cout << setw(3) << i;
			else
				cout << setw(5) << i;

			if (++DayINDInWeek == 7)
			{
				cout << endl;
				DayINDInWeek = 0;
			}
		}


		cout << "\n_________________________________\n";

	}
	void PrintMonthCalander()
	{
		return PrintMonthCalander(_Year, _Month);
	}

	static void PrintYearCalander(short Year)
	{

		cout << "\n_________________________________\n";
		cout << "\n     Calander - " << Year;
		cout << "\n_________________________________\n";

		for (int i = 1; i <= 12; i++)
			PrintMonthCalander(Year, i);



	}
	void PrintYearCalander()
	{
		return PrintYearCalander(_Year);
	}

	// --------------------------------------------------------------------------------------------------

	static clsDate ReadFullDate()
	{
		clsDate MyDate(1,1,1);

		MyDate.Year = INT("Please Enter Year?\t");
		MyDate.Month = IntInRange(1, 12, "Please Enter Month?\t");
		MyDate.Day = IntInRange(1, NumberOfDaysInMonth(MyDate.Year, MyDate.Month), "Please Enter Day?\t");


		return MyDate;
	}


	static clsDate GetDateByYearandDays(short Year, short Days)
	{
		clsDate MyDate;

		MyDate.Year = Year;
		while (true)
		{
			if (Days > NumberOfDaysInMonth(Year, MyDate.Month))
			{
				Days -= NumberOfDaysInMonth(Year, MyDate.Month);
				++MyDate.Month;
			}
			else
			{
				MyDate.Day = Days;
				break;
			}
		}
		return MyDate;
	}
     void GetDateByYearandDays()
	{
		*this = GetDateByYearandDays(_Year,_Day);
	}
	// --------------------------------------------------------------------------------------------------


	static bool IsLastDayInMonth(clsDate Date)
	{
		return (Date.Day == NumberOfDaysInMonth(Date.Month,
			Date.Year));
	}
	bool IsLastDayInMonth()
	{
		return IsLastDayInMonth(*this);
	}

	static bool IsLastMonthInYear(short Month)
	{
		return (Month == 12);
	}
	bool IsLastMonthInYear()
	{
		return IsLastMonthInYear(_Month);
	}

	static bool IsDate1I_sSameTo_Date2(clsDate D1, clsDate D2)
	{
		/*if ((D1.Year == D2.Year) &&(D1.Month ==D2.Month ) &&(D1.Day ==D2.Day) )return true;
		else return false
		*/
		return (((D1.Year == D2.Year) && (D1.Month == D2.Month) && (D1.Day == D2.Day)) ? true : false);
	}
	bool IsDate1I_sSameTo_Date2(clsDate Date)
	{
		return IsDate1I_sSameTo_Date2(*this, Date);
	}

	static bool IsDate1BeforeThanDate2(clsDate D1, clsDate D2)
	{
		return ((D1.Year < D2.Year) ? true : ((D1.Year == D2.Year) ? ((D1.Month < D2.Month) ? true : ((D1.Month == D2.Month) ? (D1.Day < D2.Day) : false)) : false));
	}
	bool IsDate1BeforeThanDate2(clsDate Date)
	{
		return IsDate1BeforeThanDate2(*this, Date);
	}

	static bool IsDate1AfterDate2(clsDate D1, clsDate D2)
	{
		//return !IsDate1BeforeThanDate2();
		//return (D1.Year > D2.Year) ? true : ((D1.Year == D2.Year) ? ((D1.Month > D2.Month) ? true : ((D1.Month == D2.Month) ? (D1.Day > D2.Day) : false)) : false);
		/*if (IsDate1I_sSameTo_Date2(D1, D2))
			return false;
		else return !IsDate1BeforeThanDate2(D1,D2)*/

		return (!(IsDate1BeforeThanDate2(D1, D2)) && !(IsDate1I_sSameTo_Date2(D1, D2)));
	}
	bool IsDate1AfterDate2(clsDate Date)
	{
		return IsDate1AfterDate2(*this, Date);
	}

	static ENDateCompare CompareDates(clsDate D1, clsDate D2)
	{
		return ((IsDate1BeforeThanDate2(D1, D2)) ? ENDateCompare::Before : (IsDate1I_sSameTo_Date2(D1, D2) ? ENDateCompare::Equal : ENDateCompare::After));
	}
	ENDateCompare CompareDates(clsDate Date)
	{
		return CompareDates(*this, Date);
	}


	// --------------------------------------------------------------------------------------------------

	static void SwapDates(clsDate& Date1, clsDate& Date2)
	{
		clsDate Temp;
		Temp = Date1;
		Date1 = Date2;
		Date2 = Temp;
	}
	void SwapDates(clsDate& Date)
	{
		SwapDates(*this, Date);
	}

	static int CalaculateDiffreenceInDaysBy2Dates(clsDate Date1, clsDate Date2, bool IncludeEndDay = false)
	{
		if (IsDate1I_sSameTo_Date2(Date1, Date2)) return 0;

		short Days = 0;
		short SwapFlag = 1;

		if (!IsDate1BeforeThanDate2(Date1, Date2))
		{
			SwapDates(Date1, Date2);
			SwapFlag = -1;
		}

		while (IsDate1BeforeThanDate2(Date1, Date2))
		{
			Days++;
			Date1 = IncreaseDateByOneDay(Date1);
		}

		return SwapFlag * (IncludeEndDay ? ++Days : Days);

	}
	int CalaculateDiffreenceInDaysBy2Dates(clsDate Date2, bool IncludeEndDay = false)
	{
		return  CalaculateDiffreenceInDaysBy2Dates(*this, Date2, IncludeEndDay);
	}

	static clsDate GetSystemDate()
	{

		clsDate TodayDayDate(1,1,1);
		time_t TimeNow = time(0);

		tm* TimeNow1 = localtime(&TimeNow);

		TodayDayDate.Year = TimeNow1->tm_year + 1900;
		TodayDayDate.Month = TimeNow1->tm_mon + 1;
		TodayDayDate.Day = TimeNow1->tm_mday;

		return TodayDayDate;
	}

	static string GetStringSystemDate()
	{
		return ConvertDateToString(GetSystemDate());
	}

	static int CalculateAgeInDays(clsDate BirthDay, clsDate TimeNow, bool IncludeEndDay = false)
	{
		int Days = 0;
		while (IsDate1BeforeThanDate2(BirthDay, TimeNow))
		{
			Days++;
			BirthDay = IncreaseDateByOneDay(BirthDay);
		}
		return IncludeEndDay ? ++Days : Days;
	}
	int CalculateAgeInDays( bool IncludeEndDay = false)
	{
		return  CalculateAgeInDays(*this, GetSystemDate(), IncludeEndDay);
	}

	// --------------------------------------------------------------------------------------------------
	static clsDate IncreaseDateByOneDay(clsDate Date)
	{
		Date.Day = (Date.Day == NumberOfDaysInMonth(Date.Year, Date.Month)) ? 1 : Date.Day + 1;
		if (Date.Day == 1)
		{
			Date.Month = (Date.Month == 12) ? 1 : Date.Month + 1;
			if (Date.Month == 1) ++Date.Year;
		}
		return Date;
	}
	void IncreaseDateByOneDay()
	{
		 *this =IncreaseDateByOneDay(*this);
	}

	static clsDate IncreaseDateByXDays(clsDate & Date, short NumberOfDays)
	{
		for (int i = 0; i < NumberOfDays; i++)
		{
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;
	}
	void IncreaseDateByXDays(short NumberOfDays)
	{
		IncreaseDateByXDays(*this,NumberOfDays);
	}

	static clsDate IncreaseDateByOneWeek(clsDate &Date)
	{
		return IncreaseDateByXDays(Date, 7);
	}
	void IncreaseDateByOneWeek()
	{
		IncreaseDateByOneWeek(*this);
	}

	static clsDate IncreaseDateByXWeeks(clsDate &Date, short NumberOfWeeks)
	{
		for (int i = 0; i < NumberOfWeeks; i++)
		{
			Date = IncreaseDateByOneWeek(Date);
		}
		return Date;
	}
	void IncreaseDateByXWeeks(short NumberOfWeeks)
	{
		 IncreaseDateByXWeeks(*this, NumberOfWeeks);
	}

	static clsDate IncreaseDateByOneMonth(clsDate& Date)
	{
		if (Date.Month != 12)		Date.Month++;
		else
		{
			Date.Month = 1;
			Date.Year++;
		}
		if (Date.Day > NumberOfDaysInMonth(Date.Year, Date.Month))
		{
			Date.Day = NumberOfDaysInMonth(Date.Year, Date.Month);
		}

		return Date;
	}
	void IncreaseDateByOneMonth()
	{
		 IncreaseDateByOneMonth(*this);
	}

	static clsDate IncreaseDateByXMonths(clsDate &Date, short NumberOfMonths)
	{
		for (short i = 0; i < NumberOfMonths; i++)
		{
			Date = IncreaseDateByOneMonth(Date);
		}
		return Date;
	}
	void IncreaseDateByXMonths(short NumberOfMonths)
	{
		 IncreaseDateByXMonths(*this, NumberOfMonths);
	}

	static clsDate IncreaseDateByOneYear(clsDate & Date)
	{
		Date.Year++;
		return Date;
	}
	void IncreaseDateByOneYear()
	{
		 IncreaseDateByOneYear(*this);
	}

	static clsDate IncreaseDateByXYears(clsDate & Date, short NumberOfYears)
	{
		for (int i = 0; i < NumberOfYears; i++)
		{
			Date = IncreaseDateByOneYear(Date);
		}
		return Date;
	}
	void IncreaseDateByXYears(short NumberOfYears)
	{
		 IncreaseDateByXMonths(*this, NumberOfYears);
	}

	static clsDate IncreaseDateByXYearsFaster(clsDate & Date, short NumberOfYears)
	{
		Date.Year += NumberOfYears;
		return Date;
	}
	void IncreaseDateByXYearsFaster(short NumberOfYears)
	{
		IncreaseDateByXYearsFaster(*this, NumberOfYears);
	}

	static clsDate IncreaseDateByOneDecade(clsDate &Date)
	{
		return IncreaseDateByXYearsFaster(Date, 10);
	}
	void IncreaseDateByOneDecade()
	{
		IncreaseDateByOneDecade(*this);
	}

	static clsDate IncreaseDateByXDecades(clsDate &Date, short NumberOfDecades)
	{
		for (short i = 0; i < NumberOfDecades; i++)
			Date = IncreaseDateByOneDecade(Date);
		return Date;
	}
	void IncreaseDateByXDecades(short NumberOfDecades)
	{
		IncreaseDateByXDecades(*this, NumberOfDecades);
	}

	static clsDate IncreaseDateByXDecadesFaster(clsDate &Date, short NumberOfDecades)
	{
		Date.Year += (10 * NumberOfDecades);
		return Date;
	}
	void IncreaseDateByXDecadesFaster(short NumberOfDecades)
	{
		IncreaseDateByXDecadesFaster(*this, NumberOfDecades);
	}

	static clsDate IncreaseDateByOneCentury(clsDate &Date)
	{
		Date.Year += 100;
		return Date;
	}
	void IncreaseDateByOneCentury()
	{
		 IncreaseDateByOneCentury(*this);
	}

	static clsDate IncreaseDateByOneMillennium(clsDate &Date)
	{
		Date.Year += 1000;
		return Date;
	}
	void IncreaseDateByOneMillennium()
	{
		 IncreaseDateByOneMillennium(*this);
	}


	// --------------------------------------------------------------------------------------------------
	static clsDate DecreaseDateByOneDay(clsDate & Date)
	{
		if (Date.Day == 1)
		{
			if (Date.Month == 1)
			{

				Date.Year--;
				Date.Month = 12;
				Date.Day = 31;
			}
			else
			{
				Date.Month--;
				Date.Day = NumberOfDaysInMonth(Date.Year, Date.Month);
			}
		}
		else Date.Day--;

		return Date;
	}
	void DecreaseDateByOneDay()
	{
		DecreaseDateByOneDay(*this);
	}

	static clsDate DecreaseDateByXDays(clsDate& Date, short NumberOfDays)
	{
		for (int i = 0; i < NumberOfDays; i++)
		{
			Date = DecreaseDateByOneDay(Date);
		}
		return Date;
	}
	void DecreaseDateByXDays(short NumberOfDays)
	{
		DecreaseDateByXDays(*this, NumberOfDays);
	}

	static clsDate DecreaseDateByOneWeek(clsDate& Date)
	{
		return DecreaseDateByXDays(Date, 7);
	}
	void DecreaseDateByOneWeek()
	{
		DecreaseDateByOneWeek(*this);
	}

	static clsDate DecreaseDateByXWeeks(clsDate& Date, short NumberOfWeeks)
	{
		for (int i = 0; i < NumberOfWeeks; i++)
		{
			Date = DecreaseDateByOneWeek(Date);
		}
		return Date;
	}
	void DecreaseDateByXWeeks(short NumberOfWeeks)
	{
		DecreaseDateByXWeeks(*this, NumberOfWeeks);
	}

	static clsDate DecreaseDateByOneMonth(clsDate& Date)
	{
		if (Date.Month != 1)		Date.Month--;
		else
		{
			Date.Month = 12;
			Date.Year--;
		}
		if (Date.Day > NumberOfDaysInMonth(Date.Year, Date.Month))
		{
			Date.Day = NumberOfDaysInMonth(Date.Year, Date.Month);
		}

		return Date;
	}
	void DecreaseDateByOneMonth()
	{
		DecreaseDateByOneMonth(*this);
	}

	static clsDate DecreaseDateByXMonths(clsDate& Date, short NumberOfMonths)
	{
		for (short i = 0; i < NumberOfMonths; i++)
		{
			Date = DecreaseDateByOneMonth(Date);
		}
		return Date;
	}
	void DecreaseDateByXMonths(short NumberOfMonths)
	{
		DecreaseDateByXMonths(*this, NumberOfMonths);
	}

	static clsDate DecreaseDateByOneYear(clsDate& Date)
	{
		Date.Year--;
		return Date;
	}
	void DecreaseDateByOneYear()
	{
		DecreaseDateByOneYear(*this);
	}

	static clsDate DecreaseDateByXYears(clsDate& Date, short NumberOfYears)
	{
		for (int i = 0; i < NumberOfYears; i++)
		{
			Date = DecreaseDateByOneYear(Date);
		}
		return Date;
	}
	void DecreaseDateByXYears(short NumberOfYears)
	{
		DecreaseDateByXYears(*this, NumberOfYears);
	}

	static clsDate DecreaseDateByXYearsFaster(clsDate& Date, short NumberOfYears)
	{
		Date.Year -= NumberOfYears;
		return Date;
	}
	void DecreaseDateByXYearsFaster(short NumberOfYears)
	{
		DecreaseDateByXYearsFaster(*this, NumberOfYears);
	}

	static clsDate DecreaseDateByOneDecade(clsDate& Date)
	{
		Date.Year -= 10;
		return Date;
	}
	void DecreaseDateByOneDecade()
	{
		DecreaseDateByOneDecade(*this);
	}

	static clsDate DecreaseDateByXDecades(clsDate& Date, short NumberOfDecades)
	{
		for (short i = 0; i < NumberOfDecades; i++)
			Date = DecreaseDateByOneDecade(Date);
		return Date;
	}
	void DecreaseDateByXDecades(short NumberOfDecades)
	{
		DecreaseDateByXDecades(*this, NumberOfDecades);
	}

	static clsDate DecreaseDateByXDecadesFaster(clsDate& Date, short NumberOfDecades)
	{
		Date.Year -= (10 * NumberOfDecades);
		return Date;
	}
	void DecreaseDateByXDecadesFaster(short NumberOfDecades)
	{
		DecreaseDateByXDecadesFaster(*this, NumberOfDecades);
	}

	static clsDate DecreaseDateByOneCentury(clsDate& Date)
	{
		Date.Year -= 100;
		return Date;
	}
	void DecreaseDateByOneCentury()
	{
		DecreaseDateByOneCentury(*this);
	}

	static clsDate DecreaseDateByOneMillennium(clsDate& Date)
	{
		Date.Year -= 1000;
		return Date;
	}
	void DecreaseDateByOneMillennium()
	{
		DecreaseDateByOneMillennium(*this);
	}

	// --------------------------------------------------------------------------------------------------
	static bool IsItEndOfWeek(clsDate Date)
	{
		return (GetDayIND(Date) == 6);
	}
	static bool IsItWeekEnd(clsDate Date)
	{
		return (GetDayIND(Date) == 5 || GetDayIND(Date) == 6);
	}
	static bool IsItBusinessDay(clsDate Date)
	{
		return !(IsItWeekEnd(Date));
	}

	bool IsItEndOfWeek()
	{
		return (IsItEndOfWeek(*this));
	}
	bool IsItWeekEnd()
	{
		return (IsItWeekEnd(*this));
	}
	bool IsItBusinessDay()
	{
		return (IsItBusinessDay(*this));
	}

	static short DaysUntilEndOfWeek(clsDate Date)
	{
		return (6 - GetDayIND(Date));
	}
	static short DaysUntilEndOfMonth(clsDate Date)
	{
		clsDate DateOfEndOfMonth;
		DateOfEndOfMonth.Day = NumberOfDaysInMonth(DateOfEndOfMonth.Year, DateOfEndOfMonth.Month);
		DateOfEndOfMonth.Month = Date.Month;
		DateOfEndOfMonth.Year = Date.Year;

		return (CalaculateDiffreenceInDaysBy2Dates(Date, DateOfEndOfMonth));
	}
	static short DaysUntilEndOfYear(clsDate Date)
	{
		clsDate DateOfEndOfYear;

		DateOfEndOfYear.Day = NumberOfDaysInMonth(DateOfEndOfYear.Year, DateOfEndOfYear.Month);
		DateOfEndOfYear.Month = 12;
		DateOfEndOfYear.Year = Date.Year;

		return (CalaculateDiffreenceInDaysBy2Dates(Date, DateOfEndOfYear));
	}

	short DaysUntilEndOfWeek()
	{
		return DaysUntilEndOfWeek(*this);
	}
	short DaysUntilEndOfMonth()
	{
		return DaysUntilEndOfMonth(*this);
	}
	short DaysUntilEndOfYear()
	{
		return DaysUntilEndOfYear(*this);
	}
	// --------------------------------------------------------------------------------------------------



	static short CalActualVacationDays(clsDate DStart, clsDate DEnd)
	{
		short VacationDays = 0;

		while (IsDate1BeforeThanDate2(DStart, DEnd))
		{
			if (!IsItWeekEnd(DStart))
				VacationDays++;
			DStart = IncreaseDateByOneDay(DStart);
		}

		return VacationDays;
	}
	short CalActualVacationDays(clsDate EndDate)
	{
		return CalActualVacationDays(*this,EndDate);
	}

	static clsDate CalDateAfterVacation(clsDate DStart, short VacationDays)
	{
		clsDate DReturn;

		/*DReturn.Day = DStart.Day;
		DReturn.Month = DStart.Month;
		DReturn.Year = DStart.Year;*/

		DReturn = DStart;

		while (VacationDays > 0 || IsItWeekEnd(DReturn))
		{
			if (!IsItWeekEnd(DReturn))
				VacationDays--;
			DReturn = IncreaseDateByOneDay(DReturn);
		}


		return DReturn;
	}
	void  CalDateAfterVacation(short VacationDays)
	{
		*this = CalDateAfterVacation(*this, VacationDays);
	}

	// --------------------------------------------------------------------------------------------------





	static bool Is_ValidDate(clsDate D)
	{
		return ((D.Month < 13 && D.Month >0) ? ((D.Day > 0 && D.Day <= NumberOfDaysInMonth(D.Year, D.Month))) : false);
	}
	bool Is_ValidDate()
	{
		return(Is_ValidDate(*this));
	}

	static clsDate ReadAnyDate()
	{
		clsDate D;
		short Temp;
		cout << "Please Enter A Year:\t";
		cin >> Temp;
		D.Day = Temp;
		cout << "Please Enter A Month:\t";
		cin >> Temp;
		D.Month = Temp;
		cout << "Please Enter A Day:\t";
		cin >> Temp;
		D.Year = Temp;
		
		return D;
	}




	static clsDate ConvertStringToDate(string StringDate)
	{
		clsDate Date;
		vector <string> VStringDate = Split_String_ToVectorStrings_ByThing(StringDate, "/");

		Date.Year = stoi(VStringDate[0]);
		Date.Month = stoi(VStringDate[1]);
		Date.Day = stoi(VStringDate[2]);

		return Date;
	}

	static string ConvertDateToString(clsDate Date)
	{
		string StringDate = to_string(Date.Year);
		StringDate += "/" + to_string(Date.Month);
		StringDate += "/" + to_string(Date.Day);

		return StringDate;

	}
	string ConvertDateToString()
	{
		return ConvertDateToString(*this);

	}

	static string ReadDateInString()
	{
		string Date;
		cout << "Please Enter Date dd/mm/yyyy:\t";
		cin >> Date;

		return Date;

	}

	static void PrintDate(clsDate D)
	{

		cout << "Day:\t" << D.Day << endl;
		cout << "Month:\t" << D.Month << endl;
		cout << "Year:\t" << D.Year << endl;
	}
	void PrintDate()
	{
		PrintDate(*this);
	}


	static string PrintDateInFormats(string DIS, string Format)
	{
		clsDate Date = ConvertStringToDate(DIS);

		string DISInNewFormat = "";

		DISInNewFormat = Replace_DoNot_MatchCase(Format, to_string(Date.Day), "dd");
		DISInNewFormat = Replace_DoNot_MatchCase(DISInNewFormat, to_string(Date.Month), "mm");
		DISInNewFormat = Replace_DoNot_MatchCase(DISInNewFormat, to_string(Date.Year), "yyyy");


		return DISInNewFormat;
	}

	string PrintDateInFormats(string Format = "dd/mm/yyyy")
	{
		return PrintDateInFormats(ConvertDateToString(),Format);
	}

};

