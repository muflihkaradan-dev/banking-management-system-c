#include"users.h"
#include<stdio.h>
#include<string.h>

char adminUserName[20]="";
char salt[SALT_SIZE]="";
char hash[HASH_HEX_SIZE]="";
char pinSalt[SALT_SIZE]="";
char pinHash[HASH_HEX_SIZE]="";


void AdminRegister(){
    if(strcmp(adminUserName,"")==0 && strcmp(hash,"")==0){
        printf("Admin Register Menu!!\n\n");
        generate_salt(salt, sizeof(salt));
        char adminPassword[20],cpassword[20];int pin,cpin;char pinStr[5];
        printf("Admin username(without space): ");
        scanf("%s",adminUserName);
        while(1){
            printf("Admin Password(without space): ");
            scanf("%s",adminPassword);
            printf("Confirm Password: ");
            scanf("%s",cpassword);
            if(strcmp(adminPassword,cpassword)==0){
                hash_password(adminPassword,salt,hash);
                while(1){
                    validatePin("Admin PIN(4 digits): ",&pin);
                    validatePin("Confirm PIN: ",&cpin);
                    if(pin==cpin) break;
                    else printf("Mismatch in PIN!!\n");
                }
                sprintf(pinStr, "%04u", pin);
                generate_salt(pinSalt, sizeof(pinSalt));
                hash_password(pinStr, pinSalt, pinHash);
                break;
            }
            else{
                printf("Mismatch in Password!!\n");
            }
        }
    }
    return;
}

void AdminLogin(){
    printf("Admin Login Menu!!\n\n");
    char username[20],password[20];
    while(1){
        printf("User Name: ");
        scanf("%s",username);
        printf("Password: ");
        scanf("%s",password);
        if(strcmp(username,adminUserName)==0 && verify_password(password,salt,hash)){
            return;
        }
        printf("Username or Password is wrong!!\n");
    }
}

void updateAdmin(){
    int choice;char adminPassword[20],cpassword[20];int pin,cpin;char pinStr[5];
    while(1){
        validInput("1.Update User Name.\n2.Update Admin Password.\n3.Update Admin PIN.\n?: ",&choice);
        authenticateAdminPin();
        switch(choice){
            case 1:
                printf("Enter new User Name(without space): ");
                scanf("%s",adminUserName);
                goto end;
            case 2:
                while(1){
                    printf("New Admin Password(without space): ");
                    scanf("%s",adminPassword);
                    printf("Confirm Password: ");
                    scanf("%s",cpassword);
                    if(strcmp(adminPassword,cpassword)==0){
                        generate_salt(salt, sizeof(salt));
                        hash_password(adminPassword,salt,hash);
                        break;
                    }
                    printf("Mismatch in Password!!\n");
                }
                goto end; 
            case 3:
                while(1){
                    validatePin("New Admin PIN: ",&pin);
                    validatePin("Confirm PIN: ",&cpin);
                    if(pin==cpin) break;
                    else printf("Mismatch in PIN!!\n");
                }
                sprintf(pinStr, "%04u", pin);
                generate_salt(pinSalt, sizeof(pinSalt));
                hash_password(pinStr, pinSalt, pinHash);
                goto end;
            default:
                printf("Wrong Input! choose an option from below.\n");
                break;
        }
    }
    end:
}

void authenticateAdminPin(){
    int adminPin;
    while(1){
        validatePin("Enter Admin PIN: ",&adminPin);
        char pinStr[5];
        sprintf(pinStr, "%04u", adminPin);
        if(verify_password(pinStr,pinSalt,pinHash)) return;
        else printf("Wrong PIN!!\n");
    }
}

