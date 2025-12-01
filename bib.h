#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//transaction node 
typedef struct transaction{
char trans_code; //T for transfer, D for deposit, W for withdrawal
char date[11];   //(YYYY-MM-DD)
float amount;
struct transaction* next;   //pointer to the next transaction
}transaction;

//account node
typedef struct Account{
int account_num;
int code;
char custmer_name[50]; //LastName_FirstName
float balance;
int admin;   //admin=1 if it is the admin of the app else admin=0
transaction* trans; //pointer to the list of transactions 
struct Account* next; //pointer to the next account
}Account;

//function to create a new account
Account* create_acc(int account_num, int code, char custmer_name[], float balance, int admin){
    Account *acc ;
    acc=(Account*)malloc(sizeof(Account));
    acc->account_num=account_num;
    acc->code=code;
    strcpy(acc->custmer_name,custmer_name);
    acc->balance=balance;
    acc->admin=admin;
    acc->trans=NULL; //initialize the list of transactions to null
    acc->next=NULL;  //initialize the next account to null
    return acc;
}
//function to add account to the list of accounts
void add_acc(Account** head,Account* acc){
    acc->next=*head;
    *head=acc;       //add the account at the beginning of the list

}

// Function to read bank account information from a text file and initialize accounts
void initialize_accounts_from_file(char filename[], Account** accounts) {
    //open the file in read mode
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        int account_num, code,admin;
        char customer_name[50];
        float balance;
        //Extract the account's details from teh file 
        sscanf(line, "%d %d %s %f %d", &account_num, &code, customer_name, &balance,&admin);
        // Create bank account and add to list
        Account* acc = create_acc(account_num, code, customer_name, balance, admin);
        add_acc(accounts, acc);
    }
    //close the file
    fclose(file);
}

//function to create a new transaction
transaction* create_transaction(char transaction_code,char date[],float amount){
    transaction* trans;
    trans=(transaction*)malloc(sizeof(transaction));
    trans->trans_code=transaction_code;
    strcpy(trans->date,date);
    trans->amount=amount;
    trans->next=NULL;  //intialize the next pointer to null

}

//function to add transaction to the list of transactions
void add_transaction(transaction** head,transaction *trans){
    trans->next=*head;
    *head=trans;  
}

//function to find an account by its number
void find_account(Account* head,int account_number,Account**acc,Account**prev_acc){
    int found=0;
    *acc=head;                
    while(*acc!=NULL && !found){
        if((*acc)->account_num==account_number){
          found=1;  
        }
        else{
        *prev_acc=*acc;
        *acc=(*acc)->next;
        }
    }
}
//function to check if the account number exist
int exist(Account* head,int account_number){
    Account*acc=head;
    int found=0;
    while(acc!=NULL && !found){
        if ((acc->account_num)==account_number){
            found= 1;
        }
        acc=acc->next;
    }
    return found;
}
//function to check if the given account is an admin or not
int admin(Account*acc){
    if(acc->admin==1)
    return 1;
    else 
    return 0;
}
//function to delete an account
void delete_account(Account** head,Account**acc,Account*prev_acc){
    if(prev_acc==NULL){
        *head=(*head)->next;
    } 
    else{
        prev_acc->next=(*acc)->next;   
    }
    free(*acc);
}
//function to edit the code of an account
void edit_code(Account*acc,int new_code){
acc->code=new_code;    
}
//function to edit custmer 
void edit_custmer(Account*acc,char new_name[]){
    strcpy(acc->custmer_name,new_name);
}
//function to deposit funds into an account with code verification
void deposit(Account*acc,int code,char date[],float amount){
    //code verification
    if(acc->code!=code){
        printf("Incorrect code! Access denied.\n");
    }
    else{
    transaction *trans=create_transaction('D',date,amount);
    add_transaction(&(acc->trans),trans);

    float prev_bal=acc->balance;
    acc->balance += amount;

    printf("Deposit of %.2f successfully made.\n",amount);
    printf("Previous Balance: %.2f, New Balance: %.2f\n",prev_bal,acc->balance);
    }
}

