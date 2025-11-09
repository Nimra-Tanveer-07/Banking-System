#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;

class bankAdmin ;
class bankCustomer ;
//FIRST CLASS
class bankCustomer {
    private:
    int custId ; 
    char custName[32];
    char custPass[32];
    float balance ; 
    public:
    bankCustomer() ;
    int getID();
    void setCustomer( int id, char name[] , char pass[], float cash);
    void getCustomer();
    void deposit(float cash);
    void withdraw(float cash);
    void viewBalance();
    friend void addCustomer( bankCustomer &a );
    friend void viewCustomer( bankCustomer &a ,int id);
    friend void addBalance(bankCustomer &b);
    friend void remBalance(bankCustomer &b);
    friend void changeCustPass(bankCustomer &b );
};

bankCustomer::bankCustomer() {
    
    balance = 0.0 ;
}
int bankCustomer::getID(){
    return custId;
}
void bankCustomer::viewBalance(){
    cout<<"Current balance: "<<balance<<endl;
} 
void bankCustomer::deposit(float cash){
    balance+= cash ;
    cout<<"Deposited Successfully!"<<endl;
    cout<<"Total balance now: "<<balance<<endl;
}

void bankCustomer::withdraw(float cash){
    balance -= cash ;
    cout<<"Withdrew Successfully!"<<endl;
    cout<<"Remaining Balance Now: "<<balance<<endl;
}
void bankCustomer::setCustomer( int id , char name[] , char pass[], float cash){
    custId = id; 
    balance = cash;
    strcpy( custName, name);
    strcpy( custPass, pass);
}
void bankCustomer::getCustomer(){
    cout<<"________Customer Info_______ "<<endl;
    cout<<"Customer ID: "<<custId<<endl;
    cout<<"Customer Name: "<<custName<<endl;
    cout<<"Customer Password: "<<custPass<<endl;
    cout<<"Customer Balance: "<<balance<<endl;
}

//SECOND CLASS 
class bankAdmin {
    private:
    static int adminId ;
    char adminPass[32];
    char adminName[32];

