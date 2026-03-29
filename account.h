#ifndef ACCOUNT_H
#define ACCOUNT_H

#include"secure.h"

#define MAX_ACCOUNTS 100

typedef struct{
    unsigned int accountNumber;
    char name[50];
    char salt[SALT_SIZE];
    char hash[HASH_HEX_SIZE];
    char panNumber[11];
    unsigned long long int phoneNumber;
    float balance;
    char passSalt[SALT_SIZE];
    char passHash[HASH_HEX_SIZE];
}Account;


extern Account accounts[MAX_ACCOUNTS];
extern unsigned int totalAccounts;

void validatePin(const char *string,unsigned int *pin);// Function to ensure the user enters 4 digits only (pin).
void validInput(const char *string,int *choice);// Function to ensure the user enters numbers only(for menu).
void createAccount();//It is used to create account,It is admin accessible only.
void updateAccount(int idx);//It is used to update the account details.
int authenticatePin(int idx,unsigned int pin);//It is used to authenticate and verify the user by pin.
int findAccount(unsigned int accNum);//It is used to find an account.
void viewAccount(int idx);//It is used show the account details.
int authenticatePassword(unsigned int accNum,const char *pass);//It is used to authenticate and verify user by password.

#endif