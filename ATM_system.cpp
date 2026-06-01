#include<iostream>
#include<string>
#include<vector>
#include<iomanip>
#include<fstream>

using namespace std;

struct Stclients_data
{
	string account_number;
	string pin_code;
	string client_name;
	string client_phone;
	double account_balance;
	bool mark_client_for_delet = false;
};

enum enATM_main_menue_options
{
	EQuick_withdraw = 1, ENormal_withdraw = 2, Edeposit = 3, Echeck_balance = 4, Elogout = 5
};



const string client_file_name = "clients.txt";

void show_ATM_main_menue_options();
void show_quick_withdraw_screen();
void show_normal_withdraw_screen();
void show_deposit_screen();
void login();

Stclients_data current_client;


vector <string> split_string(string S1, string delim)
{
	vector <string> Vworlds;

	string Sworld;
	short pos = 0;

	while ((pos = S1.find(delim)) != std::string::npos)
	{
		Sworld = S1.substr(0, pos);
		if (Sworld != "")
			Vworlds.push_back(Sworld);

		S1.erase(0, pos + delim.length());
	}
	if (S1 != "")
		Vworlds.push_back(S1);

	return Vworlds;
}

Stclients_data convert_client_line_to_record(string line, string delim = "#//#")
{
	vector <string> Vdata = split_string(line, delim);
	Stclients_data client;

	client.account_number = Vdata[0];
	client.pin_code = Vdata[1];
	client.client_name = Vdata[2];
	client.client_phone = Vdata[3];
	client.account_balance = stod(Vdata[4]);

	return client;

}

string convert_client_record_to_line(Stclients_data client, string delim = "#//#")
{
	string Sclient_record = "";
	Sclient_record += client.account_number + delim;
	Sclient_record += client.pin_code + delim;
	Sclient_record += client.client_name + delim;
	Sclient_record += client.client_phone + delim;
	Sclient_record += to_string(client.account_balance);
	return Sclient_record;

}

vector <Stclients_data> load_clients_data_from_file(string file_name)
{
	vector <Stclients_data> Vclients_data;

	fstream my_file;
	my_file.open(file_name, ios::in);
	if (my_file.is_open())
	{
		string line;
		Stclients_data client;
		while (getline(my_file, line))
		{
			client = convert_client_line_to_record(line, "#//#");
			Vclients_data.push_back(client);
		}
		my_file.close();
	}

	return Vclients_data;

}

void save_client_data_to_file(string file_name, vector <Stclients_data> Vclients_data)
{
	fstream my_file;
	string line;
	my_file.open(file_name, ios::out);
	if (my_file.is_open())
	{
		for (Stclients_data& C : Vclients_data)
		{
			if (C.mark_client_for_delet == false)
			{
				line = convert_client_record_to_line(C);
				my_file << line << endl;
			}

		}
		my_file.close();
	}
}

bool find_clients_by_account_number_and_pincode(vector <Stclients_data> Vclients_data, string account_number, string pincode, Stclients_data& client_data)
{


	for (Stclients_data& c : Vclients_data)
	{
		if (c.account_number == account_number && c.pin_code == pincode)
		{
			client_data = c;

			return true;
		}
	}
	return false;
}

bool deposit_to_client_by_account_number(vector <Stclients_data> Vclients_data, string account_number, double amount)
{
	char option = 'Y';
	cout << "\n\nAre you sure you want perfrom this transaction? y/n ? \n";
	cin >> option;

	if (toupper(option) == 'Y')
	{
		for (Stclients_data& C : Vclients_data)
		{
			if (C.account_number == account_number)
			{
				C.account_balance += amount;
				save_client_data_to_file(client_file_name, Vclients_data);
				cout << "\n\nDone Successfully. New balance is: " << C.account_balance;
				return true;
			}
		}
	}
	return false;
}

void show_check_balance_screen()
{
	cout << "\n=====================================================\n";
	cout << "\t\tcheck balance screen";
	cout << "\n=====================================================\n";

	cout << " your balance is : " << current_client.account_balance << endl;
}

double read_deposit_options()
{
	double amount;
	cout << "\nplease enter a positive amount : ";
	cin >> amount;

	while (amount <= 0)
	{
		cout << "\nplease enter a positive amount : ";
		cin >> amount;
	}
	return amount;
}

void perfrom_deposit_options()
{
	double deposit_amount = read_deposit_options();

	vector <Stclients_data> Vclients_data = load_clients_data_from_file(client_file_name);
	deposit_to_client_by_account_number(Vclients_data, current_client.account_number, deposit_amount);
	current_client.account_balance += deposit_amount;
}

void show_deposit_screen()
{
	cout << "\n=====================================================\n";
	cout << "\t\tdeposit screen";
	cout << "\n=====================================================\n";

	perfrom_deposit_options();

}

int read_withdraw_option()
{
	int amount;
	cout << "\nenter amount multiple of 5's : ";
	cin >> amount;

	while (amount % 5 != 0)
	{
		cout << "\nenter amount multiple of 5's : ";
		cin >> amount;
	}

	return amount;
}

