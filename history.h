#ifndef HISTORY_H
#define HISTORY_H
#include"account.h"
#include<time.h>
#include<string.h>

#define MAX_TRANSACTIONS 100

typedef struct{
    unsigned int transAccNum;
    char transType[40];
    float transAmount;
    float transBalance;
    char datetime[30];
}Transaction;


extern Transaction transactions[MAX_ACCOUNTS][MAX_TRANSACTIONS];
extern unsigned int totalTransactions[MAX_ACCOUNTS];

void addTransaction(unsigned int accNum,char transType[],float amount,float balance);//Function used to save Transaction details when anyone deposit,withdraw or transfer an amount.
void viewTransHistory(int idx);//Function to show all transaction details of an account.


#endif