    public:
    bankAdmin() ;
    void changePass();
    friend void changeCustPass(bankCustomer &b );
    void setAdmin( char name[] , char pass[]);
    void getAdmin();
    friend void addCustomer( bankCustomer &a );
    friend void viewCustomer( bankCustomer &a ,int id);
    friend void addBalance(bankCustomer &b);
    friend void remBalance(bankCustomer &b);
};
int bankAdmin::adminId = 0;
bankAdmin::bankAdmin() {
    adminId++ ;
}
void bankAdmin::changePass(){
    char oldPass[32];
    char newPass[32];

    cout<<"Enter Previous password to confirm: "<<endl;
    cin>>oldPass;
    cout<<"Enter New password: "<<endl;
    cin>>newPass;
    if( strcmp(oldPass, adminPass)==0){
        strcpy(adminPass, newPass);
        cout<<"Password changed successfully!"<<endl;
    } else {
        cout<<"Incorrect old password. Access denied!"<<endl;
    }
}
void changeCustPass( bankCustomer &b){
    char oldPass[32];
    char newPass[32];

    cout<<"Enter Previous password to confirm: "<<endl;
    cin>>oldPass;
    cout<<"Enter New password: "<<endl;
    cin>>newPass;
    if( strcmp(oldPass, b.custPass)==0){
        strcpy( b.custPass , newPass);
        cout<<"Password changed successfully!"<<endl;
    } else {
        cout<<"Incorrect old password. Access denied!"<<endl;
    }
}
void bankAdmin::setAdmin(char name[] ,char pass[]){
    
    strcpy( adminName, name);
    strcpy( adminPass , pass);
    ofstream file("admin.txt");
    if(!file){
        cout<<"Error Opening file!"<<endl;
        exit(1);
    }
    file<<"ID: "<<adminId<<endl;
    file<<"Name: "<<adminName<<endl;
    file<<"Password: "<<adminPass<<endl;
    
    file.close();
    cout<<"Admin Added to file!"<<endl;
}
void bankAdmin::getAdmin(){
    ifstream infile("admin.txt");
    if(!infile){
        cout<<"Error Opening file!"<<endl;
        exit(1);
    }
    infile>>adminId>>adminName>>adminPass;
    infile.close();
    cout<<"________Admin Info_______ "<<endl;
    cout<<"Admin ID: "<<adminId<<endl;
    cout<<"Admin Name: "<<adminName<<endl;
    cout<<"Admin Password: "<<adminPass<<endl;
}
void addCustomer( bankCustomer &a ) {
    cout<<"Enter id: "<<endl;
    cin>>a.custId;
    cout<<"Enter name: "<<endl;
    cin>>a.custName;
    cout<<"Enter Password: "<<endl;
    cin>>a.custPass;
    cout<<"Enter Balance: "<<endl;
    cin>>a.balance;

    ofstream file("customer.txt");
    if(!file){
        cout<<"Error Opening file!"<<endl;
        exit(1);
    }
    file<<"ID: "<<a.custId<<endl;
    file<<"Name: "<<a.custName<<endl;
    file<<"Password: "<<a.custPass<<endl;
    file<<"Balance: "<<a.balance<<endl;
    file.close();
    cout<<"Customer Added to file!"<<endl;

}
void viewCustomer(bankCustomer &a, int id) {

    ifstream infile("customer.txt");
    if(!infile){
        cout<<"Error Opening file!"<<endl;
        exit(1);
    }
    infile>>a.custId>>a.custName>>a.custPass>>a.balance;
    if(a.custId == id){
        cout<<"______ Customer info ______"<<endl;
        cout<<"Customer ID: "<<a.custId<<endl;
        cout<<"Customer Name: "<<a.custName<<endl;
        cout<<"Customer Password: "<<a.custPass<<endl;
        cout<<"Customer Balance: "<<a.balance<<endl;
    } else {
        cout<<"No user with such an id exists!"<<endl;
    }
}
void addBalance(bankCustomer &b) {
    float cash;
    cout << "Enter Balance to add: ";
    cin >> cash;
    b.balance += cash;
    cout << "Balance Updated Successfully!" << endl;
}
void remBalance(bankCustomer &b) {
    float cash;
    cout << "Enter Balance to withdraw: ";
    cin >> cash;
    b.balance -= cash;
    cout << "Balance withdrew Successfully!" << endl;
}


