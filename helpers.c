//Define Includes
#include <stdio.h>
#include "helpers.h"

//Define methods, order may be different compared to helpers.h

//Create ArrayGrowth method, this will be responsible for growing the array that holds the records by multiplying it by 2 it when it gets close to being full. 2 -> 4 -> 8 -> 16
int ArrayGrowth (Transaction **records, int *capacity) {
    int increasedArray = (*capacity) * 2;

    Transaction *temp = realloc(*records, increasedArray * sizeof(Transaction));

    //create fail catch if temp is null, this prevents data loss
    if (temp == NULL) {
        return 0;
    }

    //Update original pointer into new capacity (temp) and increase the capacity of the array
    *records = temp;
    *capacity = increasedArray;

    return 1;
}

// This method Adds a deposit to the account and stores one transaction record.
double DepositMoney (Transaction **records, int *count, int *capacity, double userDeposit, double userAccount) {

    //error catches if the user deposit is less than zero or if memory allocation fails
    if (userDeposit <= 0.0) {
        printf("Deposit amount must be greater than zero.\n");
        return userAccount;
    }

    if (*count >= *capacity) {
        if (!ArrayGrowth(records, capacity)) {
            printf("Memory allocation failed. Deposit was not completed.\n");
            return userAccount;
        }
    }


    double updatedAccount = userAccount + userDeposit;

    //Put results into file,
    strcpy((*records)[*count].type, "Deposit");
    strcpy((*records)[*count].reason, "Bank Deposit");
    (*records)[*count].amount = userDeposit;
    (*records)[*count].balance = updatedAccount;
    (*count)++;

    printf("Deposit successful. New bank balance: %.2f\n", updatedAccount);
    return updatedAccount;
}

// create WithdrawalMoney, this method will add a withdrawal to the account and stores one transaction record
double WithdrawlMoney (Transaction **records, int *count, int *capacity, double userWithdrawal, double userAccount) {

      //Reject invalid withdrawals and prevent overdrawing the account.
    if (userWithdrawal <= 0.0) {
        printf("Withdrawal amount must be greater than zero.\n");
        return userAccount;
    }

    if (userWithdrawal > userAccount) {
        printf("Insufficient funds. Withdrawal was not completed.\n");
        return userAccount;
    }

    if (*count >= *capacity) {
        if(!ArrayGrowth(records, capacity)) {
            printf("Memory allocation failed. Withdraw was not completed.\n");
            return userAccount;
        }
    }

    double updatedAccount = userAccount - userWithdrawal;

    //Put results into file.
    strcpy((*records)[*count].type, "Withdrawl");
    strcpy((*records)[*count].reason, "Bank Withdrawl");
    (*records)[*count].amount = userWithdrawal;
    (*records)[*count].balance = updatedAccount;
    (*count)++;

     printf("Withdrawal successful. New bank balance: %.2f\n", updatedAccount);
    return updatedAccount;
}
    //create AddExpense, this method will add a custom expense to the account and stores a transaction record, the difference being that it'll allow user to input their type (such as Loss, Expense, Monthly Payment) and reason (Emergency, Grocceries, Bills, Donation) that way it'll be much easier to search for.
    //The reason the two methods are seperate from both DepositMoney and WithdrawalMoney is for the sake of simplicity and user interaction, A user might want to make a withdrawal and fail to put it as their type and reason, making it harder to keep track of.
    //Allowing a fast track to deposit and withdrawal (which are the most common uses for a bank account) makes user interaction much faster compared to a user needing to input Deposit/Withdrawal for their reason multiple times

    //This method is written by me, by building off the other two methods but adding the needed extra functions, such as allowing the type and reason to be added in depending on user input.
    double AddExpense (Transaction **records, int *count, int *capacity, double userAccount, double userExpense, const char Reason[], const char Type[]) {

        //create catch exceptions if expense amounts are less than zero or memory allocation has an issue
        if (userExpense <= 0.0) {
            printf("Expense amounts must be greater than zero.\n");
            return userAccount;
        }

        if (userExpense > userAccount) {
            printf("Insufficient funds. Expense was not recorded.\n");
            return userAccount;
        }

        if  (*count >= *capacity) {
            if(!ArrayGrowth(records, capacity)) {
                printf("Memory allocation failed. Record not saved.");
                return userAccount;
            }
        }

        double updatedAccount = userAccount - userExpense;

        //Input results into the file, this will differ slightly from the DepositMoney and WithdrawalMoney methods as they will be based on user inputs.
        strcpy((*records)[*count].type, Type);
        strcpy((*records)[*count].reason, Reason);
        (*records)[*count].amount = userExpense;
        (*records)[*count].balance = updatedAccount;
        (*count)++;

        printf("Expense Record saved. New bank balance: %.2f\n", updatedAccount);
        return updatedAccount;
    }

    //create AddGain this will add a custom gain record into the account.
    double AddGain (Transaction **records, int *count, int *capacity, double userAccount, double userGain, const char Reason[], const char Type[]) {
        //create catch exceptions if expense amounts are less than zero or memory allocation has an issue

        if (userGain <= 0.0) {
            printf("Gain amounts must be greater than zero.\n");
            return userAccount;
        }

        if  (*count >= *capacity) {
            if(!ArrayGrowth(records, capacity)) {
                printf("Memory allocation failed. Record not saved.");
                return userAccount;
            }
        }

        double updatedAccount = userAccount + userGain;

        //Input results into the file, this will differ slightly from the DepositMoney and WithdrawalMoney methods as they will be based on user inputs.
        strcpy((*records)[*count].type, Type);
        strcpy((*records)[*count].reason, Reason);
        (*records)[*count].amount = userGain;
        (*records)[*count].balance = updatedAccount;
        (*count)++;

        printf("Gain Record saved. New bank balance: %.2f\n", updatedAccount);
        return updatedAccount;
    }

    //create DisplayTransactions, this will allow the user to see all transactions, this will read off the dynamic array in the system
    void DisplayTransactions (const Transaction records[], int count) {

        //create catch if no records were added.
        if (count == 0) {
            printf("No Transactions found.\n");
            return;
        }
        
        //create a for loop to read all transactions in the array
        for (int i = 0; i < count; i++) {
            printf("Transaction #%d\n", i + 1);
            printf("Type: %s\n", records[i].type);
            printf("Reason: %s\n", records[i].reason);
            printf("Amount: $%.2f\n", records[i].amount);
            printf("Balance: $%.2f\n", records[i].balance);
            
        }
    }

