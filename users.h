#ifndef USERS_H
#define USERS_H

#include"secure.h"
#include"account.h"

extern char adminUserName[20];
extern char salt[SALT_SIZE];
extern char hash[HASH_HEX_SIZE];
extern char pinSalt[SALT_SIZE];
extern char pinHash[HASH_HEX_SIZE];

void AdminRegister();//Used to register one admin(once registers it cannot register another person as admin).
void AdminLogin();//Used as a backend to login to admin menu.
void updateAdmin();//It is used to update admin details.
void authenticateAdminPin();//It is used to authenticate and verify admin by pin. 

#endif