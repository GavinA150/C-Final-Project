//Gavin Aguilar
//FINAL PA 

//Define includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "helpers.h"

//Define starting capacity and variables, the capacity is confirmed to be 2 records long before dynamically expanding
int main (void) {
    Transaction *records = NULL;

    int count = 0;
    int capacity = 2;
    int sortChoice = 0;
    Transaction *sortedRecords = NULL;
    double inputAmount;
    char userReason[32];
    char userType[16];
    int userSelection;

    double userAccount = 0.0;

    //define malloc for records, this will be the dynamically increase the memory, starting at 2 for capacity and then increasing based on Transaction struct records
    records = malloc(capacity * sizeof(Transaction));

    //create a fail check just incase malloc fails
    if (records == NULL) {
        printf("Memory Allocation failed.");
        return 1;
    }

    //Begin startup, the file needs to load into the program before user provides any input. Showing a message of starting a new file if no files are found.
    if (LoadTransactions(&records, &count, &capacity, "transactions.txt")) {
        printf ("Previous files loaded sucessfully!");
    }

    else {
        printf("No previous transactions found, starting a new file...");
    }

    //After we load it, we want to restore the most recent bank balance in the file.
    if (count > 0) {
        userAccount = records[count - 1].balance;
    }

    //output welcome message
    printf("\nWelcome!\n");
    printf("Current Bank Balance: $%.2f\n", userAccount);

    //Create main menu, this will display and prompt user to choose a selection using a number, if the user doesnt select with a number an error message pops up
    //This will also contain a do while loop, keeping the program running until user selects 8.

    do {
    printf("Main Menu\n");
    printf("=====================\n");

    printf("1). Deposit Money\n");
    printf("2). Withdrawal Money\n");
    printf("3). Create Expense Record\n");
    printf("4). Create Gain Record\n");
    printf("5). View Transactions\n");
    printf("6). Sort Transactions by Amount\n");
    printf("7). Save Transactions\n");
    printf("8). Exit Program\n");

    printf("Please make a selection with assigned number: ");
    
    //create a scan with an exception, this is incase the user puts symbols that may crash the system, such as Words, Letters, Symbols, or Zero
    if (scanf("%d", &userSelection) != 1) {
        printf("Invalid Input, please enter a number.\n");

        while(getchar() != '\n');
        userSelection = 0;
    }


    

    //Create case switch statement, this will allow the program to run different options depending on what case is selected by userChoice, this also keeps code readable and prevents bloating from constant if else statements.
    switch(userSelection) {

        //case 1, Deposit Money
        case 1:
        printf("Please enter deposit amount $");
        if (scanf("%lf", &inputAmount) == 1 && inputAmount > 0) {
            userAccount = DepositMoney(&records, &count, &capacity, inputAmount, userAccount);
        }
        else {
            printf("Invalid Deposit amount\n");
            while (getchar() != '\n');
        }
        break;

        //case 2, Withdrawal Money
        case 2:
        printf("Please enter withdrawal amount $");
        if (scanf("%lf", &inputAmount) == 1 && inputAmount > 0)  {
            userAccount = WithdrawlMoney(&records, &count, &capacity, inputAmount, userAccount);
        }
        else {
            printf("Invlaid Withdrawal amount\n");
            while(getchar() != '\n');
        }
        break;

        //case 3, Create expense record
        case 3:
        printf("Please enter Expense amount $");

        if (scanf("%lf", &inputAmount) == 1 && inputAmount > 0) {
            
            while(getchar() != '\n');

            printf("Please enter the expence Type (Such as expense, bill, monthy payment, ect.): ");
            scanf( "%15[^\n]", userType);
            
            printf("Please enter the expense Reason (Such as Water bill, grocceries, new Tv, ect.): ");
            scanf(" %31[^\n]", userReason);

            userAccount = AddExpense(&records, &count, &capacity, userAccount, inputAmount, userReason, userType);
        }
        else {
            printf("Invalid Expense Amount");
            while(getchar() != '\n');
        }
        break;

        //case 4, Create gain record
        case 4:
        printf("Please enter Gain amount $");

        if (scanf("%lf", &inputAmount) == 1 && inputAmount > 0) {
            
            while(getchar() != '\n');

            printf("Please enter the Gain Type (Such as payment, gift, raise ect.): ");
            scanf(" %15[^\n]", userType);
            
            printf("Please enter the Gain Reason (Such as promotion, christmas bonus, intrest payment ect.): ");
            scanf(" %31[^\n]", userReason);

           userAccount = AddGain(&records, &count, &capacity, userAccount, inputAmount, userReason, userType);
        }
        else {
            printf("Invalid Gain Amount");
            while(getchar() != '\n');
        }
        break;

        //case 5, View transactions
        case 5:
        DisplayTransactions(records, count);
        break;

        //case 6, Sort transactions
        case 6:
        printf("Sort Transactions, Selection\n");
        printf("1). Biggest to Smallest\n");
        printf("2). Smallest to Biggest\n");
        printf("Select your Choice: ");

        if (scanf("%d", &sortChoice) != 1) {
            printf("Invalid selection. Please enter 1 or 2.\n");
            while (getchar() != '\n' && !feof(stdin)) {
            }
            break;
        }

        if (sortChoice != 1 && sortChoice != 2) {
            printf("Invalid selection. Please enter 1 or 2.\n");
            break;
        }

        if (count == 0) {
            DisplayTransactions(records, count);
            break;
        }

        sortedRecords = malloc((size_t)count * sizeof *sortedRecords);
        if (sortedRecords == NULL) {
            printf("Memory allocation failed. Transactions were not sorted.\n");
            break;
        }

        memcpy(sortedRecords, records, (size_t)count * sizeof *sortedRecords);

        /* The helper uses 1 for ascending and 2 for descending. */
        SortRecordsByAmount(sortedRecords, count, sortChoice == 1 ? 2 : 1);
        DisplayTransactions(sortedRecords, count);

        free(sortedRecords);
        sortedRecords = NULL;
        break;

        //case 7, Save File
        case 7:
        if (SaveTransactions(records, count, "transactions.txt")) {
            printf("Transactions saved sucessfully!");
        }
        else {
            printf("error saving transactions.");
        }
        break;


        //case 8, close file, this will also save the file before closing the application, just incase people forgot to save the file before closing.
        case 8:
        printf("Saving Transactions\n");

        if (SaveTransactions(records, count, "transactions.txt")) {
            printf("Transactions saved sucessfully!");
        }
        else {
            printf("error saving transactions.");
        }
        printf("Thank you! Have a great day!");
        break;
    }
    } while (userSelection != 8);




    free(records);
    return 0;
}
