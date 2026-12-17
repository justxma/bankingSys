#include "../include/hashTable.h"

#include "../include/clientConfig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

uint64_t defaultFunction(key clientKey , value seed){
	uint64_t hash = (uint64_t)seed;

	if (clientKey == NULL)
		return 0;

	for(size_t i = 0 ; clientKey[i] != '\0' ; ++i)
		hash = ((hash << 5) + hash) ^ (uint8_t)clientKey[i];

	return hash;
}

userAcc createClient(uint32_t id, uint64_t cnp, const char *iban,
			      const char *surname, const char *name,
			      const char *pass, int64_t sold)
{
	userAcc u = {0};
	u.ID	  = id;
	u.CNP	  = cnp;
	u.sold	  = sold;

	if (iban) {
		strncpy(u.IBAN, iban, MAX_IBAN_LENGHT - 1);
		u.IBAN[MAX_IBAN_LENGHT - 1] = '\0';
	}
	if (surname) {
		strncpy(u.surname, surname, MAX_USER_NAME_LENGHT - 1);
		u.surname[MAX_USER_NAME_LENGHT - 1] = '\0';
	}
	if (name) {
		strncpy(u.name, name, MAX_USER_NAME_LENGHT - 1);
		u.name[MAX_USER_NAME_LENGHT - 1] = '\0';
	}
	if (pass) {
		strncpy(u.password, pass, MAX_USER_PASS_LENGHT - 1);
		u.password[MAX_USER_PASS_LENGHT - 1] = '\0';
	}
	return u;
}

userAccPtr createNode(userAcc currentClient)
{
	userAccPtr targetClient = malloc(sizeof(struct userAcc));
	if (!targetClient)
	{
		perror("Node failure!");
		// function to clean up everythink
		exit(EXIT_FAILURE);
	}

	targetClient->CNP = currentClient.CNP;
	targetClient->ID = currentClient.ID;
	targetClient->sold = currentClient.sold;

	strncpy(targetClient->IBAN , currentClient.IBAN , MAX_IBAN_LENGHT - 1);
	targetClient->IBAN[MAX_IBAN_LENGHT - 1] = '\0';

	strncpy(targetClient->name , currentClient.name , MAX_USER_NAME_LENGHT - 1);
	targetClient->name[MAX_USER_NAME_LENGHT - 1] = '\0';

	strncpy(targetClient->surname , currentClient.surname , MAX_USER_NAME_LENGHT - 1);
	targetClient->surname[MAX_USER_NAME_LENGHT - 1] = '\0';
	
	strncpy(targetClient->password , currentClient.password , MAX_USER_PASS_LENGHT - 1);
	targetClient->password[MAX_USER_PASS_LENGHT - 1] = '\0';

	return targetClient;
}

hashTable *initTable(hashFunction customerHashing){
	hashTable *table = malloc(sizeof(hashTable));
	if(!table){
		perror("Failed to allocate hash table!");
		exit(EXIT_FAILURE);
	}

	table->size = INITIAL_BANK_CAPACITY;
	table->count = 0;
	table->hashingFunction = (customerHashing == NULL) ? defaultFunction : customerHashing;

	table->users = calloc(table->size , sizeof(clientList *));

	if(!table->users){
		free(table);
		perror("Failed to allocate table buckets!");
		exit(EXIT_FAILURE);
	}

	return table;
}

bool addUser(hashTable *table, userAcc targetClient)
{
	if(!table || ! table->users){
		perror("Table or users entryes are corrupted!");
		// free all the resources
		exit(EXIT_FAILURE);
	}

	uint32_t hashIndex = table->hashingFunction(targetClient.IBAN , DEFAULT_HASH_SEED) % table->size;

	clientList *newClient = malloc(sizeof(struct clientList));

	if(!newClient) return false;

	newClient->user = createNode(targetClient);
	newClient->next = table->users[hashIndex];
	table->users[hashIndex] = newClient;
	table->count++;

	return true;
}

userAccPtr findUser(const hashTable *table , const char *targetIBAN){
	if(!table || !table->users || !targetIBAN){
		perror("Memory failure in findUser");
		exit(EXIT_FAILURE);
	}

	uint32_t index = table->hashingFunction((key) targetIBAN ,(value) DEFAULT_HASH_SEED) % table->size;

	clientList *current = table->users[index];
	while(current != NULL){
		if(strcmp(current->user->IBAN , targetIBAN) == 0)
			return current->user;
		current = current->next;
	}
	return NULL;
}

void freeTable(hashTable *table){
	if(!table){
		perror("Table is already empty!");
		return ;
	}

	for(size_t i = 0 ; i < table->size ; ++i){
		clientList *current = table->users[i];
		while(current != NULL){
			clientList *nextNode = current->next;
			free(current->user);
			free(current);
			current = nextNode;
		}
	}
	free(table->users);
	free(table);
}
