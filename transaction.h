#ifndef TRANSACTION_H
#define TRANSACTION_H

#include"account.h"
#include"history.h"

int deposit(int idx,float amount);//Function used to Deposit an amount to account.
int withdraw(int idx,float amount);//Function used to Withdraw an amount from account.
int transfer(int idx,float amount,int recipientAccIndex);//Function used to Transfer an amount from one account to another.

#endif