#include <cstring>
#include <fstream>
#include <iostream>
#include <ctime>
using namespace std;

struct account_t {
    int id;
    char name[200];
    char username[200];
    char password[200];
    double balance;
    bool isVIP;
    int accountNumber;

    void RandomAccountNumber() {
        int min = 1000, max = 9000;
        accountNumber = (rand() % (max - min + 1)) + min;

    }
    void VIP_account() {

        if (balance >= 1000) {
            isVIP = 1;
        }
        else {
            isVIP = 0;
        }


    }

};
// struct for to limit users data
struct bank_t {
    // counter for count users
    int account_count;
    // number of users saved in the file
    account_t accounts[20];
};

const string account_t_file = "bank_managment_system.dat";
// start up menu
void check() {
    cout << "======================" << endl;
    cout << " 1. Admin : " << endl;
    cout << " 2. Client : " << endl;
    cout << " 3. Create new account : " << endl;
    cout << " 4. Exit :" << endl;
    cout << "======================" << endl;
}
// function for cin the users informtion
account_t createAccounts() {
    account_t b;
    string tmp1, tmp2, tmp3;
    cout << "enter your id:" << endl;
    cin >> b.id;

    cout << "enter your name:" << endl;
    cin >> tmp1;
    strncpy_s(b.name, tmp1.c_str(), 200);

    cout << "enter your username:" << endl;
    cin >> tmp2;
    strncpy_s(b.username, tmp2.c_str(), 200);

    cout << "enter your password:" << endl;
    cin >> tmp3;
    strncpy_s(b.password, tmp3.c_str(), 200);

    cout << "enter your balance:" << endl;
    cin >> b.balance;
    b.RandomAccountNumber();
    b.VIP_account();
    

    return b;
}



void printData(account_t& b) {


    cout << " ( " << " printing " << " ) " << endl;
    cout << "=========================================================" << endl;
    cout << "client id : " << b.id << endl;
    cout << "client name : " << b.name << endl;
    cout << "client username : " << b.username << endl;
    cout << "client password : " << b.password << endl;
    cout << "client balance : " << b.balance << endl;
    cout << "client account number : " << b.accountNumber << endl;
    cout << "client isVip : " << b.isVIP << endl;
    cout << "=========================================================" << endl;
}



// function to print all users data saved in the file 
void print_all_accounts(bank_t& bank) {
    for (int i = 0; i < bank.account_count; i++) {
        printData(bank.accounts[i]);
    }
}


void saveBankToFile(bank_t b) {
    cout << "saving to file" << endl;
    fstream output;
    output.open(account_t_file, ios::binary | ios::out);
    output.write(reinterpret_cast<char*>(&b), sizeof(b));
    output.close();
    cout << "Information Saved Successfuly :" << endl;

}


void loadData(bank_t& bank) {

    fstream read;
    read.open(account_t_file, ios::in | ios::binary);
    if (!read) {
        return;
    }
    read.read(reinterpret_cast<char*>(&bank), sizeof(bank));
    read.close();

}

void viewAccounts(bank_t& temp) {

    print_all_accounts(temp);

}
// function to print all VIP accounts
void viewVipAccounts(bank_t& vip) {

    for (int i = 0; i < vip.account_count; i++) {
        if (vip.accounts[i].isVIP == 1) {
            printData(vip.accounts[i]);

        }
        else {
            cout << "there is no VIP accounts : " << endl;
        }
    }






}


void search_client(bank_t& temp) {

    string  name;
    int accountn;
    cout << "enter client name :" << endl;
    cin >> name;
    cout << "Enter client account number : " << endl;
    cin >> accountn;

    for (int i = 0; i < temp.account_count; i++) {
        if (strcmp(name.c_str(), temp.accounts[i].name) == 0 && accountn == temp.accounts[i].accountNumber) {
            printData(temp.accounts[i]);
            return;
        }


    }

    cout << "user not found" << endl;

}

