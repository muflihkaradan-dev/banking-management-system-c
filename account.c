#include<stdio.h>
#include"account.h"
#include<string.h>

Account accounts[MAX_ACCOUNTS];
unsigned int totalAccounts = 0;

void trimNewLine(char *str){
    str[strcspn(str,"\n")] = 0;
}
void validatePin(const char *string,unsigned int *pin){
    int result;
    while(1){
        printf("%s",string);
        result = scanf("%u",pin);
        if(result!=1 || *pin > 9999){
            printf("PIN Number must contain only 4 digits\n");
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
                printf("PIN Number must contain only 4 digits\n");
                continue;
            }
            else{
                return;
            }
        }
    }
}

void validatePhoneNumber(const char *string,unsigned long long int *phoneNumber){
    int result;
    while(1){
        printf("%s",string);
        result = scanf("%llu",phoneNumber);
        if(result!=1 || (*phoneNumber > 9999999999 || *phoneNumber < 1000000000)){
            printf("Mobile Number must contain exactly 10 digits\n");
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
                printf("Mobile Number must contain exactly 10 digits\n");
                continue;
            }
            else{
                return;
           }
        }
    }
}

void validInput(const char *string,int *choice){
    int result;
    while(1){
        printf("%s",string);
        result = scanf("%d",choice);
        if(result!=1){
            printf("Invalid Input! Please enter a number.\n");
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
                printf("Invalid Input! Please enter a number.\n");
                continue;
            }
            else{
                return;
            }
        }
    }
}

void createAccount(){
    unsigned int pin;
    char pinStr[5],password[20],cpassword[20];
    if(totalAccounts >= MAX_ACCOUNTS){
        printf("cannot create more accounts.\n");
        return;
    }
    Account acc;
    acc.accountNumber = 12345678 + totalAccounts;
    printf("Enter the Name of applicant : ");
    fgets(acc.name,sizeof(acc.name),stdin);
    trimNewLine(acc.name);
    printf("Enter the PAN Number(10 Alphanumeric Characters) : ");
    scanf("%s",acc.panNumber);
    validatePhoneNumber("Enter the Mobile Number (Accepts only Indian number with 10 digits) : ",&acc.phoneNumber);
    validatePin("Set the 4-digit PIN : ",&pin);
    sprintf(pinStr, "%04u", pin);
    generate_salt(acc.salt, sizeof(acc.salt));
    hash_password(pinStr, acc.salt, acc.hash);

    while(1){
        printf("Set the Password: ");
        scanf("%s",password);
        printf("Confirm Password: ");
        scanf("%s",cpassword);
        if(strcmp(password,cpassword)==0){
            generate_salt(acc.passSalt,sizeof(acc.passSalt));
            hash_password(password,acc.passSalt,acc.passHash);
            break;
        }
        else{
            printf("Mismatch in Password!!\n");
        }
    }
    acc.balance = 0.0;
    accounts[totalAccounts++] = acc;
    printf("Account successfully created! Account Number : %u\n\n",acc.accountNumber); 
}

void updateAccount(int idx){
    unsigned int newPin;
    char newPinStr[5],password[20],cpassword[20];
    int choice;
    viewAccount(idx);
    printf("Choose an option from below:\n");
    while(1){
        validInput("1.Update Name\n2.Update PIN\n3.Update Phone Number\n4.Update PAN  Number\n5.Update Password\n?: ",&choice);
        switch(choice){
            case 1:
                getchar();
                printf("Current name: %s\nEnter New name for update : ",accounts[idx].name);
                fgets(accounts[idx].name,sizeof(accounts[idx].name),stdin);
                trimNewLine(accounts[idx].name);
                goto end;
            case 2:
                int flag=1;
                while(flag){
                    validatePin("Enter your current PIN: ",&newPin);
                    if(authenticatePin(idx,newPin)) flag=0;
                }
                validatePin("Enter new PIN for update : ",&newPin);
                sprintf(newPinStr, "%04u", newPin);
                generate_salt(accounts[idx].salt, sizeof(accounts[idx].salt));
                hash_password(newPinStr, accounts[idx].salt, accounts[idx].hash);
                goto end;
            case 3:
                validatePhoneNumber("Enter new Mobile Number for update(Accepts only Indian number with 10 digits) : ",&accounts[idx].phoneNumber);
                goto end;
            case 4:
                printf("Enter new PAN Number for update : ");
                scanf("%s",accounts[idx].panNumber);
                goto end;
            case 5:
                while(1){
                    int flag=-1;
                    while(flag<0){
                        printf("Enter current Password: ");
                        scanf("%s",password);
                        flag = authenticatePassword(accounts[idx].accountNumber,password);
                        if(flag==-2){
                            printf("Incorrect Password.\n");
                        }
                    }
                    printf("Provide new Password(without space): ");
                    scanf("%s",password);
                    printf("Confirm Password: ");
                    scanf("%s",cpassword);
                    if(strcmp(password,cpassword)==0){
                        generate_salt(accounts[idx].passSalt, sizeof(accounts[idx].passSalt));
                        hash_password(password,accounts[idx].passSalt,accounts[idx].passHash);
                        break;
                    }
                    printf("Mismatch in Password!!\n");
                }
                goto end;
            default:
                printf("Wrong Input! Please choose a number from below options\n");
        }
    }
    end:
}

int authenticatePin(int idx,unsigned int pin){
    char pinStr[5];
    sprintf(pinStr, "%04u", pin);
    if(verify_password(pinStr,accounts[idx].salt,accounts[idx].hash)){
        return 1;
    }
    else{
        printf("Incorrect PIN number.\n");
        return 0;
    } 
}

int findAccount(unsigned accNum){
    for(int i=0;i<totalAccounts;i++){
        if(accounts[i].accountNumber == accNum){
            return i;
        }
    }
    return -1;
}

void viewAccount(int idx){
    printf("\n--------Account Details--------\n");
    printf("Account Number  : %u\n",accounts[idx].accountNumber);
    printf("Name            : %s\n",accounts[idx].name);
    printf("PAN Number      : %s\n",accounts[idx].panNumber);
    printf("Phone No.       : +91 %llu\n",accounts[idx].phoneNumber);
    printf("Account Balance : %.2f\n",accounts[idx].balance);
}


int authenticatePassword(unsigned int accNum,const char *pass){
    int idx=findAccount(accNum);
    if(idx >= 0){
        if(verify_password(pass,accounts[idx].passSalt,accounts[idx].passHash)){
            return idx;
        }
        else{
            return -2;//Incorrect Password
        } 
    }
    else{
        return idx;//returns -1 for account number unavailability
    }

}