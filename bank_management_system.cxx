#include <iostream>
#include <fstream>
using namespace std;

class Bank {
private:
    int accNo;
    string name;
    float balance;

public:
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        ofstream file("bank.txt", ios::app);

        file << accNo << endl;
        file << name << endl;
        file << balance << endl;

        file.close();

        cout << "\nAccount Created Successfully!\n";
    }

    void displayAccounts() {
        ifstream file("bank.txt");

        if (!file) {
            cout << "\nNo records found!\n";
            return;
        }

        cout << "\n--- Customer Records ---\n";

        while(file >> accNo) {
            file.ignore();
            getline(file,name);
            file >> balance;

            cout << "\nAccount Number: " << accNo;
            cout << "\nName: " << name;
            cout << "\nBalance: " << balance;
            cout << "\n--------------------";
        }

        file.close();
    }

    void deposit() {
        int search;
        float amount;
        bool found=false;

        cout<<"\nEnter Account Number: ";
        cin>>search;

        ifstream file("bank.txt");
        ofstream temp("temp.txt");

        while(file>>accNo){
            file.ignore();
            getline(file,name);
            file>>balance;

            if(accNo==search){
                cout<<"Enter amount to deposit: ";
                cin>>amount;

                balance += amount;

                found=true;

                cout<<"\nAmount Deposited!";
                cout<<"\nUpdated Balance: "<<balance;
            }

            temp<<accNo<<endl;
            temp<<name<<endl;
            temp<<balance<<endl;
        }

        file.close();
        temp.close();

        remove("bank.txt");
        rename("temp.txt","bank.txt");

        if(!found)
        cout<<"\nAccount not found!";
    }

    void withdraw() {
        int search;
        float amount;
        bool found=false;

        cout<<"\nEnter Account Number: ";
        cin>>search;

        ifstream file("bank.txt");
        ofstream temp("temp.txt");

        while(file>>accNo){
            file.ignore();
            getline(file,name);
            file>>balance;

            if(accNo==search){
                cout<<"Enter amount: ";
                cin>>amount;

                if(amount<=balance){
                    balance -= amount;

                    cout<<"\nWithdrawal Successful";
                    cout<<"\nRemaining Balance: "<<balance;
                }
                else{
                    cout<<"\nInsufficient Balance!";
                }

                found=true;
            }

            temp<<accNo<<endl;
            temp<<name<<endl;
            temp<<balance<<endl;
        }

        file.close();
        temp.close();

        remove("bank.txt");
        rename("temp.txt","bank.txt");

        if(!found)
        cout<<"\nAccount not found!";
    }
};

int main() {

    Bank b;

    int choice;

    do{
        cout<<"\n\n===== BANK MANAGEMENT SYSTEM =====";

        cout<<"\n1.Create Account";
        cout<<"\n2.Deposit";
        cout<<"\n3.Withdraw";
        cout<<"\n4.Display Records";
        cout<<"\n5.Exit";

        cout<<"\nEnter Choice: ";
        cin>>choice;

        switch(choice){

            case 1:
                b.createAccount();
                break;

            case 2:
                b.deposit();
                break;

            case 3:
                b.withdraw();
                break;

            case 4:
                b.displayAccounts();
                break;

            case 5:
                cout<<"\nThank You!";
                break;

            default:
                cout<<"\nInvalid Choice";
        }

    }while(choice!=5);

    return 0;
}