#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef HELPERS_H
#define HELPERS_H



//Create struct, the helpers.h file will hold our struct, the blueprint of the income and expense records
typedef struct {
    char type[16];
    char reason[32];
    double amount;
    double balance;
    
} Transaction;

//Create prototype methods, these will define the methods found and will basically confirm that these functions exist and what data they hold and return, the real functions will be found in "helpers.c"
double DepositMoney (Transaction **records, int *count, int *capacity, double userDeposit, double userAccount);

double WithdrawlMoney (Transaction **records, int *count, int *capacity, double userWithdraw, double userAccount);

double AddExpense (Transaction **records, int *count, int *capacity, double userAccount, double userExpense, const char Reason[], const char Type[]);

double AddGain (Transaction **records, int *count, int *capacity, double userAccount, double userGain, const char Reason[], const char Type[]);

void DisplayTransactions (const Transaction records[], int count);

void SortRecordsByAmount (Transaction *records, int count, int selection);

int SaveTransactions (const Transaction records[], int count, const char fileName[]);

int LoadTransactions (Transaction **records, int *count, int *capacity, const char fileName[]);

int ArrayGrowth (Transaction **records, int *capacity);

#endif