//function to withdraw funds from an account with code verification
void withdraw(Account*acc,int code,char date[],float amount){
    //code verification
    if(acc->code!=code){
        printf("Incorrect code! Access denied.\n");
    }
    else if(acc->balance<amount){
        printf("Insufficient funds!\n");
    }
    else{
    transaction *trans=create_transaction('W',date,amount);
    add_transaction(&(acc->trans),trans);
    float prev_bal=acc->balance;
    acc->balance -= amount;
    printf("withdrawal of %.2f successfully made.\n",amount);
    printf("Previous Balance: %.2f, New Balance: %.2f\n",prev_bal,acc->balance);
    }
}
//Function to transfer funds between accounts with password verification
void transfer(Account*sender_acc,Account*receiver_acc,int code,char date[],float amount){
   //code verification for sender
    if(sender_acc->code!=code){
        printf("Incorrect code! Access denied.\n");
    }
    else if(sender_acc->balance<amount){
        printf("Insufficient funds!\n");
    }
    else{
      transaction *sender_trans=create_transaction('T',date,-amount); //negative amount for sender
    add_transaction(&(sender_acc->trans),sender_trans);

     transaction *receiver_trans=create_transaction('T',date,amount); 
    add_transaction(&(receiver_acc->trans),receiver_trans); 

    float prev_sender_bal= sender_acc->balance;
    float prev_receiver_bal= receiver_acc->balance;

    sender_acc->balance -= amount;
    receiver_acc->balance += amount;

    printf("Transfer of %.2f from account %d to account %d successfully made.\n", amount, sender_acc->account_num, receiver_acc->account_num);
    printf("Previous Balance: %.2f, New Balance: %.2f\n",prev_sender_bal,sender_acc->balance); 
    printf(" Receiver's Previous Balance: %.2f,  Receiver's New Balance: %.2f\n",prev_receiver_bal,receiver_acc->balance);
    }  
}
//function to compare two dates
int compare_date(char date1[],char date2[]){
    //Extract year,month,day from date strings
    int year1,month1,day1,year2,month2,day2;

    sscanf(date1, "%d-%d-%d",&year1,&month1,&day1);
    sscanf(date2, "%d-%d-%d",&year2,&month2,&day2);
    
    //compare years
    if(year1<year2)
    return -1;
    else if(year1>year2)
    return 1;

    //if years are equal, compare months
    if(month1<month2)
    return -1;
    else if(month1>month2)
    return 1;

    //if years are equal, compare months
    if(day1<day2)
    return -1;
    else if(day1>day2)
    return 1;

    //dates are eqaul
    return 0;
}

//function to write details of a new created account in file
void write_file(char filename[],Account* acc ){
    FILE* file;
    //open file in append mode
    file=fopen(filename, "a");
    if(file==NULL){
        printf("Error opening file %s",filename);
        exit(1);
    }
    //write account's details in the file
    fprintf(file, "\n%d %d %s %.2f %d",acc->account_num,acc->code,acc->custmer_name,acc->balance,acc->admin);

    //close the file
    fclose(file);
} 
// Function to read transaction's information from a text file and initialize transactions
void initialize_transactions( char filename[], Account* accounts) {

        char line[32];
        char transaction_code;
        char date[11];
        float amount;
        Account* acc=accounts;
        while(acc!=NULL){
            FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }
        while (fgets(line, sizeof(line), file) != NULL) {
        
        sscanf(line, "%c %s %f",&transaction_code,date,&amount);
        
        transaction*trans=create_transaction(transaction_code,date,amount);
        add_transaction(&(acc->trans),trans);  
    }
    fclose(file);
    acc=acc->next;
}
}
//function to display history of transaction within a given date
void display_transactions(Account* acc,int code,char date[]){
    transaction* t=acc->trans;
    if(acc->code!=code){
        printf("Incorrect code! Access denied.\n");
        return;}
    if((compare_date(date,t->date))>0){
        printf("No transactions within this date %s",date);     //because transactions
    }                                                           //are arranged from newest
    else{                                                       // to oldest
    do{
        printf("%c %s %.2f\n",t->trans_code,t->date,t->amount);   
        t=t->next;                                                                                                                  
    }while((compare_date(date,t->date))<=0);                     
}
}
//function to display the total balance of the account
void display_balance(Account*acc,int code){
    if(acc->code!=code){
        printf("Incorrect code! Access denied.\n");
    }else{
    printf("Your balance : %.2f\n",acc->balance);
    }
}