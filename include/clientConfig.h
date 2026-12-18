#ifndef CLIENT_CONFIG_H
#define CLIENT_CONFIG_H

#include "configDB.h"
#include <stdbool.h>
#include <stdint.h>

// DEFINE SECTION
#define MAX_USER_NAME_LENGHT 64
#define MAX_USER_PASS_LENGHT 128
#define MAX_IBAN_LENGHT	     25
#define MAX_BUFFER_SIZE	     140
#define DATABASE_FILE	     "dataBase/dataBase.txt"

typedef struct hashTable hashTable;

#pragma pack(push, 1)
typedef struct userAcc {
	uint32_t ID;
	uint64_t CNP;
	char	 IBAN[MAX_IBAN_LENGHT];
	char	 surname[MAX_USER_NAME_LENGHT];
	char	 name[MAX_USER_NAME_LENGHT];
	char	 password[MAX_USER_PASS_LENGHT];
	int64_t	 sold;
} userAcc, *userAccPtr;

#pragma pack(pop)

// functions

void	  loadDataBase(dbConfig *dataBaseConfig, hashTable *table);
bool checkClient(hashTable *table, const char *targetIBAN);

void displayDB(hashTable *table);

#endif
