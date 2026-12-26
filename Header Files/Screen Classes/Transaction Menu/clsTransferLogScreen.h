#pragma once
#include "clsScreen.h"
#include "Global.h"
#include "clsUtil.h"
#include "clsBankClient.h"
#include "clsString.h"
#include <iomanip>

class clsTransferLogScreen :
    public clsScreen
{
private:
    static void _PrintLogLine(clsBankClient::strTransferLogRecord Record)
    {
        cout << "\t|" << setw(24) << left << Record.DateTime 
            << " | "  << setw(9) << left << Record.Source_AccountNumber
            << " | "  << setw(9) << left << Record.Destination_Accountnumber
            << " | "  << setw(12) << left << Record.Ammount 
            << " | "  << setw(12) << left << Record.Source_AccountBalance 
            << " | "  << setw(12) << left << Record.Destination_AccountBalance
            << " | "  << Record.CurrentUserName << "\n";
    }
    static void _PrintLogLineS(vector <clsBankClient::strTransferLogRecord> vecRecord)
    {
        for (clsBankClient::strTransferLogRecord& Reg : vecRecord)
        {
            _PrintLogLine(Reg);
        }
    }

public:
    static void ShowTransferLogListScreen()
    {
        vector <clsBankClient::strTransferLogRecord> vecRecord = clsBankClient::GetTransferLogList();

        string Title = "\tTransfer Log List Screen";
        string SubTitle = "\t     (" + to_string(vecRecord.size());
        SubTitle +=  ") Record(s).";
        clsScreen::_DrawScreenHeader(Title,SubTitle);

        cout << "\n\t________________________________________________________________________________________________________\n";
        cout << "\t|" << setw(24) << left << "Date/Time" 
             << " | " << setw(9) << left << "s.AccNo"
             << " | " << setw(9) << left << "d.AccNo"
             << " | " << setw(12) << left << "Ammount"
             << " | " << setw(12) << left << "s.Balance" 
             << " | " << setw(12) << left << "d.Balance"
             << " | " << "User" << "\n";
        cout << "\t________________________________________________________________________________________________________\n";
        if (vecRecord.size() == 0)
            cout << "\t\t\tThere Is Not Any Transfer Log Register\n";
        else
            _PrintLogLineS(vecRecord);
        cout << "\n\t________________________________________________________________________________________________________\n";

    }
};

