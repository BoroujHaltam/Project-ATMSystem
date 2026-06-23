#include<iostream>
#include<iomanip>
#include<vector>
#include<string>
#include<fstream>
#include"Client.h";
using namespace std;

enum enATMMainMenue {
	Quick = 1, Normal = 2, Deposite = 3, CheckBalance = 4, logout = 5
};
enum enQuickMenue{
	Sub20=1, Sub50=2,Sub100=3,Sub200=4,
	Sub400=5, Sub600=6,Sub800=7,Sub1000=8,
	Exits=9
};

ClientData CurrentClient;
const string NameFileClients = "ClientData.txt";
void GoToBackMainMenu();
void Login();
void PrintQucikWithdrawClientMenuScreen();

vector<ClientData> ReadFileClients(string nameFile)
{
	vector<ClientData> vData;

	fstream Client;
	Client.open(nameFile, ios::in);

	if (Client.is_open())
	{
		string line;
		ClientData data;
		while (getline(Client, line))
		{
			data = ConvertLineToRecord(line, "#//#");

			vData.push_back(data);
		}
		Client.close();
	}
	return vData;
}

void SaveDataClientWithFile(string namefile, ClientData data)
{
	fstream Data;
	Data.open(namefile, ios::out);

	if (Data.is_open())
	{
		string line = ConvertRecordToLine(data, "#//#");
		Data << line << endl;

		Data.close();
	}
}

bool TransactionDepositsByAccountNumber(string Accountnumber, short amount, vector<ClientData> vdata)
{
	char answor = 'n';

	cout << "\nAre you sure you want perform this Transection? y/n? ";
	cin >> answor;

	if (toupper(answor) == 'Y')
	{
		for (ClientData& c : vdata)
		{
			if (c.accNumber == Accountnumber)
			{
				c.balance += amount;
				SaveDataWithFile(namefile, vdata);

				cout << "Done Successfully." << endl;
				cout << "New Balance: " << c.balance << endl;
				
				return true;

			}
		}
	}
	return false;
}

bool FindClientByAccountNumberAndPin(string accountNumber, string pin, ClientData& Current)
{
	vector<ClientData>vClient = ReadFileClients(NameFileClients);

	for (ClientData d : vClient)
	{
		if (d.accNumber == accountNumber && d.pin == pin)
		{
			Current = d;
			return true;
		}
	}
	return false;
}

bool LoadClientInfo(string accountNumber, string Pin)
{
	if (FindClientByAccountNumberAndPin(accountNumber, Pin, CurrentClient))
		return true;
	else
		return false;
}


//----------------------------- Check Balance Client. -----------------------------

void CheckBalanceClientScreen()
{
	cout << "--------------------------------------------------------------------------" << endl;
	cout << "                         Check Balance Screen                             " << endl;
	cout << "--------------------------------------------------------------------------" << endl;

	cout << "Your Balance is " << CurrentClient.balance << endl;

}

//----------------------------- End Check Balance. -----------------------------


//----------------------------- Qucik Withdraw Client. -----------------------------

short ReadNumberMenuTrans()
{
	int num=0;
	do {
		cout << "Choose what to withdraw from [1] to [9] ? ";
		cin >> num;
	} while (num > 9 || num < 1);
	return (num);
}

short GetQucikWithdraw(short num)
{
	switch (num)
	{
	case 1:
		return 20;
		break;
	case 2:
		return 50;
		break;
	case 3:
		return 100;
		break;
	case 4:
		return 200;
		break;
	case 5:
		return 400;
		break;
	case 6:
		return 600;
		break;
	case 7:
		return 800;
		break;
	case 8:
		return 1000;
		break;
	default:
		break;
	}
}

void QucikWithdraw(short num)
{
	if (num == 9)
		return;
	short WithdrawBalance = GetQucikWithdraw(num);

	if (WithdrawBalance > CurrentClient.balance)
	{
		cout << "\nAmount Exceeds the balance, make another choice." << endl;
		cout << "Press any key to go back to Main Menu..." << endl;
		system("pause>0");
		PrintQucikWithdrawClientMenuScreen();
	}


	vector<ClientData>vData = ReadFile(NameFileClients);
	if (TransactionDepositsByAccountNumber(CurrentClient.accNumber, WithdrawBalance * -1, vData))
		CurrentClient.balance -= WithdrawBalance;
}

void PrintQucikWithdrawClientMenuScreen()
{
	cout << "--------------------------------------------------------------------------" << endl;
	cout << "                        Qucik Withdraw Screen                             " << endl;
	cout << "--------------------------------------------------------------------------" << endl;
	cout << setw(26) << "[1] 20       [2] 50" << endl;
	cout << setw(27) << "[3] 100      [4] 200" << endl;
	cout << setw(27) << "[5] 400      [6] 600" << endl;
	cout << setw(28) << "[7] 800      [8] 1000" << endl;
	cout << setw(15) << "[9] Exit" << endl;
	cout << "--------------------------------------------------------------------------" << endl;

	cout << "Your Balance is " << CurrentClient.balance << endl;
	
	QucikWithdraw(ReadNumberMenuTrans());
}