int main() {
    bankCustomer C1, C2;
    bankAdmin A1 ;
    
    int choice , choice1 , choice2 , custCh , adminCh;
    char Aname[32] , Apass[32];
    char Cname[32] , Cpass[32];
    float cash;
    do
    {
      cout<<"_____BANKING SYSTEM_____"<<endl;
    cout<<"Choose your Role: "<<endl;
    cout<<"1. Admin "<<endl;
    cout<<"2. Customer "<<endl;
    cout<<"3. exit "<<endl;
    cin>>choice ;
    if( choice == 1){
        do
        {
          
        cout<<"_____WELCOME ADMIN!_____"<<endl;
        cout<<"Choose one: "<<endl;
        cout<<"1. Log in."<<endl;
        cout<<"2. Back to Main Page."<<endl;
        cin>>choice1;
        switch (choice1)
        {
        case 1:
            cout<<"Enter name: "<<endl;
            cin>>Aname;
            cout<<"Enter Password: "<<endl;
            cin>>Apass;
            A1.setAdmin(Aname , Apass);
            A1.getAdmin();
            do
            {
                cout<<"_____Logged in success!_____"<<endl;
                cout<<"1. View Admin details."<<endl;
                cout<<"2. Change Own Password."<<endl;
                cout<<"3. Create a Customer's Account."<<endl;
                cout<<"4. View Customer's Details."<<endl;
                cout<<"5. Change a Customer's Password."<<endl;
                cout<<"6. Deposit a Customer's Balance."<<endl;
                cout<<"7. Withdraw a Customer's Balance."<<endl;
                cout<<"8. Go Back."<<endl;
                cout<<"Enter choice: "<<endl;
                cin>>adminCh;
                switch (adminCh)
                {
                case 1:
                    A1.getAdmin();
                    break;
                case 2: 
                    A1.changePass();
                    break;
                case 3: 
                    addCustomer(C1);
                    break;
                case 4: 
                    int i;
                    cout <<"Enter customer's id: "<<endl;
                    cin>>i;
                    viewCustomer(C1 , i);
                    break;
                case 5: 
                    cout <<"Enter customer's id: "<<endl;
                    cin>>i;
                    if( i == C1.getID())
                        changeCustPass(C1);
                    else if ( i== C2.getID())
                        changeCustPass(C2);
                    else 
                        cout<<"Id not found!"<<endl;
                    break;
                case 6: 
                    cout <<"Enter customer's id: "<<endl;
                    cin>>i;
                    if( i == C1.getID())
                        addBalance(C1);
                    else if ( i== C2.getID())
                        addBalance(C2);
                    else 
                        cout<<"Id not found!"<<endl;
                    break;
                case 7: 
                    cout <<"Enter customer's id: "<<endl;
                    cin>>i;
                    if( i == C1.getID())
                        remBalance(C1);
                    else if ( i== C2.getID())
                        remBalance(C2);
                    else 
                        cout<<"Id not found!"<<endl;
                    break;
                case 8: 
                    cout<<"Returning to Previous Page!"<<endl;
                    break;
                default:
                    cout<<"Invalid choice."<<endl;
                    break;
                }
                
            } while ( adminCh != 8);
            
            break;
        case 2: 
            cout<<"Returning to main menu!"<<endl;
            break;
        default:
            cout<<"Invalid Choice.";
        }
        } while (choice1 != 2);
        
    } else if( choice == 2){
        do
        {
          
        cout<<"_____WELCOME CUSTOMER!_____"<<endl;
        cout<<"Choose one: "<<endl;
        cout<<"1. Log in."<<endl;
        cout<<"2. Back to Main Page."<<endl;

        cin>>choice2;
        switch (choice2)
        {
            
        case 1:
            char Cname[32], Cpass[32];
            float cash;
            int id;
            cout<<"Enter id: "<<endl;
            cin>>id;
            cout<<"Enter name: "<<endl;
            cin>>Cname;
            cout<<"Enter Password: "<<endl;
            cin>>Cpass;
            cout<<"Enter Balance: "<<endl;
            cin>>cash;
            C1.setCustomer( id, Cname , Cpass , cash);
            C1.getCustomer();
            do
            {
                cout<<"_____Logged in success!_____"<<endl;
                cout<<"1. View your details."<<endl;
                cout<<"2. Deposit Balance."<<endl;
                cout<<"3. Withdraw Balance."<<endl;
                cout<<"4. View Balance."<<endl;
                cout<<"5. Go Back."<<endl;
                cin>>custCh;
                switch (custCh)
                {
                case 1:
                    C1.getCustomer();
                    break;
                case 2:
                    float Dcash;
                    cout<<"Enter cash: "<<endl;
                    cin>>Dcash;
                    C1.deposit( Dcash );
                    break;
                case 3: 
                    float Wcash;
                    cout<<"Enter cash: "<<endl;
                    cin>>Wcash;
                    C1.withdraw( Wcash );
                    break;
                case 4: 
                    C1.viewBalance();
                    break;
                case 5: 
                    cout<<"Returning to Previous Page!"<<endl;
                    break;
                default:
                    cout<<"Invalid choice."<<endl;
                    break;
                }
                
            } while ( custCh != 5);
            
            break;
        case 2: 
            cout<<"Returning to main menu!"<<endl;
            break;
        default:
            cout<<"Invalid Choice.";
        }
        } while (choice2 != 2);
        
    } else {
        cout<<"Exiting...."<<endl;

    }
     } while (choice != 3);
    return 0;
}

   
    
    