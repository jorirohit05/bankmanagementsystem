#include <iostream>
#include <fstream>
#include <cstdio>

using namespace std;

class BankAccount
{
private:
    int accNo;
    char name[50];
    float balance;

public:
    void createAccount()
    {
        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cout << "Enter Customer Name: ";
        cin >> name;

        cout << "Enter Initial Balance: ";
        cin >> balance;

        ofstream file("bank.dat", ios::app);
        file << accNo << " " << name << " " << balance << endl;
        file.close();

        cout << "\nAccount Created Successfully!\n";
    }

    void depositMoney()
    {
        int searchAcc;
        float amount;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> searchAcc;

        cout << "Enter Deposit Amount: ";
        cin >> amount;

        ifstream inFile("bank.dat");
        ofstream outFile("temp.dat");

        while (inFile >> accNo >> name >> balance)
        {
            if (accNo == searchAcc)
            {
                balance += amount;
                found = true;
            }

            outFile << accNo << " "
                    << name << " "
                    << balance << endl;
        }

        inFile.close();
        outFile.close();

        remove("bank.dat");
        rename("temp.dat", "bank.dat");

        if (found)
            cout << "\nAmount Deposited Successfully!\n";
        else
            cout << "\nAccount Not Found!\n";
    }

    void withdrawMoney()
    {
        int searchAcc;
        float amount;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> searchAcc;

        cout << "Enter Withdrawal Amount: ";
        cin >> amount;

        ifstream inFile("bank.dat");
        ofstream outFile("temp.dat");

        while (inFile >> accNo >> name >> balance)
        {
            if (accNo == searchAcc)
            {
                found = true;

                if (balance >= amount)
                {
                    balance -= amount;
                    cout << "\nWithdrawal Successful!\n";
                }
                else
                {
                    cout << "\nInsufficient Balance!\n";
                }
            }

            outFile << accNo << " "
                    << name << " "
                    << balance << endl;
        }

        inFile.close();
        outFile.close();

        remove("bank.dat");
        rename("temp.dat", "bank.dat");

        if (!found)
            cout << "\nAccount Not Found!\n";
    }

    void checkBalance()
    {
        int searchAcc;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> searchAcc;

        ifstream file("bank.dat");

        while (file >> accNo >> name >> balance)
        {
            if (accNo == searchAcc)
            {
                cout << "\n===== ACCOUNT DETAILS =====";
                cout << "\nAccount No : " << accNo;
                cout << "\nName       : " << name;
                cout << "\nBalance    : Rs. " << balance;
                cout << "\n===========================\n";

                found = true;
                break;
            }
        }

        file.close();

        if (!found)
            cout << "\nAccount Not Found!\n";
    }

    void displayAllAccounts()
    {
        ifstream file("bank.dat");

        cout << "\n\n------ ALL ACCOUNTS ------\n";

        while (file >> accNo >> name >> balance)
        {
            cout << "\nAccount No : " << accNo;
            cout << "\nName       : " << name;
            cout << "\nBalance    : Rs. " << balance;
            cout << "\n--------------------------";
        }

        file.close();
    }
};

int main()
{
    BankAccount bank;
    int choice;

    do
    {
        cout << "\n\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. View All Accounts";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            bank.createAccount();
            break;

        case 2:
            bank.depositMoney();
            break;

        case 3:
            bank.withdrawMoney();
            break;

        case 4:
            bank.checkBalance();
            break;

        case 5:
            bank.displayAllAccounts();
            break;

        case 6:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while (choice != 6);

    return 0;
}
