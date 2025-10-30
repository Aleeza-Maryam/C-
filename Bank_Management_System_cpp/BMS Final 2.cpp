#include <iostream>
#include<windows.h>
#include <fstream>
using namespace std;

const int MAX_ACCOUNTS = 100;
 

struct Account {
    int accountNumber;
    string accountName;
    int balance;
};

Account accounts[MAX_ACCOUNTS];
int totalAccounts = 0;

//for writing data in file
void saveDataToFile() {
    ofstream file("E:\\Project\\Accounts.txt");
    if (file.is_open()) {
        for (int i = 0; i < totalAccounts; ++i) {
            file << accounts[i].accountNumber << " "
                 << accounts[i].accountName << " "
                 << accounts[i].balance << "\n";
        }
        file.close();
        cout << "Accounts saved to file successfully.\n";
    } else {
        cout << "Unable to open file for writing!\n";
    }
}


void loadDataFromFile() {
    ifstream file("E:\\Project\\Accounts.txt");
    if (file.is_open()) {
        while (!file.eof()) 
        {
            file >> accounts[totalAccounts].accountNumber
                 >> accounts[totalAccounts].accountName
                 >> accounts[totalAccounts].balance;
            if (!file.fail()) 
            {
                totalAccounts++;
            }
        }
        file.close();
        cout << "Accounts loaded from file successfully.\n";
    } else {
        cout << "Unable to open file for reading!\n";
    }
}

void createAccount() {
    if (totalAccounts >= MAX_ACCOUNTS) {
        cout << "Maximum accounts limit reached!\n";
        return;
    }

    cout << "Enter account number: ";
    cin >> accounts[totalAccounts].accountNumber;

    cout << "Enter account name: ";
    cin >> accounts[totalAccounts].accountName;

    cout << "Enter initial balance: ";
    cin >> accounts[totalAccounts].balance;

    totalAccounts++;
    saveDataToFile();
}

void updateAccount(int accountNumber) 
{
    for (int i = 0; i < totalAccounts; ++i) {
        if (accounts[i].accountNumber == accountNumber) {
            cout << "Enter new account name: ";
            cin >> accounts[i].accountName;

            cout << "Enter new balance: ";
            cin >> accounts[i].balance;

            saveDataToFile();
            return;
        }
    }
    
    cout << "Account not found!\n";
}

void deposit(int accountNumber, double amount) {
    for (int i = 0; i < totalAccounts; ++i) {
        if (accounts[i].accountNumber == accountNumber)
         {
            accounts[i].balance += amount;
            cout << "Amount deposited successfully.\n";
            saveDataToFile();
            return;
        }
    }
    cout << "Account not found!\n";
}
void withdraw(int accountNumber, float amount) {
    for (int i = 0; i < totalAccounts; ++i) {
        if (accounts[i].accountNumber == accountNumber) {
            if (amount <= 0) {
                cout << "Invalid amount to withdraw.\n";
                return;
            }

            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                cout << "Amount withdrawn successfully.\n";
                saveDataToFile();
            } else {
                cout << "Insufficient balance!\n";
            }
            return;
        }
    }
    cout << "Account not found!\n";
}

void displayAllAccounts() {
    cout << "List of all accounts:\n";
    for (int i = 0; i < totalAccounts; ++i)
	 {
        cout << "Account Number: " << accounts[i].accountNumber << "\n";
        cout << "Account Name: " << accounts[i].accountName << "\n";
        cout << "Balance: " << accounts[i].balance << "\n\n";
    }
   
 
}
void deleteAccount(int accountNumber) {
    int accountIndex = -1;

    for (int i = 0; i < totalAccounts; ++i) {
        if (accounts[i].accountNumber == accountNumber) {
            accountIndex = i;
            break;
        }
    }

    if (accountIndex != -1)
     {
        for (int i = accountIndex; i < totalAccounts - 1; ++i) {
            accounts[i] = accounts[i + 1];
        }
        totalAccounts--;
        cout << "Account deleted successfully.\n";
        saveDataToFile();
    } else {
        cout << "Account not found!\n";
    }
}
void generateReceipt(int accountNumber, string transactionType, double amount) {
    ofstream receiptFile("E:\\Project\\receipt.txt", ios::app);
    if (receiptFile.is_open()) {
        receiptFile << "Account Number: " << accountNumber << "\n";
        receiptFile << "Transaction Type: " << transactionType << "\n";
        receiptFile << "Amount: " << amount << "\n";
        receiptFile << "-----------------------------\n";
        receiptFile.close();
        cout << "Receipt generated successfully.\n";
    } else {
        cout << "Unable to generate receipt.\n";
    }
}
void transfer(int fromAccount, int toAccount, double amount) {
    int fromIndex = -1, toIndex = -1;

    // Find index of 'fromAccount' and 'toAccount'
    for (int i = 0; i < totalAccounts; ++i) {
        if (accounts[i].accountNumber == fromAccount) {
            fromIndex = i;
        }
        if (accounts[i].accountNumber == toAccount) {
            toIndex = i;
        }
    }

    if (fromIndex != -1 && toIndex != -1) {
        if (accounts[fromIndex].balance >= amount) {
            accounts[fromIndex].balance -= amount;
            accounts[toIndex].balance += amount;
            cout << "Transfer successful.\n";
            saveDataToFile();
        } else {
            cout << "Insufficient balance for transfer.\n";
        }
    } else {
        cout << "One or both accounts not found.\n";
    }
}
  
   void exit()
   {
    cout<<"Exiting the program ";
   }
   

