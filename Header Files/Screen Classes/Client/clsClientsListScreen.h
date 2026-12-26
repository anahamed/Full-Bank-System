#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;

class clsClientsListScreen :protected clsScreen
{
private:
    static void _PrintClientLine(clsBankClient Client)
    {
        cout << setw(8) << "";
        cout << "|" << setw(15) << left << Client.AccountNumber;
        cout << "|" << setw(20) << left << Client.FullName();
        cout << "|" << setw(25) << left << Client.Email;
        cout << "|" << setw(20) << left << Client.Phone;
        cout << "|" << setw(10) << left << Client.PinCode;
        cout << "|" << setw(12) << left << Client.AccountBalance << endl;
    }
public:
    static void ShowClientList()
    {
        if (!clsScreen::checkAccessRights(clsUser::enPermissions::permShowClientList))
        {
            return;
        }

        vector <clsBankClient> vClients = clsBankClient::GetClientsList();
        string Title = "\tClients List Screen";
        string SubTitle =to_string(vClients.size()) + "Client(s).";

        clsScreen::_DrawScreenHeader(Title,"\t   "+SubTitle);

        cout << setw(8) << "" <<"_______________________________________________________________________________________________________________\n";
        cout << setw(8) << "";
        cout << "|" << setw(15) << left << "Account Number";
        cout << "|" << setw(20) << left << "Full Name";
        cout << "|" << setw(25) << left << "Email";
        cout << "|" << setw(20) << left << "Phone";
        cout << "|" << setw(10) << left << "PinCode";
        cout << "|" << setw(12) << left << "AccountBalance" << endl;
        cout << setw(8) << "" << "_______________________________________________________________________________________________________________\n";

        if (vClients.size() <= 0)
        {
            cout << "\n\n\t\t\t\tThe System Has not Any Client\n" << endl;
        }
        else
        {
            for (clsBankClient Client : vClients)
            {
                _PrintClientLine(Client);
            }
        }


        cout << setw(8) << "" << "_______________________________________________________________________________________________________________\n";


    }
};

