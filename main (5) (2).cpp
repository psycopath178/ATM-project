#include <iostream>
#include <conio.h>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>
#define MAX 50
using namespace std;
//Improvement: Potential one user multiple accounts
//Changes: JSON format of saving
//input error
//
struct UserTransaction
{
    double withdrawAmount;
    double depositAmount;
    string TransferName;
    double amountTransfer;
};
struct ListInformation
{
    UserTransaction transactionhistory[MAX];
    int userAccountNumber;
    string userAccountName;
    string userBirthday;
    string userContactNumber;
    double userInitialDeposit;
    string userPinCode;
    int transferhistory =-1;
    int withdrawhistory =-1;
    int deposithistory =-1;
};
class ATMMachine
{
protected:
    const int CYPHERMOVE = 120;
    int locate(int accountNumber);
    int yearAccountNumber = 25001;
public:
    //TRANSACTION
    ListInformation userinfo[MAX];
    int userNumber;
    int CurrentUser = 0;
    void methodBalanceInquiry();
    void methodWithdraw(double withdrawAmount);
    void methodDeposit(double depositAmount);
    void methodFundTransfer(int tranferNumber);
    void methodChangePinCode(string changepin);
    void methodViewDetails();
    void methodViewHistory();
    void methodInitialize();
    //SAVING FILES
    void methodSaveRecordforUser();
    void methodOpenRecordforUser();
    //REGISTER
    void methodRegisterAccount(ListInformation Details);
    string methodMakePassword();
    string methodEncryptUserAccount(string EncrypUser);
    string methodDecryptUserAccount(string DecryptUser);
    int methodSwitchUserAccount(int switchnumber);
    int methodGenerateAccountNumber();
    //MENUS
    int methodRegistrationMenu();
    int methodTransactionMenu();
    void methodLogInMenu();
    void methodnoDataBase();
    int methodMenunoDataBase();
    //LOG IN
    int methodcheckLogin(string pinCode);
};
int main()
{
    ATMMachine usertime;
    ListInformation data;
    UserTransaction userhistory;
    string changepin;
    string fundtransfer;
    char number;
    usertime.methodInitialize();
    usertime.methodOpenRecordforUser();
    if(usertime.userNumber == -1)
    {
        usertime.methodnoDataBase();
    }
    else
        usertime.methodLogInMenu();
    while(true)
    {
        system("cls");
        cout<<left<<setw(20)<<"User Name: "<<usertime.userinfo[usertime.CurrentUser].userAccountName<<endl;
        cout<<left<<setw(20)<<"Account Number: "<<usertime.userinfo[usertime.CurrentUser].userAccountNumber<<endl;
        cout<<"\n";
        switch(usertime.methodTransactionMenu())
        {
            case 1:
                system("cls");
                cout<<"===========================================\n";
                cout<<"              BALANCE INQUIRY\n";
                cout<<"===========================================\n\n";
                usertime.methodBalanceInquiry();
                system("pause");
                break;
            case 2:
                system("cls");
                cout<<"===========================================\n";
                cout<<"              WITHDRAW OPTION\n";
                cout<<"===========================================\n\n";
                cout<<"Enter the amount to Withdraw:\t";
                cin>>userhistory.withdrawAmount;
                usertime.methodWithdraw(userhistory.withdrawAmount);
                system("pause");
                break;
            case 3:
                system("cls");
                cout<<"===========================================\n";
                cout<<"               DEPOSIT OPTION\n";
                cout<<"===========================================\n\n";
                cout<<"Enter the amount to Deposit:\t";
                cin>>userhistory.depositAmount;
                usertime.methodDeposit(userhistory.depositAmount);
                system("pause");
                break;
            case 4:
                system("cls");
                cout<<"===================================================\n";
                cout<<"                 FUND TRANSFER OPTION\n";
                cout<<"===================================================\n\n";
                fundtransfer = "";
                cout<<"Enter The Account Number to make transfer: ";
                while(fundtransfer.length() != 5)
                {
                        number = getch();
                        if (number >= '0' && number <= '9')
                        {
                            fundtransfer.push_back(number);
                            cout<<number;
                        }
                        else if (number == '\b')
                        { // Handle backspace
                            if (!fundtransfer.empty())
                            {
                                cout << "\b \b"; // Erase the last '*'
                                fundtransfer.pop_back();
                            }
                        }
                }
                data.userAccountNumber = stoi(fundtransfer);
                usertime.methodFundTransfer(data.userAccountNumber);
                system("pause");
                break;
            case 5:
                system("cls");
                cout<<"===========================================\n";
                cout<<"             ACCOUNT DETAILS\n";
                cout<<"===========================================\n\n";
                usertime.methodViewDetails();
                system("pause");
                break;
            case 6:
                system("cls");
                cout<<"===========================================\n";
                cout<<"           CHANGE PASSCODE OPTION\n";
                cout<<"===========================================\n\n";
                cout<<"Enter your Pin Code:\t\t";
                changepin = usertime.methodMakePassword();
                usertime.methodChangePinCode(changepin);
                cout<<"\n";
                system("pause");
                break;
            case 7:
                system("cls");
                cout<<"\nLOADING...\n"<<endl;
                system("pause");
                system("cls");
                cout<<"===========================================\n";
                cout<<"           TRANSACTIONS HISTORY\n";
                cout<<"===========================================\n\n";
                usertime.methodViewHistory();
                system("pause");
                break;
            case 8:
                cout<<"SAVING...\n"<<endl;
                usertime.methodSaveRecordforUser();
                usertime.methodLogInMenu();
                //system("pause");
                break;
            default:
                system("pause");
                break;
        }
    }
    return 0;
}
void ATMMachine::methodnoDataBase()
{
    ListInformation data;
    string userpin;
    string checkuserpin;
    string switchacc;
    string birthdayStr;
    int birthMonth, birthDay, birthYear;
    char number;
    string phoneNumber;
    int flag =0;
    int Security = 0;
    int age = 0;
    while(true)
    {
        system("cls");
        switch(methodMenunoDataBase())
        {
            case 1:
                flag = 0;
                system("cls");
                cout<<"===========================================\n";
                cout<<"          ACCOUNT REGISTRATION MENU\n";
                cout<<"===========================================\n\n";
                cout<<"Enter Your Name:\t";
                cin.ignore();
                getline(cin, data.userAccountName);
                for(int i = 0; i<=userNumber; i++)
                {
                    if(data.userAccountName == userinfo[i].userAccountName)
                        flag = -1;
                }
                if(flag <0)
                {
                    cout<<"There are already existing account under this name:\t"<<data.userAccountName<<endl;
                    system("pause");
                }
                else
                {
                    cout<<"Enter your Age:\t\t";
                    cin>>age;
                    if(age<18)
                    {
                        cout<<"You are Underage "<<endl;
                        system("pause");
                    }
                    else
                    {
                        do
                        {
                            cout<<"Enter Your Birthday (MM-DD-YYYY):\t";
                            cin.ignore();
                            getline(cin, birthdayStr);

                            replace (birthdayStr.begin(), birthdayStr.end(), '-', ' ');
                            stringstream ss(birthdayStr);
                            ss >> birthMonth >> birthDay >> birthYear;
                        } while (!(birthMonth >= 1 && birthMonth <= 12 && birthDay >= 1 && birthDay <=31 && birthYear <=2025));

                        //Get currnt date
                        time_t t = time(0);
                        tm* now = localtime(&t);
                        int currentYear = now->tm_year + 1900;
                        int currentMonth = now->tm_mon + 1;
                        int currentDay = now->tm_mday;
                        //cout<<currentMonth<<" "<<currentDay<<" "<<currentYear;
                        //calculate age
                        int realAge = currentYear - birthYear;
                        if(currentMonth < birthMonth || (currentMonth == birthMonth && currentDay < birthDay))
                            realAge--; //bday not yet occured

                        //validate age match
                        if (realAge != age || realAge < 18)
                        {
                            cout<<"Age does not match the birthday"<<endl;
                            system("pause");
                            break;
                        }
                        data.userBirthday = to_string(birthMonth) + "/" + to_string(birthDay) + "/" + to_string(birthYear);
                    phoneNumber = "";
                    cout<<"Enter Your Contact Number:\t";
                    while(phoneNumber.length() != 11)
                    {
                        number = getch();
                        if (number >= '0' && number <= '9')
                        {
                            phoneNumber.push_back(number);
                            cout<<number;
                        }
                        else if (number == '\b')
                        { // Handle backspace
                            if (!phoneNumber.empty())
                            {
                                cout << "\b \b"; // Erase the last '*'
                                phoneNumber.pop_back();
                            }
                        }
                    }
                    data.userContactNumber = phoneNumber;
                    cout<<"\n";
                    do
                    {
                        cout<<"Enter Amount for Initial Deposit (Minumin 5000):\t";
                        cin>>data.userInitialDeposit;
                        cin.ignore();
                    }while(data.userInitialDeposit<5000);
                    do
                    {
                        cout<<"Enter your Pin Code:\t";
                        userpin = methodMakePassword();
                        cout<<"\nRe-Enter your Pin Code:\t";
                        checkuserpin = methodMakePassword();
                        if(userpin != checkuserpin)
                            cout<<"\nNot the same...Please enter Again"<<endl;
                    }while(userpin != checkuserpin);
                    data.userPinCode = methodEncryptUserAccount(userpin);//userpin;
                    data.userAccountNumber = methodGenerateAccountNumber();
                    cout<<"\nAccount Number:\t"<<data.userAccountNumber;
                    methodRegisterAccount(data);
                    methodSaveRecordforUser();
                    cout<<"\n";
                    system("pause");
                    return;
                }
                }
                break;
            case 2:
                exit(101);
                system("pause");
                break;
                break;
            default:
                break;
        }
    }
}
void ATMMachine::methodLogInMenu()
{
    ListInformation data;
    string userpin;
    string checkuserpin;
    string switchacc;
    string birthdayStr;
    int birthMonth, birthDay, birthYear;
    char number;
    string phoneNumber;
    int flag =0;
    int Security = 0;
    int age = 0;
    while(true)
    {
        system("cls");
        cout<<left<<setw(20)<<"User Name: "<<userinfo[CurrentUser].userAccountName<<endl;
        cout<<left<<setw(20)<<"Account Number: "<<userinfo[CurrentUser].userAccountNumber<<endl;
        cout<<"\n";

        switch(methodRegistrationMenu())
        {
            case 1:
                Security = -1;
                system("cls");
                cout<<"===========================================\n";
                cout<<"               LOG IN MENU\n";
                cout<<"===========================================\n\n";
                do
                {
                    Security++;
                    if(Security == 3)
                    {
                        cout<<"Limit Log-In Attempts Have Reached!"<<endl;
                        system("pause");
                        break;
                    }
                    cout<<"Enter your Password:\t";
                    data.userPinCode = methodMakePassword();
                }while(methodcheckLogin(data.userPinCode));
                if(Security < 3)
                {
                    system("pause");
                    return;
                }
                break;
            case 2:
                flag = 0;
                system("cls");
                cout<<"================================================================\n";
                cout<<"                     ACCOUNT REGISTRATION MENU\n";
                cout<<"================================================================\n\n";
                cout<<"Enter Your Name:\t\t\t\t ";
                cin.ignore();
                getline(cin, data.userAccountName);
                for(int i = 0; i<=userNumber; i++)
                {
                    if(data.userAccountName == userinfo[i].userAccountName)
                        flag = -1;
                }
                if(flag <0)
                {
                    cout<<"There are already existing account under this name: "<<data.userAccountName<<endl;
                    cout<<"\n";
                    system("pause");
                }
                else
                {
                    cout<<"Enter your Age:\t\t\t\t\t ";
                    cin>>age;
                    if(age<18)
                    {
                        cout<<"You are Underage "<<endl;
                        system("pause");
                    }
                    else
                    {
                        do
                        {
                            cout<<"Enter Your Birthday (MM-DD-YYYY):\t\t ";
                            cin.ignore();
                            getline(cin, birthdayStr);

                            replace (birthdayStr.begin(), birthdayStr.end(), '-', ' ');
                            stringstream ss(birthdayStr);
                            ss >> birthMonth >> birthDay >> birthYear;
                        } while (!(birthMonth >= 1 && birthMonth <= 12 && birthDay >= 1 && birthDay <=31 && birthYear <=2025));

                        //Get currnt date
                        time_t t = time(0);
                        tm* now = localtime(&t);
                        int currentYear = now->tm_year + 1900;
                        int currentMonth = now->tm_mon + 1;
                        int currentDay = now->tm_mday;
                        //cout<<currentMonth<<" "<<currentDay<<" "<<currentYear;
                        //calculate age
                        int realAge = currentYear - birthYear;
                        if(currentMonth < birthMonth || (currentMonth == birthMonth && currentDay < birthDay))
                            realAge--; //bday not yet occured

                        //validate age match
                        if (realAge != age || realAge < 18)
                        {
                            cout<<"Age does not match the birthday"<<endl;
                            system("pause");
                            break;
                        }
                        data.userBirthday = to_string(birthMonth) + "/" + to_string(birthDay) + "/" + to_string(birthYear);
                    phoneNumber = "";
                    cout<<"Enter Your Contact Number:\t\t\t ";
                    while(phoneNumber.length() != 11)
                    {
                        number = getch();
                        if (number >= '0' && number <= '9')
                        {
                            phoneNumber.push_back(number);
                            cout<<number;
                        }
                        else if (number == '\b')
                        { // Handle backspace
                            if (!phoneNumber.empty())
                            {
                                cout << "\b \b"; // Erase the last '*'
                                phoneNumber.pop_back();
                            }
                        }
                    }
                    data.userContactNumber = phoneNumber;
                    cout<<"\n";
                    do
                    {
                        cout<<"Enter Amount for Initial Deposit (Minumin 5000): ";
                        cin>>data.userInitialDeposit;
                        cin.ignore();
                    }while(data.userInitialDeposit<5000);
                    do
                    {
                        cout<<"Enter your Pin Code:\t\t\t\t ";
                        userpin = methodMakePassword();
                        cout<<"\nRe-Enter your Pin Code:\t\t\t\t ";
                        checkuserpin = methodMakePassword();
                        if(userpin != checkuserpin)
                            cout<<"\nNot the same...Please enter Again"<<endl;
                    }while(userpin != checkuserpin);
                    data.userPinCode = methodEncryptUserAccount(userpin);//userpin;
                    data.userAccountNumber = methodGenerateAccountNumber();
                    cout<<left<<setw(50)<<"\nAccount Number:  "<<data.userAccountNumber;
                    methodRegisterAccount(data);
                    methodSaveRecordforUser();
                    cout<<"\n\n";
                    system("pause");
                }
                }
                break;
            case 3:
                system("cls");
                cout<<"===========================================\n";
                cout<<"            SWITCH ACCOUNT MENU\n";
                cout<<"===========================================\n\n";
                switchacc = "";
                cout<<"Enter the Account Number to switch: ";
                while(switchacc.length() != 5)
                {
                        number = getch();
                        if (number >= '0' && number <= '9')
                        {
                            switchacc.push_back(number);
                            cout<<number;
                        }
                        else if (number == '\b')
                        { // Handle backspace
                            if (!switchacc.empty())
                            {
                                cout << "\b \b"; // Erase the last '*'
                                switchacc.pop_back();
                            }
                        }
                }
                cout<<"\n";
                data.userAccountNumber = stoi(switchacc);
                if(userinfo[CurrentUser].userAccountNumber ==data.userAccountNumber)
                {
                    cout<<"\nYou cannot make switch to your own account"<<endl;
                    cout<<"\n";
                    system("pause");
                    break;
                }
                if(methodSwitchUserAccount(data.userAccountNumber) < 0)
                    cout<<"\nAccount Number is Not Found\n";
                cout<<"\n";
                system("pause");
                break;
            case 4:
                exit(101);
                system("pause");
                break;
            default:
                cout<<"You didn't choose from 1-4"<<endl;
                system("pause");
                break;
        }
   }
}
void ATMMachine::methodInitialize()
{
    userNumber = -1;
}
int ATMMachine::methodcheckLogin(string pinCode)
{
    string userpin = methodDecryptUserAccount(userinfo[CurrentUser].userPinCode);
    if(pinCode != userpin)
    {
        cout<<"\nWRONG PASSWORD"<<endl;
        return 1;
    }
    cout<<"\n\nENTERING...\n"<<endl;
    return 0;
}
void ATMMachine::methodBalanceInquiry()
{
    cout<<left<<setw(20)<<"User Name: "<<userinfo[CurrentUser].userAccountName<<endl;
    cout<<left<<setw(20)<<"Account Number: "<<userinfo[CurrentUser].userAccountNumber<<endl;
    cout<<left<<setw(20)<<"Balance: "<<userinfo[CurrentUser].userInitialDeposit<<endl;
    cout<<"\n";
}
void ATMMachine::methodWithdraw(double withdrawAmount)
{
    if(userinfo[CurrentUser].userInitialDeposit - withdrawAmount>0 && withdrawAmount > 0)
    {
        userinfo[CurrentUser].withdrawhistory++;
        userinfo[CurrentUser].userInitialDeposit -= withdrawAmount;
        userinfo[CurrentUser].transactionhistory[userinfo[CurrentUser].withdrawhistory].withdrawAmount = withdrawAmount;
        cout<<left<<setw(32)<<"New Balance: "<<userinfo[CurrentUser].userInitialDeposit<<endl;
    }
    else
    {
        cout<<"Not Valid Amount to Withdraw"<<endl;
        cout<<"\n";
        return;
    }
    cout<<"\n";
}
void ATMMachine::methodDeposit(double depositAmount)
{
    if(depositAmount > 0 && depositAmount <=50000)
    {
        userinfo[CurrentUser].deposithistory++;
        userinfo[CurrentUser].userInitialDeposit += depositAmount;
        userinfo[CurrentUser].transactionhistory[userinfo[CurrentUser].deposithistory].depositAmount = depositAmount;
        cout<<left<<setw(32)<<"New Balance: "<<userinfo[CurrentUser].userInitialDeposit<<endl;
    }
    else
    {
        cout<<"Not Valid Amount to Deposit"<<endl;
        cout<<"\n";
        return;
    }
    cout<<"\n";
}
void ATMMachine::methodFundTransfer(int tranferNumber)
{
    double amount;
    if(userinfo[CurrentUser].userAccountNumber ==tranferNumber)
    {
        cout<<"\nYou cannot make transfer to your own account"<<endl;
        cout<<"\n";
        return;
    }
    int position = locate(tranferNumber);
    if(position<0)
    {
        cout<<"\nAccount Number is Not Found"<<endl;
        cout<<"\n";
        return;
    }
    else
    {
        do
        {
            cout<<"\nEnter the amount to transfer:\t\t   ";
            cin>>amount;
            if(userinfo[CurrentUser].userInitialDeposit - amount < 0)
            {
                cout<<"\nNot enought Funds to Transfer";
            }
        }while(userinfo[CurrentUser].userInitialDeposit - amount < 0);
        userinfo[CurrentUser].transferhistory++;
        userinfo[CurrentUser].userInitialDeposit -= amount;
        userinfo[position].userInitialDeposit += amount;
        userinfo[CurrentUser].transactionhistory[userinfo[CurrentUser].transferhistory].TransferName = userinfo[position].userAccountName;
        userinfo[CurrentUser].transactionhistory[userinfo[CurrentUser].transferhistory].amountTransfer = amount;
        cout<<"Succesfully transfer to "<<userinfo[position].userAccountName<<" the amount of "<< amount<<endl;
    }
    cout<<"\n";
}
int ATMMachine::locate(int accountNumber)
{
    for(int i =0; i<=userNumber;i++)
    {
        if(userinfo[i].userAccountNumber == accountNumber)
            return i;
    }
    return -1;
}
void ATMMachine::methodViewDetails()
{
    cout<<left<<setw(20)<<"User: "<<userinfo[CurrentUser].userAccountName<<endl;
    cout<<left<<setw(20)<<"Account Number: "<<userinfo[CurrentUser].userAccountNumber<<endl;
    cout<<left<<setw(20)<<"Birthday: "<<userinfo[CurrentUser].userBirthday<<endl;
    cout<<left<<setw(20)<<"Contact Number: "<<userinfo[CurrentUser].userContactNumber<<endl;
    cout<<left<<setw(20)<<"Initial Deposit: "<<userinfo[CurrentUser].userInitialDeposit<<endl;
    cout<<left<<setw(20)<<"Pin Code: "<<methodDecryptUserAccount(userinfo[CurrentUser].userPinCode)<<endl;
    cout<<"\n";
}
void ATMMachine::methodChangePinCode(string changepin)
{
    string userpin;
    string checkuserpin;
    if(changepin != methodDecryptUserAccount(userinfo[CurrentUser].userPinCode))
    {
        cout<<"\nInvalid Pin Code\n";
        return;
    }
    else
    {
        do
        {
            cout<<"\nEnter your New Pin Code:\t";
            userpin = methodMakePassword();
            cout<<"\nRe-Enter your New Pin Code:\t";
            checkuserpin = methodMakePassword();
            cout<<"\n";
            if(userpin != checkuserpin)
                cout<<"\nNot the same...Please enter Again";
        }while(userpin != checkuserpin);
        userinfo[CurrentUser].userPinCode = methodEncryptUserAccount(userpin);
    }
}
void ATMMachine::methodViewHistory()
{
    cout<<"Withdraw Record:"<<endl;
    for(int i = 0; i <= userinfo[CurrentUser].withdrawhistory; i++)
    {
        cout << i + 1 << ".)\t" << userinfo[CurrentUser].transactionhistory[i].withdrawAmount << endl;
    }

    cout<<"\nDeposit Record:"<<endl;
    for(int j = 0; j <= userinfo[CurrentUser].deposithistory; j++)
    {
        cout << j + 1 << ".)\t" << userinfo[CurrentUser].transactionhistory[j].depositAmount << endl;
    }

    cout<<"\nFund Transfer Record:"<<endl;
    for(int l = 0; l <= userinfo[CurrentUser].transferhistory; l++)
    {
        cout << l + 1 << ".)\t" << userinfo[CurrentUser].transactionhistory[l].TransferName
             << ", " << userinfo[CurrentUser].transactionhistory[l].amountTransfer << endl;
    }
    cout<<"\n";
}
string ATMMachine::methodMakePassword()
{
    string pincode="";
    char ch;
    while(pincode.length()!=6)
    {
        ch=getch();
        if(ch==13)
        {
           break;
        }
        else if (ch >= '0' && ch <= '9') { // Only allow numeric characters
            pincode.push_back(ch);
            cout<<"*";
             // Print * for each valid input
        } else if (ch == '\b') { // Handle backspace
            if (!pincode.empty()) {
                cout << "\b \b"; // Erase the last '*'
                pincode.pop_back();
            }
        }
    }
    return pincode;
}
void ATMMachine::methodRegisterAccount(ListInformation Details)
{
    userinfo[userNumber] = Details;
}
string ATMMachine::methodEncryptUserAccount(string EncrypUser)
{
    for (int i = 0;i<EncrypUser.size();i++)
        EncrypUser[i]=EncrypUser[i] + CYPHERMOVE;
    return EncrypUser;
}
string ATMMachine::methodDecryptUserAccount(string DecryptUser)
{
    for (int i = 0;i<DecryptUser.size();i++)
        DecryptUser[i]=DecryptUser[i] - CYPHERMOVE;
    return DecryptUser;
}
int ATMMachine::methodGenerateAccountNumber()
{
    userNumber++;
    return yearAccountNumber + userNumber;
}
int ATMMachine::methodSwitchUserAccount(int switchnumber)
{

    int position = locate(switchnumber);
    if(position<0)
        return -1;
    return CurrentUser = position;
}
int ATMMachine::methodMenunoDataBase()
{
    int choose;
    cout<<"1. Register New Account"<<endl;
    cout<<"2. EXIT"<<endl;
    cout<<"Enter your Choice:\t";
    cin>>choose;
    if(cin.fail())
    {
        cout << "Input error: you did not enter a number!" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return choose;
}
int ATMMachine::methodRegistrationMenu()
{
    int choose;
    cout<<"1. LOG IN"<<endl;
    cout<<"2. Register New Account"<<endl;
    cout<<"3. Switch Account"<<endl;
    cout<<"4. EXIT"<<endl;
    cout<<"Enter your Choice:\t";
    cin>>choose;
    if(cin.fail())
    {
        cout << "Input error: you did not enter a number!" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return choose;
}
int ATMMachine::methodTransactionMenu()
{
    int choose;
    cout<<"1. BALANCE INQUIRY"<<endl;
    cout<<"2. WITHDRAW"<<endl;
    cout<<"3. DEPOSIT"<<endl;
    cout<<"4. FUND TRANSFER"<<endl;
    cout<<"5. VIEW DETAILS"<<endl;
    cout<<"6. CHANGE PIN CODE"<<endl;
    cout<<"7. VIEW HISTORY"<<endl;
    cout<<"8. LOG OUT"<<endl;
    cout<<"Enter your Choice:\t";
    cin>>choose;
    if(cin.fail())
    {
        cout << "\nInput error: you did not enter a number!" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return choose;
}
void ATMMachine::methodSaveRecordforUser()
{
    ofstream fw("D:\\2025 DSA\\proj.txt", ios::trunc); // still overwrite to avoid duplicates

    if (!fw) {
        cout << "FILE ERROR";
        return;
    }

    for (int i = 0; i <= userNumber; i++) {
        // Save basic user details
        fw << userinfo[i].userAccountName << ',' << userinfo[i].userAccountNumber << ',' << userinfo[i].userBirthday << ','
           << userinfo[i].userContactNumber << ',' << userinfo[i].userInitialDeposit << ',' << userinfo[i].userPinCode << '\n';

        // Save transactions
        fw << "Withdraw:";
        for (int j = 0; j <= userinfo[i].withdrawhistory; j++) {
            fw << userinfo[i].transactionhistory[j].withdrawAmount;
            if (j != userinfo[i].withdrawhistory) fw << ',';
        }

        fw << "\nDeposit:";
        for (int j = 0; j <= userinfo[i].deposithistory; j++) {
            fw << userinfo[i].transactionhistory[j].depositAmount;
            if (j != userinfo[i].deposithistory) fw << ',';
        }

        fw << "\nTransfer:";
        for (int j = 0; j <= userinfo[i].transferhistory; j++) {
            fw << userinfo[i].transactionhistory[j].TransferName << ','
               << userinfo[i].transactionhistory[j].amountTransfer;
            if (j != userinfo[i].transferhistory) fw << ',';
        }

        fw << '\n'; // End of this user
    }

    fw.close();
}
void ATMMachine::methodOpenRecordforUser()
{
    ifstream fr;
    while(true)
    {
        fr.open("D:\\2025 DSA\\proj.txt");
        if(fr.is_open())
            break;
        cout << "PLEASE INSERT CARD"<<endl;
        system("pause");
        //exit(101);
        //return;
    }
    ListInformation read;
    string line;
    while (getline(fr, line)) {
        if (line.empty())
            continue;

        // Parse user details
        userNumber++;
        stringstream ss(line);
        string actNum, money;

        getline(ss, read.userAccountName, ',');
        getline(ss, actNum, ',');
        getline(ss, read.userBirthday, ',');
        getline(ss, read.userContactNumber, ',');
        getline(ss, money, ',');
        getline(ss, read.userPinCode);

        read.userAccountNumber = stoi(actNum);
        read.userInitialDeposit = stod(money);

        read.withdrawhistory = -1;
        read.deposithistory = -1;
        read.transferhistory = -1;

        // Withdraw Line
        if (getline(fr, line)) {
            if (line.find("Withdraw:") == 0) {
                string withdraws = line.substr(9); // Skip "Withdraw:"
                if (!withdraws.empty()) {
                    stringstream ws(withdraws);
                    string amount;
                    while (getline(ws, amount, ',')) {
                        read.withdrawhistory++;
                        read.transactionhistory[read.withdrawhistory].withdrawAmount = stod(amount);
                    }
                }
            }
        }

        // Deposit Line
        if (getline(fr, line)) {
            if (line.find("Deposit:") == 0) {
                string deposits = line.substr(8); // Skip "Deposit:"
                if (!deposits.empty()) {
                    stringstream ds(deposits);
                    string amount;
                    while (getline(ds, amount, ',')) {
                        read.deposithistory++;
                        read.transactionhistory[read.deposithistory].depositAmount = stod(amount);
                    }
                }
            }
        }

        // Transfer Line
        if (getline(fr, line)) {
            if (line.find("Transfer:") == 0) {
                string transfers = line.substr(9); // Skip "Transfer:"
                if (!transfers.empty()) {
                    stringstream ts(transfers);
                    string token;
                    while (getline(ts, token, ',')) {
                        string name = token;
                        if (getline(ts, token, ',')) {
                            read.transferhistory++;
                            read.transactionhistory[read.transferhistory].TransferName = name;
                            read.transactionhistory[read.transferhistory].amountTransfer = stod(token);
                        }
                    }
                }
            }
        }
        // Ensure future account numbers are unique
       // if (read.userAccountNumber >= yearAccountNumber) {
       //     yearAccountNumber = read.userAccountNumber + 1;
       // }
        methodRegisterAccount(read);
    }

    fr.close();
}

