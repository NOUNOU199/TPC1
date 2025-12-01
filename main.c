#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<conio.h>
#include"bib.h"
void admin_menu(Account*,Account*);
void transaction_menu(Account*,Account*);
void main (){
   Account* Accounts=NULL;  //the head of Accounts list

   //intialize Accounts from un text file
   initialize_accounts_from_file("Accounts.txt",&Accounts);
   
  //intialize transactions from un text file 
  initialize_transactions("Transactions.txt",Accounts);  //initialy all accounts have the same history of transactions 
  
  int acc_num,code;
  Account*your_acc,*pr;
  char ch;
  do{
  system("cls");
  printf("             Welcome to the Bank Account Management System\n\n");
  printf ("Enter your account number : ");
  scanf("%d",&acc_num);
  while(!exist(Accounts,acc_num)){
    system("cls");
    printf("             Welcome to the Bank Account Management System\n\n");
    printf("Account not found\nEnter your account number again : ");
    scanf("%d",&acc_num);
  }
  find_account(Accounts,acc_num,&your_acc,&pr);

  //code verfication
  printf("Enter your code : ");
  scanf("%d",&code);
  while(your_acc->code != code){
   system("cls");
   printf("             Welcome to the Bank Account Management System\n\n");
    printf("Incorrect code!\nEnter your code again : ");
    scanf("%d",&code);  
  }
  if(admin(your_acc)){
    admin_menu(Accounts,your_acc);
  }else
  {
    transaction_menu(Accounts,your_acc);
  }
ch=getch();
}while(ch!=27);
}
void transaction_menu(Account*head,Account*acc){
    int choice=1,max_choice=5;
    char c;
    int i ;
    do{
     do{
        system("cls");
        printf("--------------transactions Menu--------------");
        printf("\n");
        printf("\n");
            for (i = 1; i <= max_choice; i++)
            {
                if (i == choice)
                {
                    printf(" --> "); //selected option
                } else {
                    printf("     "); //unselcted option
                }
                switch (i){
                    case 1: 
                        printf("1. Deposit funds\n");
                        break;
                    case 2:
                        printf("2. Withdraw funds\n");
                        break;
                    case 3:
                        printf("3. Transfer funds\n");
                        break;
                    case 4:
                        printf("4. View total balance\n");
                        break;
                    case 5:
                        printf("5. Display history of transactions\n");
                        break;
                    }
                    }
                    printf("\n\n\n");
                    printf("Usage note:\n");
                    printf("Use arrows up and down or numbers to select your choice\n");
                    printf("then press enter to confirm\n");
                    printf("to exit press the 'Esc' key ");
                    if(!admin(acc)){
                        printf("then press Enter key\n");
                    }

                         // wait for user input
Read :      c = getch();

            // update option based on user input 
            switch (c)
            {
            case 72: // up arrow
                if (choice > 1)
                {
                    choice--; // move selection up
                } else if (choice == 1)
                {
                    choice = max_choice; 
                }
                break;
            case 80: // down arrow
                if (choice < max_choice)
                {
                    choice++; // move selection down
                } else if (choice == max_choice)
                {
                    choice = 1;  // 
                }
                break;
            case 49:
                choice = 1;
                break;
            case 50:
                choice = 2;
                break;
            case 51:
                choice = 3;
                break;
            case 52:
                choice = 4;
                break;
            case 53:
                choice = 5;
                break;
            case 13:
                c=13;   //confirmation du choix
                break;
            case 27:    //quite option 
                choice=10;
                c=13;
                break;
            default:
            goto Read;   //ignore the other keys and reread the choice
                break;
                }
     }while(c!=13);  //continue loop until user presses enter key
     
    
       switch (choice){
        case 1:{
            //deposit funds
            system("cls");
            int code;
            float amount;
            char date[11];
            printf("Enter your code : ");
            scanf("%d",&code);
            printf("Enter amount to deposit : ");
            scanf("%f",&amount);
            printf("Enter date (YYYY-MM-DD) : ");
            scanf("%s",date);

            deposit(acc,code,date,amount); 
            printf("Press Enter to return to the Menu. . .\n");
            getchar();
            getchar();
        }
        break;
        case 2:{
            //whitdraw funds
            system("cls");
            int code;
            float amount;
            char date[11];
            printf("Enter your code : ");
            scanf("%d",&code);
            printf("Enter amount to whitdraw : ");
            scanf("%f",&amount);
            printf("Enter date (YYYY-MM-DD) : ");
            scanf("%s",date);

            withdraw(acc,code,date,amount);
            printf("Press Enter to return to the Menu. . .\n");
            getchar();
            getchar();
        }
        break;
        case 3:{
            //transfer funds
            system("cls");
            int reciever_number,code;
            Account*reciever,*p;
            float amount;
            char date[11];
            printf("Enter your code : ");
            scanf("%d",&code);
            printf("Enter receiver's account number : ");
            scanf("%d",&reciever_number);
            find_account(head,reciever_number,&reciever,&p);
            if(reciever==NULL){
                printf("Receiver's account not found.\n");
                printf("Press Enter to return to the Menu. . .\n");
                getchar();
                getchar();
                break;
            }
            printf("Enter amount to transfer : ");
            scanf("%f",&amount);
            printf("Enter date (YYYY-MM-DD) : ");
            scanf("%s",date);
            
            transfer(acc,reciever,code,date,amount);
            printf("Press Enter to return to the Menu. . .\n");
            getchar();
            getchar();
        }
        break;
        case 4:
        {
        //checking the balance 
        system("cls");
        int code;
        printf("Enter your code : ");
            scanf("%d",&code);
        display_balance(acc,code);
        printf("Press Enter to return to the Menu. . .\n");
        getchar();
        getchar();
        }
        break;
        case 5:{
            //checking the history of transactions 
        system("cls");
        int code;
        char date[11];
        printf("Enter your code : ");
        scanf("%d",&code);
        printf("Enter start date to display (YYYY-MM-DD) : ");
        scanf("%s",date);
        display_transactions(acc,code,date);

        printf("Press Enter to return to the Menu. . .\n");
        getchar();
        getchar();
        }
        break;

        default:
        break;
     }
     
    }while(choice!=10);     
}
void admin_menu(Account*head,Account*acc){
    int choice=1,max_choice=5;
    char c;
    int i ;
    do{
     do{
        system("cls");
            printf("----------------Principale Menu----------------");
            printf("\n");
            printf("\n");
            for (i = 1; i <= max_choice; i++)
            {
                if (i == choice)
                {
                    printf(" --> "); //selected option
                } else {
                    printf("     "); //unselcted option
                }
                switch (i){
                    case 1: 
                        printf("1. Create bank account\n");
                        break;
                    case 2:
                        printf("2. Delete bank account\n");
                        break;
                    case 3:
                        printf("3. Edit custmer name\n");
                        break;
                    case 4:
                        printf("4. Edit account code\n");
                        break;
                    case 5:
                        printf("5. transactions\n");
                        break;
                    }
                    }
                    printf("\n\n\n");
                    printf("Usage note:\n");
                    printf("Use arrows up and down or numbers to select your choice\n");
                    printf("then press enter to confirm\n");
                    printf("to exit press the 'Esc' key then press Enter key\n");
                         // wait for user input
Read :      c = getch();

            // update option based on user input 
            switch (c)
            {
            case 72: // up arrow
                if (choice > 1)
                {
                    choice--; // move selection up
                } else if (choice == 1)
                {
                    choice = max_choice; 
                }
                break;
            case 80: // down arrow
                if (choice < max_choice)
                {
                    choice++; // move selection down
                } else if (choice == max_choice)
                {
                    choice = 1;  // 
                }
                break;
            case 49:
                choice = 1;
                break;
            case 50:
                choice = 2;
                break;
            case 51:
                choice = 3;
                break;
            case 52:
                choice = 4;
                break;
            case 53:
                choice = 5;
                break;
            case 13:
                c=13;   //confirmation du choix
                break;
            case 27:    //quite option 
                choice=10;
                c=13;
                break;
            default:
            goto Read;   //ignore the other keys and reread the choice
                break;
                }
     }while(c!=13);  //continue loop until user presses enter key
     
    
       switch (choice){
        case 1:{
            //create account
            system("cls");
            int  account_number,code,admin;
            float intial_balance;
            char name[50];
            printf("Enter account number : ");
            scanf("%d",&account_number);
            while (exist(head,account_number))
            {
              system("cls");
              printf("This number already exists.\nEnter another number : ");
              scanf("%d",&account_number);  
            }
            
            printf("Enter code : ");
            scanf("%d",&code);
            printf("Enter custmer name (LastName_FirstName) : ");
            scanf("%s",name);
            printf("Enter initial balance : ");
            scanf("%f",&intial_balance);
            printf("admin ? (1 for admin 0 for a normal custmer) : ");
            scanf("%d",&admin);

            Account* compte=create_acc(account_number,code,name,intial_balance,admin);
            add_acc(&head,compte);
            write_file("Accounts.txt",compte);//add the account to the list of accounts

            printf("Bank Account created successfully!\n"); 

            printf("Press Enter to return to the Menu. . .\n");
            getchar();
            getchar();
        }
        break;
        case 2:{
            //delete account
            system("cls");
            int account_number;
            Account*del_account=NULL,*previous=NULL;
            printf("Enter account number : ");
            scanf("%d",&account_number);
            find_account(head,account_number,&del_account,&previous);
            if(del_account==NULL){
                printf("Account not found.\n");
            }
            else
            {
                delete_account(&head,&del_account,previous);
                printf("Bank account deleted successfully!\n");
            }
            printf("Press Enter to return to the Menu. . .\n");
            getchar();
            getchar();
        }
        break;
        case 3:{
            //edit custmer
            system("cls");
            int account_number;
            Account*compte,*p;
            char new_name[50];
            printf("Enter account number : ");
            scanf("%d",&account_number);
            find_account(head,account_number,&compte,&p);
            if(compte==NULL){
                printf("Account not found.\n");
            }else{
                char name[50];
                strcpy(name,compte->custmer_name);
                printf("Enter the new name (LastName_FirstName) : ");
                scanf("%s",new_name);
                edit_custmer(compte,new_name);
                printf("Custmer name edited successfully!\n");
                printf("Previous name : %s. New name : %s\n",name,new_name);
            }
           
            printf("Press Enter to return to the Menu. . .\n");
            getchar();
            getchar();
        }
        break;
        case 4:
        {
        //edit code 
        system("cls");
        int account_number,new_code;
        Account*compte,*p;
        printf("Enter account number : ");
            scanf("%d",&account_number);
            find_account(head,account_number,&compte,&p);
            if(compte==NULL){
                printf("Account not found.\n");
            }else{
                int code=compte->code;
                 printf("Enter the new code : ");
                 scanf("%d",&new_code);
                 edit_code(compte,new_code);
                 printf("account code edited successfully!\n");
                 printf("Previous code : %d. New code : %d\n",code,new_code);
            }
        printf("Press Enter to return to the Menu. . .\n");
        getchar();
        getchar();
        }
        break;
        case 5:{
            //transactions / balance /history of transactions 
        transaction_menu(head,acc);
        system("cls");
        printf("Press Enter to return to the Principale Menu. . .\n");
        getchar();
        getchar();
        }
        break;

        default:
        break;
     }
     
    }while(choice!=10);     
}