//----------------------------- End Qucik Withdraw. -----------------------------


//----------------------------- Normal Withdraw Client. -----------------------------
short ReadAmount()
{
	short amount;
	cout << "\nPlease enter an amount multiple of 5 ? "; cin >> amount;

	while (amount / 5 == 0)
	{
		cout << "\nPlease enter an amount multiple of 5’s ? "; cin >> amount;
	}
	return amount;
}

void NormalWithdrawClient()
{
	short amount= ReadAmount();
	
	if (amount > CurrentClient.balance)
	{
		cout << "\nAmount Exceeds the balance, make another choice." << endl;
		cout << "Press any key to go back to Main Menu..." << endl;
		system("pause>0");
		PrintQucikWithdrawClientMenuScreen();
	}

	vector<ClientData>vData = ReadFile(NameFileClients);
	if(TransactionDepositsByAccountNumber(CurrentClient.accNumber, amount * -1, vData))
		CurrentClient.balance -= amount;
}

void PrintNormalWithdrawClientMenuScreen() 
{
	cout << "--------------------------------------------------------------------------" << endl;
	cout << "                        Qucik Withdraw Screen                             " << endl;
	cout << "--------------------------------------------------------------------------" << endl;

	NormalWithdrawClient();
}

//----------------------------- End Normal Withdraw. -----------------------------


//----------------------------- Deposite Client. -----------------------------

double ReadDepositeAmount()
{
	double amount;
	
	do {
		cout << "\nPlease enter a positive Deposit Amount ? ";
		cin >> amount;
	} while (amount<=0);
	
	return (amount);
}

void DepositeClient()
{
	double amount=ReadDepositeAmount();
	
	vector<ClientData>vData=ReadFile(NameFileClients);
	if(TransactionDepositsByAccountNumber(CurrentClient.accNumber,amount, vData))
		CurrentClient.balance += amount;
}

void PrintDepositeClientMenuScreen()
{
	cout << "--------------------------------------------------------------------------" << endl;
	cout << "                        Deposite Withdraw Screen                             " << endl;
	cout << "--------------------------------------------------------------------------" << endl;

	DepositeClient();
}

//----------------------------- End Deposite . -----------------------------

void MenuAllFeatures(enATMMainMenue num)
{
	switch (num)
	{
	case enATMMainMenue::Quick:
		system("cls");
		PrintQucikWithdrawClientMenuScreen();
		GoToBackMainMenu();
		break;
	case enATMMainMenue::Normal:
		system("cls");
		PrintNormalWithdrawClientMenuScreen();
		GoToBackMainMenu();
		break;
	case enATMMainMenue::Deposite:
		system("cls");
		PrintDepositeClientMenuScreen();
		GoToBackMainMenu();
		break;
	case enATMMainMenue::CheckBalance:
		system("cls");
		CheckBalanceClientScreen();
		GoToBackMainMenu();
		break;
	case enATMMainMenue::logout:
		system("cls");
		Login();
		break;
	default:
		break;
	}
}

enATMMainMenue ReadNumber()
{
	int num;
	do {
		cout << "Choose what do you want to do? [1 to 5]? ";
		cin >> num;
	} while (num > 5 && num < 1);
	return enATMMainMenue(num);
}

void PrintMainMenu()
{
	system("cls");
	cout << "------------------------------------------------" << endl;
	cout << setw(35) << "ATM Main Menu Screen" << endl;
	cout << "------------------------------------------------" << endl;

	cout << setw(27) << "[1] Quick Withdraw." << endl;
	cout << setw(28) << "[2] Normal Withdraw." << endl;
	cout << setw(20) << "[3] Deposit." << endl;
	cout << setw(26) << "[4] Check Balance." << endl;
	cout << setw(19) << "[5] Logout." << endl;
	cout << "--------------------------------------------------" << endl;

	MenuAllFeatures(ReadNumber());
}

void GoToBackMainMenu()
{
	cout << "Press any key to go back to Main Menu..." << endl;
	system("pause>0");
	PrintMainMenu();
}

void Login()
{
	bool LoginFalid = false;

	string AccountNumber, Pin;

	do {

		system("cls");
		cout << "-------------------------------------------------" << endl;
		cout << setw(15) << "Login Screen" << endl;
		cout << "-------------------------------------------------" << endl;

		if (LoginFalid)
		{
			cout << "Invlaid Username/Password" << endl;
		}

		cout << "Enter Account Number? "; getline(cin >> ws, AccountNumber);
		cout << "Enter Pin? "; getline(cin, Pin);

		LoginFalid = !(LoadClientInfo(AccountNumber, Pin));
		
	} while (LoginFalid);

	PrintMainMenu();
}

int main()
{
	Login();
	return 0;
}