// Sort records by amount in ascending or descending order.
void SortRecordsByAmount (Transaction *records, int count, int selection) {
    if (records == NULL || count <= 1) {
        if (count == 0) {
            printf("No transactions found.\n");
        }
        return;
    }

    //begin for loop to swap the transactions depending on the size of the amount, along with following user prompt. If selection is anything other than 1 or 2, the method returns to main with an invalid error.
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            int shouldSwap;

            if (selection == 1) {
                shouldSwap = records[j].amount > records[j + 1].amount;
            } else if (selection == 2) {
                shouldSwap = records[j].amount < records[j + 1].amount;
            }
            else {
                printf("Invalid Selection, selection must be either '1' or '2' only.");
                return;
            }

            if (shouldSwap) {
                Transaction temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }


}

//Create SaveTransactions method, this will save the transaction records and put them into a file.
int SaveTransactions (const Transaction records[], int count, const char fileName[]) {

    FILE *file = fopen(fileName, "w");

    //create error check if file cannot be opened or overwrite the contents (such as putting the file in read only)
    if (file == NULL) {
        printf("Error opening file for saving");
        return 0;
    }

    //create logic to write all contents into the file, divided by the pipe '|' if a user wishes to add puncuation to their reasons or types.
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s|%s|%.2f|%.2f\n", records[i].type, records[i].reason, records[i].amount, records[i].balance);
    }

    //close file and confirm file saving is sucessful
    fclose(file);

    printf("Transactions have been saved sucessfully to the file\n");
    return 1;
}

//create the LoadTransactions method, this will read the file 
int LoadTransactions (Transaction **records, int *count, int *capacity, const char fileName[]) {
    FILE *file = fopen(fileName, "r");

    if (file == NULL) {
        printf("Could not open %s. Starting with no saved transactions.\n", fileName);
        *count = 0;
        return 0;
    }

    if (*records == NULL) {
        *records = malloc(*capacity * sizeof(Transaction));

        if (*records == NULL) {
            printf("Memory allocation failed while loading transactions.\n");
            fclose(file);
            *count = 0;
            return 0;
        }
    }

    *count = 0;

    char line[256];

    while (fgets(line, sizeof(line), file) != NULL) {
        char type[16];
        char reason[32];
        double amount;
        double balance;

        int fieldsRead = sscanf(
            line,
            " %15[^|]|%31[^|]|%lf|%lf",
            type,
            reason,
            &amount,
            &balance
        );

        if (fieldsRead != 4) {
            printf("Skipping invalid transaction line.\n");
            continue;
        }

        if (*count >= *capacity) {
            if (!ArrayGrowth(records, capacity)) {
                printf("Memory allocation failed while loading transactions.\n");
                fclose(file);
                return 0;
            }
        }

        strcpy((*records)[*count].type, type);
        strcpy((*records)[*count].reason, reason);
        (*records)[*count].amount = amount;
        (*records)[*count].balance = balance;
        (*count)++;
    }

    fclose(file);
    printf("Transactions loaded successfully.\n");
    return 1;
}