void perfrom_Normal_withdraw_options()
{
	int withdraw_amount = read_withdraw_option();

	if (withdraw_amount > current_client.account_balance)
	{
		cout << "\n\nthis amount exceeds your balance, make another choice";
		cout << "press anykey to continue....";
		system("pause>0");
		show_normal_withdraw_screen();
		return;
	}

	vector <Stclients_data> Vclients_data = load_clients_data_from_file(client_file_name);
	deposit_to_client_by_account_number(Vclients_data, current_client.account_number, withdraw_amount * -1);
	current_client.account_balance -= withdraw_amount;


}

void show_normal_withdraw_screen()
{
	system("cls");
	cout << "\n=====================================================\n";
	cout << "\t\tNormal withdraw screen";
	cout << "\n=====================================================\n";

	perfrom_Normal_withdraw_options();

}

int get_quick_withdraw_amount(short option)
{
	switch(option)
	{
	case 1:
		return 20;
	case 2:
		return 50;
	case 3:
		return 100;
	case 4:
		return 200;
	case 5:
		return 400;
	case 6:
		return 600;
	case 7:
		return 800;
	case 8:
		return 1000;
	default:
		return 0;
	}
}




void perfrom_quick_withdraw_options(short quick_withdraw_option)
{
	if (quick_withdraw_option == 9)
		return;


	int withdraw_amount = get_quick_withdraw_amount(quick_withdraw_option);

	if(withdraw_amount > current_client.account_balance)
	{
			cout << "\n\nthis amount exceeds your balance, make another choice\n";
			cout << "press anykey to continue....";
			system("pause>0");
			show_quick_withdraw_screen();
			
	}

	vector <Stclients_data> Vclients_data = load_clients_data_from_file(client_file_name);
	deposit_to_client_by_account_number(Vclients_data, current_client.account_number, withdraw_amount * -1);
	current_client.account_balance -= withdraw_amount;


}

short read_quick_withdraw_options()
{
	short option;
	cout << "\nchoose what do you want to do [1 To 9] ? \n";
	cin >> option;

	while (option<1 || option>9)
	{
		cout << "\nchoose what do you want to do [1 To 9] ? \n";
		cin >> option;
	}
	return option;

}

void show_quick_withdraw_screen()
{
	system("cls");
	cout << "\n=====================================================\n";
	cout << "\t\tQuick withdraw screen";
	cout << "\n=====================================================\n";
	cout << setw(20) << "[1] 20  " << "\t\t[2] 50 \n";
	cout << setw(20) << "[3] 100 " << "\t\t[4] 200 \n";
	cout << setw(20) << "[5] 400 " << "\t\t[6] 600 \n";
	cout << setw(20) << "[7] 800 " << "\t\t[8] 1000 \n";
	cout << setw(21) << "[9] exit\n";
	cout << "=====================================================\n";
	cout << "your balnce is " << current_client.account_balance << endl;

	perfrom_quick_withdraw_options(read_quick_withdraw_options());
}



void go_back_to_main_menue()
{
	cout << "\n\n\nPress any key to go back to Main Menu...";
	system("pause > 0");
	show_ATM_main_menue_options();

}
 
void perfrom_ATM_main_menue_options(enATM_main_menue_options option)
{
	switch (option)
	{
	case enATM_main_menue_options::EQuick_withdraw:
		show_quick_withdraw_screen();
		go_back_to_main_menue();
		break;
	case enATM_main_menue_options::ENormal_withdraw:
		system("cls");
		show_normal_withdraw_screen();
		go_back_to_main_menue();
		break;
	case enATM_main_menue_options::Edeposit:
		system("cls");
		show_deposit_screen();
		go_back_to_main_menue();
		break;
	case enATM_main_menue_options::Echeck_balance:
		system("cls");
		show_check_balance_screen();
		go_back_to_main_menue();
		break;
	case enATM_main_menue_options::Elogout:
		login();
		break;

	}
}

short read_ATM_main_menue_options()
{
	short option;
	cout << "choose what do you want to do [1 To 5] ? \n";
	cin >> option;

	return option;
}

void show_ATM_main_menue_options()
{
	system("cls");
	cout << "\n======================================================================\n";
	cout << "\t\t\tATM main menue screen";
	cout << "\n======================================================================\n";
	cout << "\t[1] Quick withdraw \n";
	cout << "\t[2] Normal withdraw  \n";
	cout << "\t[3] deposit  \n";
	cout << "\t[4] check balance \n";
	cout << "\t[5] logout \n";
	cout << "\n======================================================================\n";


	perfrom_ATM_main_menue_options(enATM_main_menue_options(read_ATM_main_menue_options()));

}

bool load_current_client(string account_number, string pincode)
{
	vector <Stclients_data> Vclients_data = load_clients_data_from_file(client_file_name);
	if (find_clients_by_account_number_and_pincode(Vclients_data, account_number, pincode, current_client))
	{
		return true;
	} else
	{
		return false;
	}
}


void login()
{
	bool login_fail = false;
	do
	{
		system("cls");
		cout << "\n-----------------------------------\n";
		cout << "\tlogin screen";
		cout << "\n-----------------------------------\n";

		if (login_fail)
		{
			cout << "invalaid account number/pincode" << endl;
	    }

		cout << "enter account number : ";
		getline(cin >> ws, current_client.account_number);
		cout << "enter pincode : ";
		getline(cin >> ws, current_client.pin_code);


		login_fail = !load_current_client(current_client.account_number,current_client.pin_code);

	} while (login_fail);
	show_ATM_main_menue_options();
	
}

int main()
{
	login();
	system("cls");
	return 0;
}