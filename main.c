#include<stdio.h>
#include"transaction.h"
#include"fileio.h"
#include"users.h"
#include"account.h"

void adminLoginMenu();
void accountHolderLogin();

// Function to ensure the user enters unsigned integers only (for the account number).
void validInputAccNum(const char *string,unsigned int *accNum){
    int result;
    while(1){
        printf("%s",string);
        result = scanf("%u",accNum);
        if(result!=1){
            printf("Account Number must contain only numericals.\n");
            while(getchar()!='\n');
            continue;
        }
        else{
            int c;
            int hasExtraChars=0;
            c=getchar();
            if(c!='\n' && c!=EOF && c!=' ' && c!= '\t'){
                hasExtraChars=1;
            }
            while(c != '\n' && c!=EOF){
                c=getchar();
            }
            if(hasExtraChars){
                printf("Account Number must contain only numericals.\n");
                continue;
            }
            else{
                return;
            }
        }
    }
}

// Function to ensure the user enters float numbers only (for the amount).
void validAmount(const char *string,float *amount){
    int result;
    while(1){
        printf("%s",string);
        result = scanf("%f",amount);
        if(result!=1){
            printf("Please enter a valid amount.\n");
            while(getchar()!='\n');
            continue;
        }
        else{
            int c;
            int hasExtraChars=0;
            c=getchar();
            if(c!='\n' && c!=EOF && c!=' ' && c!= '\t'){
                hasExtraChars=1;
            }
            while(c != '\n' && c!=EOF){
                c=getchar();
            }
            if(hasExtraChars){
                printf("Please enter a valid amount.\n");
                continue;
            }
            else{
                return;
            }
        }
    }
}


// Login Backend for users
int userLogin(){
    int idx = -1;
    unsigned int accNum;
    char password[20];
    while(idx < 0){
        validInputAccNum("Enter Account number : ",&accNum);
        printf("Enter Password: ");
        scanf("%s",password);
        idx = authenticatePassword(accNum,password);
        if(idx == -1){printf("Account not available,Check entered account number\n");}
        else if(idx == -2){printf("Incorrect Password\n");}
    }
    return idx;
}

//It verify and returns the index of account in "accounts" array,It uses only admin.
int accountAdminIndex(){
    unsigned int accNum,cAccNum;
    while(1){
        validInputAccNum("Enter Account number : ",&accNum);
        validInputAccNum("Confirm Account Number: ",&cAccNum);
        if(accNum==cAccNum && findAccount(accNum)>=0) break;
        else printf("Mismatch in Account Number or Account not available!!\n");
    }
    return findAccount(accNum);    
}

int main(){
    int choice;
    loadAccounts();
    while(1){
        validInput("1.Admin Login\n2.Account Holder Login\n?: ",&choice);
        if(choice==1){
            adminLoginMenu();
            break;
        }
        else if(choice==2){
            accountHolderLogin();
            break;
        }
        else{
            printf("Wrong Input!Please choose 1 or 2.\n");
        }
    }
    saveAccounts();
    return 0;
}


