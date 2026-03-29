#include"history.h"
#include<stdio.h>

Transaction transactions[MAX_ACCOUNTS][MAX_TRANSACTIONS];
unsigned int totalTransactions[MAX_ACCOUNTS]={0};

void getDateTime(char *buffer){
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    strftime(buffer,30, "%d-%m-%Y %H:%M:%S",lt);
}

void addTransaction(unsigned int accNum,char type[],float amount,float balance){
    int idx=findAccount(accNum);
    if(idx<0){
        printf("An error occured!!\n");
        return;
    }
    if(totalTransactions[idx]>=MAX_TRANSACTIONS){
        for(unsigned int i=1;i<MAX_TRANSACTIONS;i++){
            transactions[idx][i-1] = transactions[idx][i];
        }
        totalTransactions[idx] = MAX_TRANSACTIONS-1;
    }
    transactions[idx][totalTransactions[idx]].transAccNum = accNum;
    strcpy(transactions[idx][totalTransactions[idx]].transType,type);
    transactions[idx][totalTransactions[idx]].transAmount = amount;
    transactions[idx][totalTransactions[idx]].transBalance = balance;
    getDateTime(transactions[idx][totalTransactions[idx]].datetime);

    totalTransactions[idx]++;
}

void viewTransHistory(int idx){
    int choice;
    if(totalTransactions[idx]==0){
        printf("No transactions found.\n");
        return;
    }
    while(1){
        validInput("Choose in which way do you want:\n1.Oldest to Latest.\n2.Latest to Oldest.\n?: ",&choice);
        if(choice==1){
            printf("\n============================ Transaction History for Account : %u ============================\n", accounts[idx].accountNumber);
            printf("----------------------------------------------------------------------------------------------------\n");
            printf("# Date & Time           Description                            Amount   \tBalance = %10.2f\n",accounts[idx].balance);
            printf("----------------------------------------------------------------------------------------------------\n");

            for(int i=0;i<totalTransactions[idx];i++){
                printf("# %-19s\t%-35s %10.2f\t\tBalance = %10.2f\n",transactions[idx][i].datetime,transactions[idx][i].transType,transactions[idx][i].transAmount,transactions[idx][i].transBalance);
            }
            printf("\n\n");
            break;
        }
        else if(choice==2){
            printf("\n============================ Transaction History for Account : %u ============================\n", accounts[idx].accountNumber);
            printf("----------------------------------------------------------------------------------------------------\n");
            printf("# Date & Time           Description                            Amount   \tBalance = %10.2f\n",accounts[idx].balance);
            printf("----------------------------------------------------------------------------------------------------\n");

            for(int i=totalTransactions[idx]-1;i>=0;i--){
                printf("# %-19s\t%-35s %10.2f\t\tBalance = %10.2f\n",transactions[idx][i].datetime,transactions[idx][i].transType,transactions[idx][i].transAmount,transactions[idx][i].transBalance);
            }
            printf("\n\n");
            break;
        }
        else{
            printf("Wrong choice!!");
        }
    }
}