#pragma once
#include<iostream>
#include<iomanip>
#include<vector>
#include<string>
#include<fstream>
using namespace std;

enum enMainMenue {
	Show = 1, Add = 2, Delete = 3, Update = 4, Find = 5,
	Transaction = 6, Exit = 7
};

enum enTransactionMenue {
	Deposit = 1, Withdraw = 2,
	TotalBalanc = 3, MainMenue = 4
};

struct ClientData
{
	string accNumber, name;
	string pin, phone;
	int balance = 0;
	bool checkDelete = false;

};

const string namefile = "ClientData.txt";

void PrintMainMenu();
void PrintTransactionsMenuScreen();

vector<string> SplitString(string s1, string delmnt)
{
	string delet = delmnt;
	string word;

	short pos = 0;
	vector<string>vstring;

	while ((pos = s1.find(delmnt)) != std::string::npos)
	{
		word = s1.substr(0, pos);

		if (word != delmnt)
			vstring.push_back(word);

		s1.erase(0, pos + delet.length());
	}

	word = s1;
	if (word != delmnt)
	{
		vstring.push_back(s1);
	}

	return vstring;
}

ClientData ConvertLineToRecord(string data, string sperator)
{
	ClientData rdata;
	vector<string> vData;

	vData = SplitString(data, sperator);

	rdata.accNumber = vData[0];
	rdata.pin = vData[1];
	rdata.name = vData[2];
	rdata.phone = vData[3];
	rdata.balance = stoi(vData[4]);

	return rdata;
}

string ConvertRecordToLine(ClientData data, string seperator)
{
	string str = "";
	str += data.accNumber + seperator;
	str += data.pin + seperator;
	str += data.name + seperator;
	str += data.phone + seperator;
	str += to_string(data.balance);
	return str;
}

vector<ClientData> ReadFile(string namefile)
{
	vector<ClientData> vdata;

	fstream Client;
	Client.open(namefile, ios::in);

	if (Client.is_open())
	{
		string line;
		ClientData data;
		while (getline(Client, line))
		{
			data = ConvertLineToRecord(line, "#//#");

			vdata.push_back(data);
		}
		Client.close();
	}
	return vdata;
}

bool IsFindAccountNumber(string accNum, string namefile)
{
	fstream Client;
	Client.open(namefile, ios::in);

	if (Client.is_open())
	{
		string line;
		ClientData data;
		while (getline(Client, line))
		{
			data = ConvertLineToRecord(line, "#//#");
			if (data.accNumber == accNum)
			{
				return true;
			}
		}
	}

	return false;
}

bool FindClient(string accNum, ClientData& Data, vector<ClientData> vclient)
{
	for (ClientData& d : vclient)
	{
		if (accNum == d.accNumber)
		{
			Data = d;
			return true;
		}
	}
	return false;
}

void PreintClientData(ClientData client)
{
	cout << "\nThe following are the client details: " << endl;

	cout << "\nAccount Number: " << client.accNumber << endl;
	cout << "Pin Code        : " << client.pin << endl;
	cout << "Name            : " << client.name << endl;
	cout << "Phone           : " << client.phone << endl;
	cout << "Account Balance : " << client.balance << endl;

}

string ReadAccountNumber()
{
	string acc;
	cout << "Please Enter Account Number? ";
	cin >> acc;
	return acc;
}

void SaveDataWithFile(string namefile, vector<ClientData> vdata)
{
	fstream Data;
	Data.open(namefile, ios::out);

	if (Data.is_open())
	{
		string line;
		for (ClientData& d : vdata)
		{
			line = ConvertRecordToLine(d, "#//#");
			Data << line << endl;
		}
		Data.close();
	}
}

void SaveDataWithFile(string namefile, string strdata)
{
	fstream ClientData;
	ClientData.open(namefile, ios::app);

	if (ClientData.is_open())
	{
		ClientData << strdata << endl;
		ClientData.close();
	}
}