//Admin Login Part
void adminLoginMenu(){
    AdminRegister();
    saveAccounts();
    AdminLogin();
    int choice,idx;
    unsigned int accNum,cAccNum;
    while(1){
        validInput("1.Create Account\n2.Update Account\n3.View Account\n4.Money Transactions\n5.Update Admin Login Credentials\n6.EXIT\n?: ",&choice);
        switch(choice){
            case 1:
                createAccount();
                saveAccounts();
                break;
            case 2:
                if(totalAccounts==0){
                    printf("There is no account to Update!!\n");
                    break;
                }
                idx=accountAdminIndex();
                authenticateAdminPin();
                updateAccount(idx);
                saveAccounts();
                break;
            case 3:
                if(totalAccounts==0){
                    printf("There is no account to View!!\n");
                    break;
                }
                idx=accountAdminIndex();
                authenticateAdminPin();
                viewAccount(idx);
                break;
            case 4:
                if(totalAccounts==0){
                    printf("There is no account to make transactions!!\n");
                    break;
                }
                int ch;float amount;
                idx = accountAdminIndex();
                while(1){
                    validInput("1.Deposit\n2.Withdraw\n3.Money Transfer\n4.Transaction History\n?: ",&ch);
                    switch(ch){
                        case 1:
                            while(1){
                                validAmount("Enter the Amount to Deposit: ",&amount);
                                authenticateAdminPin();
                                if(deposit(idx,amount)) break;
                            }
                            goto finish;
                        case 2:
                            while(1){
                                validAmount("Enter the Amount to Withdraw: ",&amount);
                                authenticateAdminPin();
                                if(withdraw(idx,amount)) break;
                            }
                           goto finish;
                        case 3:
                            while(1){
                                validInputAccNum("Enter Recipients's Account Number: ",&accNum);
                                validInputAccNum("Confirm Recipient's Account Number: ",&cAccNum);
                                if(accNum==cAccNum && findAccount(accNum)>=0) break;
                                else printf("Mismatch in Account Number or Account not available!!\n");
                            }
                            int recipientAccIndex = findAccount(accNum);
                            while(1){
                                validAmount("Enter the Amount to Transfer: ",&amount);
                                authenticateAdminPin();
                                if(transfer(idx,amount,recipientAccIndex)) break;
                            }
                            goto finish;
                        case 4:
                            authenticateAdminPin();
                            viewTransHistory(idx);
                            goto finish;
                        default:
                            printf("Wrong Input!Please choose a number from below options\n");
                            
                    }
                }
                finish:
                saveAccounts();
                break;
            case 5:
                updateAdmin();
                saveAccounts();
                break;
            case 6:
                return;
            default:
                printf("Wrong Input!Please choose a number from below options\n");
        }
    }
}


//Account holder's Login part
void accountHolderLogin(){
    int choice,idx,flag=1;
    unsigned int accNum,cAccNum,pin;
    idx=userLogin();
    while(1){
        validInput("1.Update Account\n2.View Account\n3.Money Transactions\n4.EXIT\n?: ",&choice);
        switch(choice){
            case 1:
                if(totalAccounts==0){
                    printf("There is no account to Update!!\n");
                    break;
                }
                updateAccount(idx);
                saveAccounts();
                break;
            case 2:
                if(totalAccounts==0){
                    printf("There is no account to View!!\n");
                    break;
                }
                viewAccount(idx);
                break;
            case 3:
                if(totalAccounts==0){
                    printf("There is no account to make transactions!!\n");
                    break;
                }
                int ch;float amount;
                while(1){
                    validInput("1.Money Transfer\n2.Transaction History\n?: ",&ch);
                    switch(ch){
                        case 1:
                            while(1){
                                validInputAccNum("Enter Recipients's Account Number: ",&accNum);
                                validInputAccNum("Confirm Recipient's Account Number: ",&cAccNum);
                                if(accNum==cAccNum && findAccount(accNum)>=0) break;
                                else printf("Mismatch in Account Number or Account not available!!\n");
                            }
                            int recipientAccIndex = findAccount(accNum);
                            while(1){
                                validAmount("Enter the Amount to Transfer: ",&amount);
                                while(flag){
                                    validatePin("Enter your PIN: ",&pin);
                                    if(authenticatePin(idx,pin)) flag=0;
                                }
                                if(transfer(idx,amount,recipientAccIndex)) break;
                                else flag=1;
                            }
                            goto finish;
                        case 2:
                            flag=1;
                            while(flag){
                                validatePin("Enter your PIN: ",&pin);
                                if(authenticatePin(idx,pin)) flag=0;
                            }
                            viewTransHistory(idx);
                            goto finish;
                        default:
                            printf("Wrong Input!Please choose a number from below options\n");
                            
                    }
                }
                finish:
                saveAccounts();
                break;
            case 4:
                return;
            default:
                printf("Wrong Input!Please choose a number from below options\n");
        }
    }
}
