#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class BankAccount
{
  private:
    int accountNo;
    char name[50];
    float balance;

  public:
    void createAccount()
    {
        cout << "\nEnter Account Number: ";
        cin >> accountNo;
        cin.ignore();

        cout << "Enter Customer Name: ";
        cin.getline(name, 50);

        cout << "Enter Initial Deposit: ";
        cin >> balance;
    }

    void showAccount() const
    {
        cout << "\n-----------------------------";
        cout << "\nAccount Number : " << accountNo;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : Rs. " << balance;
        cout << "\n-----------------------------";
    }

    int getAccountNo() const
    {
        return accountNo;
    }

    void deposit(float amount)
    {
        balance += amount;
        cout << "\nAmount Deposited Successfully.";
    }

    void withdraw(float amount)
    {
        if (amount > balance)
        {
            cout << "\nInsufficient Balance!";
        }
        else
        {
            balance -= amount;
            cout << "\nWithdrawal Successful.";
        }
    }

    float getBalance() const
    {
        return balance;
    }
};


void createAccount()
{
    BankAccount acc;

    ofstream file("bank.dat", ios::binary | ios::app);
    //This tells C++ to open the file in binary mode.
    //app means append.

    acc.createAccount();

    file.write((char *)&acc, sizeof(acc));

    file.close();

    cout << "\nAccount Created Successfully!\n";
}


void displayAccount()
{
    int accNo;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    BankAccount acc;

    ifstream file("bank.dat", ios::binary);

    while (file.read((char *)&acc, sizeof(acc)))
    {
        if (acc.getAccountNo() == accNo)
        {
            acc.showAccount();
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!";
}



void depositMoney()
{
    int accNo;
    float amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    cout << "Enter Amount to Deposit: ";
    cin >> amount;

    BankAccount acc;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    while (file.read((char *)&acc, sizeof(acc)))
    {
        if (acc.getAccountNo() == accNo)
        {
            acc.deposit(amount);

            int pos = file.tellg();
            file.seekp(pos - sizeof(acc));

            file.write((char *)&acc, sizeof(acc));

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!";
}

void withdrawMoney()
{
    int accNo;
    float amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    cout << "Enter Amount to Withdraw: ";
    cin >> amount;

    BankAccount acc;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    while (file.read((char *)&acc, sizeof(acc)))
    {
        if (acc.getAccountNo() == accNo)
        {
            acc.withdraw(amount);

            int pos = file.tellg();
            file.seekp(pos - sizeof(acc));

            file.write((char *)&acc, sizeof(acc));

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!";
}

void checkBalance()
{
    int accNo;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    BankAccount acc;

    ifstream file("bank.dat", ios::binary);

    while (file.read((char *)&acc, sizeof(acc)))
    {
        if (acc.getAccountNo() == accNo)
        {
            cout << "\nCurrent Balance: Rs. " << acc.getBalance();
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!";
}

int main()
{
    int choice;

    do
    {
        cout << "\n==============================";
        cout << "\n BANK MANAGEMENT SYSTEM";
        cout << "\n==============================";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. View Account Details";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            createAccount();
            break;

        case 2:
            depositMoney();
            break;

        case 3:
            withdrawMoney();
            break;

        case 4:
            checkBalance();
            break;

        case 5:
            displayAccount();
            break;

        case 6:
            cout << "\nThank You!";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while (choice != 6);

    return 0;
}