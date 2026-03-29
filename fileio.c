#include"fileio.h"
#include<stdio.h>
#include"users.h"

void loadAccounts(){

    FILE *file;
    size_t read;

    //---------------Accounts.bin---------------

    file = fopen("accounts.bin","rb");
    if (!file) {
        //perror("File open failed");
        return;
    }
    read = fread(adminUserName, sizeof(adminUserName), 1, file);
    if (read != 1) {
        perror("Read failed");
    }
    memset(salt, 0, sizeof(salt));
    memset(hash, 0, sizeof(hash));
    memset(pinSalt, 0, sizeof(pinSalt));
    memset(pinHash, 0, sizeof(pinHash));



    unsigned int saltLen, hashLen,pinSaltLen,pinHashLen;

    read = fread(&saltLen, sizeof(saltLen), 1, file);
    if (read != 1) {
        perror("Read failed");
    }
    if (saltLen > SALT_SIZE) saltLen = SALT_SIZE; 
    read = fread(salt, 1, saltLen, file);
    if (read != saltLen) {
        perror("Read failed");
    }
    salt[SALT_SIZE-1] = '\0';


    read = fread(&hashLen, sizeof(hashLen), 1, file);
    if (read != 1) {
        perror("Read failed");
    }
    if (hashLen > HASH_HEX_SIZE) hashLen = HASH_HEX_SIZE;
    read = fread(hash, 1, hashLen, file);
    if (read != hashLen) {
        perror("Read failed");
    }
    hash[HASH_HEX_SIZE-1] = '\0';

    read = fread(&pinSaltLen, sizeof(pinSaltLen), 1, file);
    if (read != 1) {
        perror("Read failed");
    }
    if (pinSaltLen > SALT_SIZE) pinSaltLen = SALT_SIZE; // safety
    read = fread(pinSalt, 1, pinSaltLen, file);
    if (read != pinSaltLen) {
        perror("Read failed");
    }
    pinSalt[SALT_SIZE-1] = '\0';

    read = fread(&pinHashLen, sizeof(pinHashLen), 1, file);
    if (read != 1) {
        perror("Read failed");
    }
    if (pinHashLen > HASH_HEX_SIZE) pinHashLen = HASH_HEX_SIZE;
    read = fread(pinHash, 1, pinHashLen, file);
    if (read != pinHashLen) {
        perror("Read failed");
    }
    pinHash[HASH_HEX_SIZE-1] = '\0';

    read = fread(&totalAccounts, sizeof(totalAccounts), 1, file);
    if (read != 1) {
        perror("Read failed");
    }

    read = fread(accounts, sizeof(Account), totalAccounts, file);

    if (read != totalAccounts) {
        perror("Read failed");
    }

    fclose(file);

    //---------------Transactions.bin---------------

    file = fopen("transactions.bin", "rb");
    if (!file) {
        //perror("File open failed");
        return ;
    }
    read = fread(totalTransactions, sizeof(unsigned int), totalAccounts, file);
    if (read != totalAccounts) {
        perror("Read failed");
    }
    for(unsigned int i=0;i<totalAccounts;i++){

        for(unsigned int j=0;j<totalTransactions[i];j++){

            read = fread(&transactions[i][j], sizeof(Transaction), 1, file);

            if (read != 1) {
                perror("Read failed");
            }
        }
    }

    fclose(file);

}

void saveAccounts(){
    FILE *file;
    size_t written;

    //---------------Accounts.bin---------------

    file = fopen("accounts.bin", "wb");
    if (!file) {
        perror("File open failed");
        return;
    }

    written = fwrite(adminUserName, sizeof(adminUserName), 1, file);
    if (written != 1) {
        perror("Write failed");
    }
    unsigned int saltLen = strlen(salt) + 1;
    written = fwrite(&saltLen, sizeof(saltLen), 1, file);
    if (written != 1) {
        perror("Write failed");
    }
    written = fwrite(salt, 1, saltLen, file);
    if (written != saltLen) {
        perror("Write failed");
    }
    
    unsigned int hashLen = strlen(hash) + 1;
    written = fwrite(&hashLen, sizeof(hashLen), 1, file);
    if (written != 1) {
        perror("Write failed");
    }
    written = fwrite(hash, 1,hashLen, file);
    if (written != hashLen) {
        perror("Write failed");
    }

    unsigned int pinSaltLen = strlen(pinSalt) + 1;
    written = fwrite(&pinSaltLen, sizeof(pinSaltLen), 1, file);
    if (written != 1) {
        perror("Write failed");
    }
    written = fwrite(pinSalt, 1, pinSaltLen, file);
    if (written != pinSaltLen) {
        perror("Write failed");
    }

    unsigned int pinHashLen = strlen(pinHash) + 1;
    written = fwrite(&pinHashLen, sizeof(pinHashLen), 1, file);
    if (written != 1) {
        perror("Write failed");
    }
    written = fwrite(pinHash, 1, pinHashLen, file);
    if (written != pinHashLen) {
        perror("Write failed");
    }
    
    written = fwrite(&totalAccounts, sizeof(totalAccounts), 1, file);
    if (written != 1) {
        perror("Write failed");
    }
    
    written = fwrite(accounts, sizeof(Account), totalAccounts, file);
    if (written != totalAccounts) {
        perror("Write failed");
    }

    fclose(file);
   
    //---------------Transactions.bin---------------

    file = fopen("transactions.bin", "wb");
    if (!file) {
        perror("File open failed");
        return;
    }
    written = fwrite(totalTransactions, sizeof(unsigned int), totalAccounts, file);
    if (written != totalAccounts) {
        perror("Write failed");
    }
    for(unsigned int i=0;i<totalAccounts;i++){

        for(unsigned int j=0;j<totalTransactions[i];j++){

            written = fwrite(&transactions[i][j], sizeof(Transaction), 1, file);

            if (written != 1) {
                perror("Write failed");
            }
        }
    }

    fclose(file);
}