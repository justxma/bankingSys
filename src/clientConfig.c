#include "../include/clientConfig.h"

#include "../include/colors.h"
#include "../include/configDB.h"
#include "../include/cryptString.h"
#include "../include/hashTable.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// functions for creating hashing table , hash index , add note to table
void loadDataBase(dbConfig *dataBaseConfig, hashTable *table)
{

	// TODO:: corecting the creation of the database enviroment
	FILE *dataBase = fopen(DATABASE_FILE, "r");
	// if (!dataBase) {
	// 	printf(BOLD_RED
	// 	       "Error occurred when openning the dataBase file!\n" RESET);
	// 	exit(EXIT_FAILURE);
	// }
	if (!dataBase)
	{
		printf(BOLD_RED "dataBase file not found!\n" BOLD_GREEN "Creating dataBase file..." RESET);

		dataBase = fopen(DATABASE_FILE , "wb");

		if(!dataBase){
			perror("Error occured when creating dataBase file");
			exit(EXIT_FAILURE);
		}

		printf("dataBase file was created Succesfully!\n");
		// fclose(dataBase);
	}

	char *buffer = malloc(sizeof(char) * MAX_BUFFER_SIZE);

	uint32_t tempID;
	uint64_t tempCNP;
	int64_t tempSold;
	char	 tempIBAN[MAX_IBAN_LENGHT];
	char	 tempSurname[MAX_USER_NAME_LENGHT];
	char	 tempName[MAX_USER_NAME_LENGHT];
	char	 tempPassword[MAX_USER_PASS_LENGHT];

	if (dataBaseConfig->isEncrypted == 0) {
		// first time encryption
		while (fgets(buffer, MAX_BUFFER_SIZE, dataBase) != NULL) {
			int parsedArguments = sscanf(
				buffer, "%u " "%"SCNu64 " %s %s %s %s " "%"SCNu64,
				&tempID, &tempCNP, tempIBAN, tempSurname,
				tempName, tempPassword, &tempSold);

			if (parsedArguments != 7) {
				printf(BOLD_RED
				       "Error occurred when reading from data base!\n" RESET);
			}
			userAcc currentClient = createClient(tempID, tempCNP, tempIBAN,
				tempSurname, tempName, tempPassword, tempSold);
			if (addUser(table , currentClient)){
				printf("AddUser function error!\n");
				exit(EXIT_FAILURE);
			}
			// cryptString(&buffer);
			// printf("%s" , buffer);
		}
		// dataBaseConfig->isEncrypted = 1;
	} else {
		// the file is already encrypted - first of all decrypt it when load it in mememory
		while (fgets(buffer, MAX_BUFFER_SIZE, dataBase) != NULL) {
			decryptString(&buffer);
			sscanf(buffer, "%u " "%"SCNu64 " %s %s %s %s " "%"SCNu64,
			       &tempID, &tempCNP, tempIBAN, tempSurname,
			       tempName, tempPassword, &tempSold);
		}
	}
	// free(tempIBAN);
	// free(tempSurname);
	// free(tempName);
	// free(tempPassword);
	free(buffer);
	fclose(dataBase);
}

bool checkClient(hashTable *table, const char *targetIBAN){
	userAccPtr targetClient = findUser(table , targetIBAN);
	if(!targetClient){
		printf("User was not found!\n");
		return false;
	}
	printf("User was found!\n");
	return true;
}

// void printDataBase(userAccPtr *hashTable){
//   // printf(BOLD_GREEN "Data base from hash table(Cryptated)\n" RESET);
//   // for(int i = 0 ; i < tableSize ; ++i){
//   //   printf("ID : %d  CNP : %ld  IBAN : %s  Surname : %s  Name : %s  Password : %s  Sold : %.2lf\n" , hashTable[i]->ID , hashTable[i]->CNP , hashTable[i]->IBAN , hashTable[i]->surname , hashTable[i]->name , hashTable[i]->password , hashTable[i]->sold);
//   // }
//   printf(BOLD_GREEN "\n\nData base from hash table(Decryptated)\n" RESET);
//   char *buffer = malloc(sizeof(char) * MAX_BUFFER_SIZE);
//   for (int i = 0; i < 10; ++i)
//   {
//     sprintf(buffer, "%u %ld %s %s %s %s %ld", hashTable[i]->ID, hashTable[i]->CNP, hashTable[i]->IBAN, hashTable[i]->surname, hashTable[i]->name, hashTable[i]->password, hashTable[i]->sold);
//     printf("%s\n" , buffer);
//     // printf("ID : %d  CNP : %ld  IBAN : %s  Surname : %s  Name : %s  Password : %s  Sold : %.2lf\n", hashTable[i]->ID, hashTable[i]->CNP, hashTable[i]->IBAN, hashTable[i]->surname, hashTable[i]->name, hashTable[i]->password, hashTable[i]->sold);
//     cryptString(&buffer);
//     printf("%s\n" , buffer);
//     decryptString(&buffer);
//     printf("%s\n\n" , buffer);
//   }
// }


void displayDB(hashTable *table){
	if(table->size == 0 || table->count == 0){
		printf("\nTable is empty!\n\n");
		return ;
	}

	for(size_t i = 0 ; i < table->size ; ++i){
		clientList *current = table->users[i];
		if(current == NULL) continue;
		while(current != NULL){
			printf("\nClient Info : \nID : %d\nCNP : %ld\nIBAN : %s\nName : %s\nSurname : %s\nPassword : %s\nSold : %ld\n" , current->user->ID , current->user->CNP , current->user->IBAN , current->user->name , current->user->surname , current->user->password , current->user->sold);
			current = current->next;
		}
	}

}