void update_client_information(bank_t& temp) {

    string username, password;

    cout << "Enter client username: " << endl;
    cin >> username;
    cout << "Enter client password: " << endl;
    cin >> password;

    for (int i = 0; i < temp.account_count; i++) {
        if (strcmp(username.c_str(), temp.accounts[i].username) == 0 && strcmp(password.c_str(), temp.accounts[i].password) == 0) {

            printData(temp.accounts[i]);
            int options = 0;
            while (options != 5) {
                cout << "============================" << endl;
                cout << " 1. client id : " << endl;
                cout << " 2. client name : " << endl;
                cout << " 3. client username : " << endl;
                cout << " 4. client password : " << endl;
                cout << " 5. end : " << endl;
                cout << "============================" << endl;
                cin >> options;
                if (options == 1) {
                    int newID;
                    cout << " enter new id : " << endl;
                    cin >> newID;
                    temp.accounts[i].id = newID;
                }
                else if (options == 2) {
                    string newname;
                    cout << " enter new name : " << endl;
                    cin >> newname;
                    strncpy_s(temp.accounts[i].name, newname.c_str(), 200);
                }
                else if (options == 3) {
                    string newusername;
                    cout << " enter new username : " << endl;
                    cin >> newusername;
                    strncpy_s(temp.accounts[i].username, newusername.c_str(), 200);
                }
                else if (options == 4) {
                    string newpassword;
                    cout << " enter new password : " << endl;
                    cin >> newpassword;
                    strncpy_s(temp.accounts[i].password, newpassword.c_str(), 200);
                }
                printData(temp.accounts[i]);
            }
            return;
        }

    }
    cout << "user not found" << endl;
}











void adminOptions() {

    int options = 0;
    bank_t b;

    while (options != 5) {
        cout << "======================" << endl;
        cout << " 1. Display all accounts : " << endl;
        cout << " 2. Display all VIP accounts : " << endl;
        cout << " 3. Search for a Client : " << endl;
        cout << " 4. Update Client information : " << endl;
        cout << " 5. end : " << endl;
        cout << "======================" << endl;
        cin >> options;

        if (options == 1) {
            loadData(b);
            viewAccounts(b);
        }
        else if (options == 2) {
            loadData(b);
            viewVipAccounts(b);

        }

        else if (options == 3) {
            loadData(b);
            search_client(b);
        }
        else if (options == 4) {
            loadData(b);
            update_client_information(b);
            saveBankToFile(b);
        }
        else if (options > 5) {
            cout << "Invalid option :" << endl;
        }

    }
}

void isAdminLogin() {

    string n1, n2;
    cout << "enter your username:" << endl;
    cin >> n1;

    cout << "enter your password:" << endl;
    cin >> n2;

    if (n1 == "admin" && n2 == "admin123") {

        adminOptions();
    }
    else {
        cout << "login failed" << endl;
    }
}

void add_account_to_bank(account_t acc, bank_t& bank) {
    // make a function to set count when option is create new account
    bank.accounts[bank.account_count] = account_t{ acc };
    bank.account_count++;

}


void clientoptions() {

    cout << "======================" << endl;
    cout << " 1. deposit :" << endl;
    cout << " 2. withdraw : " << endl;
    cout << "======================" << endl;

}








void isClientLogin(bank_t& temp) {

    string username, password;

    cout << "Enter client username: " << endl;
    cin >> username;
    cout << "Enter client password: " << endl;
    cin >> password;

    for (int i = 0; i < temp.account_count; i++) {

        if (strcmp(username.c_str(), temp.accounts[i].username) == 0 && strcmp(password.c_str(), temp.accounts[i].password) == 0) {
            int options;
            cout << "==========================" << endl;
            cout << "Client balance: " << temp.accounts[i].balance << endl;
            cout << "Enter your option (1 for deposit and 2 for withdraw) : " << endl;
            clientoptions();

            cin >> options;

            if (options == 1) {
                double value;
                cout << "Enter the amount : " << endl;
                cin >> value;
                temp.accounts[i].balance += value;
                cout << "your new balance is : " << temp.accounts[i].balance << endl;

            }
            else if (options == 2) {
                double value2;
                cout << "Enter the amount : " << endl;
                cin >> value2;
                if (value2 <= temp.accounts[i].balance) {
                    temp.accounts[i].balance -= value2;
                    cout << "your new balance is : " << temp.accounts[i].balance << endl;
                }
                else {
                    cout << "No enough money in your account :" << endl;
                }

            }
            else {
                cout << "Invalid input !" << endl;
            }

            return;
        }
    }

    cout << "User not found" << endl;
}









int main() {
    int firstoption;

    bank_t bank{};
    bank.account_count = 0;
    account_t account{};
    do {
        // start menu
        check();

        cin >> firstoption;
        if (firstoption == 1) {
            // admin options
            isAdminLogin();
        }

        else if (firstoption == 2) {

            // Client options
            loadData(bank);
            isClientLogin(bank);
            saveBankToFile(bank);

        }
        else if (firstoption == 3) {
            // load bank from file
            loadData(bank);

            // take input and add new account to bank
            add_account_to_bank(createAccounts(), bank);




            // save bank to file
            saveBankToFile(bank);
        }



    } while (firstoption != 4);


    return 0;
}

