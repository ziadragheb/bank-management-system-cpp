#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "clsString.h"


using namespace std;
 


class clsBankClient : public clsPerson
{

private :

	enum enMode { EmptyMode = 0,UpdateMode=1, AddNewMode=2 };
	enMode _Mode;

		string _AccountNumber;
		string _PinCode;
		float _AccountBalance;
		bool _MarkedForDelete = false;

		static clsBankClient _ConvertLineToClientObject(string Line, string Seperator = "#//#")
		{
			vector<string> vClientData;
			vClientData = clsString::Split(Line, Seperator);
			return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3], (vClientData[4]), vClientData[5], stof(vClientData[6]));
		}


		static string _ConvertClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
		{
			string stClientData = "";
			stClientData += Client.FirstName + Seperator;
			stClientData += Client.LastName + Seperator;
			stClientData += Client.Email + Seperator;
			stClientData += Client.Phone + Seperator;
			stClientData += Client._AccountNumber + Seperator;
			stClientData += Client._PinCode + Seperator;
			stClientData += to_string(Client._AccountBalance);
			return stClientData;
		}


		static vector<clsBankClient> _LoadClientsDataFromFile()
		{
			vector<clsBankClient> vClients;

			fstream MyFile;

			MyFile.open("Clients.txt", ios::in);

			if (MyFile.is_open())
			{
				string Line;
				while (getline(MyFile, Line))

				{
					clsBankClient Client = _ConvertLineToClientObject(Line);
					vClients.push_back(Client);
				}
				MyFile.close();
			}
			return vClients;
		}


		static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
		{

			fstream MyFile;
			MyFile.open("Clients.txt", ios::out);

			string DataLine;

			if (MyFile.is_open())
			{

				for (clsBankClient C : vClients)
				{
					if (C.MarkedForDeleted() == false)
					{
						 
						DataLine = _ConvertClientObjectToLine(C);
						MyFile << DataLine << endl;

					}

				}

				MyFile.close();

			}

		}




		void _Update()
		{


			vector<clsBankClient> _vClients;

			_vClients = _LoadClientsDataFromFile();

			for (clsBankClient& Client : _vClients)
			{
				if (Client._AccountNumber == _AccountNumber)
				{
					Client = *this;
					break;


				}
			}


			_SaveCleintsDataToFile(_vClients);



		}

		void _AddNew()
		{

			_AddDataLineToFile(_ConvertClientObjectToLine(*this));
		}

		void _AddDataLineToFile(string  stDataLine)
		{
			fstream MyFile;
			MyFile.open("Clients.txt", ios::out | ios::app);

			if (MyFile.is_open())
			{

				MyFile << stDataLine << endl;

				MyFile.close();
			}

		}


		

		static clsBankClient _GetEmptyClientObject()
		{

			return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
		}


		string _PrepareTransferLogRecord(float Amount, clsBankClient DestinationClient,
			string UserName, string Seperator = "#//#")
		{
			string TransferLogRecord = "";
			TransferLogRecord += clsDate::GetSystemDateTimeString() + Seperator;
			TransferLogRecord += GetAccountNumber() + Seperator;
			TransferLogRecord += DestinationClient.GetAccountNumber() + Seperator;
			TransferLogRecord += to_string(Amount) + Seperator;
			TransferLogRecord += to_string(AccountBalance) + Seperator;
			TransferLogRecord += to_string(DestinationClient.AccountBalance) + Seperator;
			TransferLogRecord += UserName;
			return TransferLogRecord;
		}

		void _RegisterTransferLog(float Amount, clsBankClient DestinationClient, string UserName)
		{

			string stDataLine = _PrepareTransferLogRecord(Amount, DestinationClient, UserName);

			fstream MyFile;
			MyFile.open("TransferLog.txt", ios::out | ios::app);

			if (MyFile.is_open())
			{

				MyFile << stDataLine << endl;

				MyFile.close();
			}

		}

		struct stTrnsferLogRecord;

		static stTrnsferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "#//#")
		{
			stTrnsferLogRecord TrnsferLogRecord;

			vector <string> vTrnsferLogRecordLine = clsString::Split(Line, Seperator);
			TrnsferLogRecord.DateTime = vTrnsferLogRecordLine[0];
			TrnsferLogRecord.SourceAccountNumber = vTrnsferLogRecordLine[1];
			TrnsferLogRecord.DestinationAccountNumber = vTrnsferLogRecordLine[2];
			TrnsferLogRecord.Amount = stod(vTrnsferLogRecordLine[3]);
			TrnsferLogRecord.srcBalanceAfter = stod(vTrnsferLogRecordLine[4]);
			TrnsferLogRecord.destBalanceAfter = stod(vTrnsferLogRecordLine[5]);
			TrnsferLogRecord.UserName = vTrnsferLogRecordLine[6];

			return TrnsferLogRecord;

		}