//----------------------------------------------------------------------------------------------------------------------//
int main() {
	
	string username,password;
	char a=176;
	cout<<"\n\n\n\n";
	cout<<"\t\t Welcome to Bank Management System\n\n";
	// user account to login
    do {
         cout << "\nEnter user name and password for login\n\n";
        cout << "Enter user name: ";
        cin >> username;
        cout << "Enter password: ";
        cin >> password;

        if ((username == "Jamila") || (username == "Shanza") || (username == "Aleeza")) {
            if (password == "12345") {
                cout << "\n\n\n\n\t\tLoading.....";
                cout << "\n\n\t\t";
                for (int z = 0; z <= 15; z++) {
                    cout << a;
                    Sleep(150);
                }
                cout<<endl;
                cout << "Login successful!\n";
                break;
            } else {
                cout << "Invalid username or password. Please try again.\n";
            }
        } else {
            cout << "Invalid username or password. Please try again.\n";
        }
    } while (true);


    loadDataFromFile();
  
    int choice;
   
    do{
        cout << "\t\t=================================\n";
        cout << "\t\t=== Bank Management System===\n";
        cout << "\t\t=================================\n";
        cout << "\t\t1. Create Account\n";
        cout << "\t\t2. Update Account\n";
        cout << "\t\t3. Deposit\n";
        cout << "\t\t4. Withdraw\n";
        cout << "\t\t5. Display All Accounts\n";
        cout << "\t\t6. Load Accounts from File\n";
        cout << "\t\t7. Save Accounts to File\n";
        cout << "\t\t8. Delete Account\n";
        cout << "\t\t9. Generate The Receipt\n";
        cout << "\t\t10. Money Transfer (In-Between Accounts)\n";
        cout << "\t\t11. Exit!\n";
        cout << "\t\t=================================\n";
        cout << "\t\tEnter your choice: ";
        cin >> choice;

       switch (choice) {
            case 1:
               
                createAccount();
                break;
            case 2: {
     
                int accNum;
                cout << "Enter account number to update: ";
                cin >> accNum;
                updateAccount(accNum);
                break;
            }
            case 3: {
              
                int accNum;
                double amount;
                cout << "Enter account number to deposit: ";
                cin >> accNum;
                cout << "Enter amount to deposit: ";
                cin >> amount;
                deposit(accNum, amount);
                break;
            }
            case 4: {
               
                int accNum;
                double withdrawAmt;
                cout << "Enter account number to withdraw from: ";
                cin >> accNum;
                cout << "Enter amount to withdraw: ";
                cin >> withdrawAmt;
                withdraw(accNum, withdrawAmt);
                break;
            }
            case 5:
               
                displayAllAccounts();
                break;
            case 6:
                loadDataFromFile();
                break;
            case 7:
                saveDataToFile();
                break;
            case 8: {
               
                int accNum;
                cout << "Enter account number to delete: ";
                cin >> accNum;
                deleteAccount(accNum);
                break;
            }
          case 9: {
              
                int accNum;
                double amount;
                cout << "Enter account number: ";
                cin >> accNum;
                cout << "Enter transaction type (e.g., Deposit, Withdrawal): ";
                string transType;
                cin.ignore(); // Ignore the newline character
                getline(cin, transType);
                cout << "Enter amount: ";
                cin >> amount;
                generateReceipt(accNum, transType, amount);
                break;
            }
            case 10: {
               
                int fromAcc, toAcc;
                double amount;
                cout << "Enter source account number: ";
                cin >> fromAcc;
                cout << "Enter destination account number: ";
                cin >> toAcc;
                cout << "Enter amount to transfer: ";
                cin >> amount;
                transfer(fromAcc, toAcc, amount);
                break;
            }
            case 11:{
             cout << "Exiting the program.\n";
                break;
			}
   
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 11);

    return 0;
}
