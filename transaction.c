#include"transaction.h"
#include<stdio.h>

int deposit(int idx,float amount){
    if(amount<=0){
        printf("Invalid amount,Amount should be greater than 0\n");
        return 0;
    }
    accounts[idx].balance += amount;
    printf("Deposit successful,Balance after deposit = %.2f\n",accounts[idx].balance);

    addTransaction(accounts[idx].accountNumber,"Deposit",amount,accounts[idx].balance);
    return 1;
}

int withdraw(int idx,float amount){
    if(amount<=0){
        printf("Invalid amount,Amount should be greater than 0!.\n");
        return 0;
    }
    else if(amount>accounts[idx].balance){
        printf("Insufficient balance!.\n");
        return 0;
    }
    accounts[idx].balance -= amount;
    printf("Withdraw successful,Balance after withdraw = %.2f\n",accounts[idx].balance);
    addTransaction(accounts[idx].accountNumber,"Withdraw",amount,accounts[idx].balance);
    return 1;
}

int transfer(int idx,float amount,int recipientAccIndex){
    char result[40];
    if(amount<=0){
        printf("Invalid amount,Amount should be greater than 0!.\n");
        return 0;
    }
    else if(amount>accounts[idx].balance){
        printf("Insufficient balance!.\n");
        return 0;
    }
    accounts[idx].balance -= amount;
    accounts[recipientAccIndex].balance += amount;
    printf("Amount transfer successful,Balance after Transfer = %.2f\n",accounts[idx].balance);
    sprintf(result, "Transfer Sent to XXXXX%u", accounts[recipientAccIndex].accountNumber%12345000);
    addTransaction(accounts[idx].accountNumber,result,amount,accounts[idx].balance);
    sprintf(result, "Transfer Received from XXXXX%u", accounts[idx].accountNumber%12345000);
    addTransaction(accounts[recipientAccIndex].accountNumber,result,amount,accounts[recipientAccIndex].balance);
    return 1;
}