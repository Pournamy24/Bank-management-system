#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class BankAccount
{
public:
    int accountNo;
    string name;
    double balance;
};

BankAccount accounts[100];
int total = 0;

void saveData()
{
    ofstream file("customers.txt");

    for(int i = 0; i < total; i++)
    {
        file << accounts[i].accountNo << " "
             << accounts[i].name << " "
             << accounts[i].balance << endl;
    }

    file.close();
}

void loadData()
{
    ifstream file("customers.txt");

    total = 0;

    while(file >> accounts[total].accountNo
               >> accounts[total].name
               >> accounts[total].balance)
    {
        total++;
    }

    file.close();
}

void createAccount()
{
    cout << "\nEnter Account Number: ";
    cin >> accounts[total].accountNo;

    cout << "Enter Name: ";
    cin >> accounts[total].name;

    cout << "Enter Initial Balance: ";
    cin >> accounts[total].balance;

    total++;

    saveData();

    cout << "\nAccount Created Successfully!\n";
}

void deposit()
{
    int accNo;
    double amount;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    for(int i = 0; i < total; i++)
    {
        if(accounts[i].accountNo == accNo)
        {
            cout << "Enter Deposit Amount: ";
            cin >> amount;

            accounts[i].balance += amount;

            saveData();

            cout << "Deposit Successful!\n";
            return;
        }
    }

    cout << "Account Not Found!\n";
}

void withdraw()
{
    int accNo;
    double amount;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    for(int i = 0; i < total; i++)
    {
        if(accounts[i].accountNo == accNo)
        {
            cout << "Enter Withdrawal Amount: ";
            cin >> amount;

            if(amount > accounts[i].balance)
            {
                cout << "Insufficient Balance!\n";
            }
            else
            {
                accounts[i].balance -= amount;

                saveData();

                cout << "Withdrawal Successful!\n";
            }

            return;
        }
    }

    cout << "Account Not Found!\n";
}

void checkBalance()
{
    int accNo;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    for(int i = 0; i < total; i++)
    {
        if(accounts[i].accountNo == accNo)
        {
            cout << "\nAccount Holder: "
                 << accounts[i].name << endl;

            cout << "Balance: "
                 << accounts[i].balance << endl;

            return;
        }
    }

    cout << "Account Not Found!\n";
}

void displayAccounts()
{
    if(total == 0)
    {
        cout << "No Accounts Found!\n";
        return;
    }

    for(int i = 0; i < total; i++)
    {
        cout << "\nAccount Number: "
             << accounts[i].accountNo << endl;

        cout << "Name: "
             << accounts[i].name << endl;

        cout << "Balance: "
             << accounts[i].balance << endl;
    }
}

int main()
{
    loadData();

    int choice;

    while(true)
    {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                deposit();
                break;

            case 3:
                withdraw();
                break;

            case 4:
                checkBalance();
                break;

            case 5:
                displayAccounts();
                break;

            case 6:
                return 0;

            default:
                cout << "Invalid Choice!\n";
        }
    }
}