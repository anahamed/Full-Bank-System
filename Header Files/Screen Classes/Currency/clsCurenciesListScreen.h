#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include <iomanip>

using namespace std;

class clsCurenciesListScreen : public clsScreen
{
private:
    static void _PrintCurrenciesRecordLine(clsCurrency Currency)
    {
        cout << setw(8) << "";
        cout << "| " << setw(30) << left << Currency.Country;
        cout << "| " << setw(8) << left << Currency.CurrencyCode;
        cout << "| " << setw(45) << left << Currency.CurrencyName;
        cout << "| "<< Currency.GetRate() <<"\n";
    }
public:
    static void ShowCurrenciesList()
    {

        vector <clsCurrency> vCurrency = clsCurrency::GetCurrencyList();
        string Title = "\tCurrencies List Screen";
        string SubTitle ="\t   "+ to_string(vCurrency.size()) + "Currency(s).";

        clsScreen::_DrawScreenHeader(Title,SubTitle);

        cout << setw(8) << "" << "_______________________________________________________________________________________________________________\n";
        cout << "\t| " << setw(30) << left << "Country";
        cout << "| " << setw(8) << left << "Code";
        cout << "| " << setw(45) << left << "Name";
        cout << "| " << "Rate/($)"<< endl;
        cout << setw(8) << "" << "_______________________________________________________________________________________________________________\n";

         if (vCurrency.size() <= 0)
         {
             cout << "\n\n\t\t\t\tThe System Has not Any Currency\n" << endl;
         }
         else
         {
             for (clsCurrency &Currency : vCurrency)
             {
                 _PrintCurrenciesRecordLine(Currency);
             }
         }


         cout << setw(8) << "" << "_______________________________________________________________________________________________________________\n";
    }
};

