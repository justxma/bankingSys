#include "./include/clientConfig.h"
#include "./include/colors.h" //text colors , weights
#include "./include/configDB.h"
#include "./include/cryptString.h"
#include "./include/hashTable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

// void cript_database (different file with separated header files)
// void decript_database (same as cript_database function)

// userAcc_ptr __add_client_to_dataBase

// userAcc_ptr __delete_client_from_dataBase

// User acctions :
// userAcc_ptr solt_integoration
// userAcc_ptr withdraw_from_account
// userAcc_ptr add_money_to_account
// void convert_iban_PDF(struct clinet)

// TODO: Aux function:
// search_client_in_dataBase

// Functions for UI
void clientUIFunction(hashTable *table)
{
  // printf("\nYou're in the client section of the program!\n");

	printf("Enter the IBAN for logging in: ");
	char *targetIBAN = malloc(sizeof(char) * MAX_IBAN_LENGHT);
	scanf("%s",  targetIBAN);

	if(!checkClient(table , targetIBAN)){
		printf("Can not login!\n");
		// register log
		return ;
	}

//   if(checkClient(hashTable , (*tableSize)) == 1){
  
//   } else if(checkClient(hashTable , *(tableSize))){
//     printf(BOLD_RED "Table for now is empty!\nFirst insert users to acces the data base!\n" RESET);
//   } else {
//     printf(BOLD_RED "Any jailbreak attempt will be stopped and recoreded!\n" RESET);
//     // register in log file
//   }
	free(targetIBAN);
  	return;
}

void adminUIFunction(dbConfig *config, hashTable *table)
{
	// printf("\nYou're in the admin section of the program!\n");
	loadDataBase(config, table);
	char *targetIBAN = malloc(sizeof(char) * MAX_IBAN_LENGHT);
	printf("Enter the IBAN for the searched user : ");
	scanf("%s" , targetIBAN);
	if(!checkClient(table , targetIBAN)){
		printf("Invalid user!\n");
		return;
	}
	free(targetIBAN);
}

void displayBankingLogo(){
  printf(BOLD_GREEN "\n     ____              _    _                             _                 \n    | __ )  __ _ _ __ | | _(_)_ __   __ _   ___ _   _ ___| |_ ___ _ __ ___  \n    |  _ \\ / _` | '_ \\| |/ / | '_ \\ / _` | / __| | | / __| __/ _ \\ '_ ` _ \\ \n    | |_) | (_| | | | |   <| | | | | (_| | \\__ \\ |_| \\__ \\ ||  __/ | | | | |\n    |____/ \\__,_|_| |_|_|\\_\\_|_| |_|\\__, | |___/\\__, |___/\\__\\___|_| |_| |_|\n                                    |___/       |___/\n\n" RESET);
  // sleep(1);
  // printf(BOLD "\n\nBanking Login...\n\n" RESET);
}


int main(void)
{
	displayBankingLogo();
	hashTable *table = initTable(NULL);
	if (!table) {
		printf(BOLD_RED
		       "Error occurred when creating the hash table!\n" RESET);
		exit(EXIT_FAILURE);
	}
	// load data base config
	dbConfig config;
	verifyFile(&config);

	sleep(1);
	printf("\nLogin:\n Press 1 for client servicies\n Press 2 for admin servicies\nOption : ");

	char option;
	scanf("%c", &option);
	if (option == '1') {
		clientUIFunction(table);
	} else if (option == '2') {
		adminUIFunction(&config, table);
	} else {
		printf(BOLD_RED "Any jailbreak attempts are recorded!\n" RESET);
		// .log file registration
	}
	// printDataBase(hashTable);
	// saveConfig(&config);
	freeTable(table);
	return 0;
}
