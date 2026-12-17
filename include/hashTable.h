#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "clientConfig.h"
#include <stdbool.h>
#include <stdint.h>

#define INITIAL_BANK_CAPACITY 1000
#define DEFAULT_HASH_SEED 739

typedef char *key;
typedef int   value;
typedef uint64_t (*hashFunction)(key, value);

typedef struct clientList{
	userAcc *user;
	struct clientList *next; 
}clientList;

typedef struct hashTable {
	clientList	    **users;
	uint32_t     	size;
	uint32_t 		count;
	hashFunction 	hashingFunction;
} hashTable;

uint64_t defaultFunction(key clientKey , value seed);
userAccPtr createNode(userAcc user);
userAcc createClient(uint32_t id, uint64_t cnp, const char *iban,
			      const char *surname, const char *name,
			      const char *pass, int64_t sold);

hashTable *initTable(hashFunction clientHashing);
bool addUser(hashTable *hashTable, userAcc targetClient);
userAccPtr findUser(const hashTable *table , const char *targetIBAN);
void freeTable(hashTable *table);

#endif