public :


	struct stTrnsferLogRecord
	{
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		float Amount;
		float srcBalanceAfter;
		float destBalanceAfter;
		string UserName;

	};

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber,  string PinCode, float AccountBalance) 
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

	bool IsEmpty()
	{
		return _Mode == enMode::EmptyMode;
	}


	string GetAccountNumber()
	{
		return _AccountNumber;
	}

///////////////////// Start Set and Get
	 

	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}

	string GetPinCode()
	{
		return _PinCode;
	}


	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;


	void SetAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}

	float GetAccountBalance()
	{
		return _AccountBalance;
	}

	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

	////////////
	bool MarkedForDeleted()
	{
		return _MarkedForDelete;
	}
	///////////
	/*void Print()
	{
		cout << "\nClient Card: ";
		cout << "\n_________________________";
		cout << "\nFirst Name: " << FirstName;
		cout << "\nLast Name: " << LastName;
		cout << "\nFull Name: " << FullName();
		cout << "\nEmail: " << Email;
		cout << "\nPhone: " << Phone;
		cout << "\nAccount Number: " << _AccountNumber;
		cout << "\nPin Code: " << _PinCode;
		cout << "\nAccount Balance: " << _AccountBalance;
		cout << "\n_________________________\n\n\n\n\n";
	}*/


	static clsBankClient Find(string AccountNumber)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);


		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client._AccountNumber == AccountNumber)
				{
					MyFile.close();
					return Client;
				}
			}
			MyFile.close();
		}

		return _GetEmptyClientObject();

	}


	static clsBankClient Find(string AccountNumber, string PinCode)
	{

		fstream MyFile;

		MyFile.open("Clients.txt", ios::in);
		 
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client._AccountNumber == AccountNumber && Client._PinCode == PinCode)
				{
					MyFile.close();
					return Client;
				}
			}
			MyFile.close();
		}

		return _GetEmptyClientObject();


	}



	enum enSaveResults {svFaildEmptyObject=0, svSucceeded=1 , svFaildAccountNumberExists =2 };

	enSaveResults Save()
	{

		switch (_Mode)
		{

		case enMode::EmptyMode:
		{
			return enSaveResults::svFaildEmptyObject;

		}
		case enMode::UpdateMode:
		{

			_Update();

			return enSaveResults::svSucceeded;

			break;



		}

		case enMode::AddNewMode:
		{
			if (IsClientExist(_AccountNumber))
			{
				return enSaveResults::svFaildAccountNumberExists;
			}
			else
			{
				_AddNew();
				return enSaveResults::svSucceeded;
			}
			break;
		} 



		}





	}
	
	 


	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client1 =clsBankClient:: Find(AccountNumber);

		return !Client1.IsEmpty();
	}


	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}

	bool Delete()
	{
		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient& Client : _vClients)
		{
			if (Client.GetAccountNumber() == _AccountNumber)
			{
				Client._MarkedForDelete = true;
				break;
			}

		}

		_SaveCleintsDataToFile(_vClients);

		*this = _GetEmptyClientObject();

		return true; 

	}

	static vector <clsBankClient> GetClientsList()
	{


		return _LoadClientsDataFromFile();
	}




	static double GetTotalBalances()
	{


		vector <clsBankClient> vClients = clsBankClient::GetClientsList();

		double TotalBalances = 0;

		for (clsBankClient Client : vClients)
		{

			TotalBalances += Client.AccountBalance;
		}

		return TotalBalances;






	}


	void Deposit(double Amount)
	{
		_AccountBalance += Amount;
		Save();
	}

	bool Withdraw(double Amount)
	{

		if (Amount > _AccountBalance)
		{
			return false;
		}
		else
		{
			_AccountBalance -= Amount;
			Save();
		}

	}

	bool Transfer(float Amount, clsBankClient& DestinationClient)
	{
		if (Amount > AccountBalance)
		{
			return false;
		}

		Withdraw(Amount);
		DestinationClient.Deposit(Amount);
		return true;
	}

	static  vector <stTrnsferLogRecord> GetTransfersLogList()
	{
		vector <stTrnsferLogRecord> vTransferLogRecord;

		fstream MyFile;
		MyFile.open("TransfersLog.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;

			stTrnsferLogRecord TransferRecord;

			while (getline(MyFile, Line))
			{

				TransferRecord = _ConvertTransferLogLineToRecord(Line);

				vTransferLogRecord.push_back(TransferRecord);

			}

			MyFile.close();

		}

		return vTransferLogRecord;

	}


};

