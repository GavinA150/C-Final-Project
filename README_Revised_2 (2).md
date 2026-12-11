1. Program Purpose
   * Identify a problem that will be solved by your program?
   I will make an advanced banking program that will follow a user's bank allowance, this will follow the balance, withdrawls, deposits and total gain and loss total, this solves a problem of people who may have issues with budgeting

   * What will someone use your program to do?
    someone will use this program to run a simulation on banking budgeting

   * How does your program solve this problem?
   this program will solve the problem of people not being able to budget properly. With this simulation people who spend money recklessly have an idea of how to start with budgeting

2. Input, Output, and Memory Management
   * What input(s) will a user need to provide?
    User input will begin with initalization, with a start on how much money is in the bank of the person. This will then evolve into different inputs like withdrawing or depositing money

   * What output is the program expected to generate?
   The output will generate depending on user selection, by default it will display the money in the bank account and the physical cash a person has.

   * What variables will your program need to define?
   Variables needed to be defined will be plenty of doubles in the currency format, for both display and math

   * Identify which of your program's data will live on the stack and which data will live on the heap? Explain why.
   the program's oridinary variables will live on the stack such as the balance and amount variables, This is because the variables have automatically allocated memory. while the data that will live on the heap will the the Transaction records, this is due to it dynamically increasing and changing and grows as the user continues to add on more records of their transactions.

   * Estimate how many bytes your program will need to hold 10 records and 1,000 records. Show the arithmetic you used. You will check this estimate against the real numbers in Part 2.
    we will probably need 720 bytes for 10 records and 72,000 for 1000, this is due to the amount of doubles needed with balance, withdrawls, deposits, Expenses and Gain total and the timestamp of the transaction needing 8 bytes adding up to 40 bytes total, and then for the reason or note of the Gain and Expense that's an additional 32 bytes of characters, this is due to it being smaller notes not full on sentences (Grocceries, Dinner, Taxes, Bills, ect). Leading up to 72 total for one record.

3. Functions Needed
   * Example: `int addNumbers(int a, int b);`
   * List 5–8 functions your program will require.

   1. double AddMoney (double userDeposit, double userAccount);

   2. double WithdrawMoney (double userWithdraw, double userAccount);

   3. void AddExpense (Transaction **records, int *count, int *capacity, double *userAccount, double userExpense, const char Reason[]);

   4. void AddGain (Transaction **records, int *count, int *capacity, double *userAccount, double userGain, const char Reason[]);

   5. void DisplayTransactions (const Transaction records[], int count);

   6. void SortRecordsByAmmount (Transaction records[], int count);

   7. int SaveTransactions(const Transaction records[], int count, const char fileName[]);

   8. int LoadTransactions(Transaction **records, int *count, int *capacity, const char fileName[]);


   * Mark which function changes a value through a pointer, which function searches or sorts your records and which function you will write yourself without AI.
   both AddExpense and AddGain will use pointers, SortRecordsByAmount will be written without Ai, this function will use loops to examine the transaction array, compare the amounts and rearrange the array.

4. Data Structures
   * Define a simple struct to use in your program.
   * This struct should represent the “object” of your program
   * Example: a Student struct might have members such as name, age, grade.
   * Your struct must have at least one string member (a char array) and at least one numeric member.
   * Your records will be stored in an array that grows as the user adds records. Explain why a growing array fits your program better than a fixed-size array. Then name one situation where a linked list would be the better choice.

    The struct would be the "Transaction" struct, this will contain the type of transation (Deposit, Withdrawl, Expense, or Gain) and the reason for the transation. This will also include the amount it contained and the balance.
    Growing arrays will fit my program better due to the amount of dynamicly growing transactions that will be put in the program. This will do better than a fixed array. One situation where the linked list would be better is if the transactions needed to be edited or deleted as linked lists are better at changing values compared to arrays.

   typdef struct {
      char type[16];
      char reason[32];
      double amount;
      double balance
   } Transaction;


5. File Responsibilities - The following files are required in your project submission. Describe the purpose and contents of each file.
   * main.c 
    Main will hold the main code of the file. This will be the core of the program and will typically hold the user prompts and user selection.

   * helpers.h
    The header file, this will help both main and helper.c understand the exact data structures and function signatures.
   * helpers.c

    This file will hold the balance updates via pointers, and moves along the logic for all methods, 
    
   * The data file that your program saves records to and loads records from. Describe the format of one line in this file.
    Transactions.Txt will be the file that holds the records and loads records from. Transactions will be saved on their own line in the format shown below, this file will be read to restore previously saved transactions
   (Transaction Type, Reason, Amount, Account Balance after transaction)
   
   E.X: Expense|Groceries|45.50|254.20
        Deposit|Payday|200.00|454.20
        Expense|Gas Money|40.00|414.20

6. Test Plan - Write a table with at least 6 test cases that you will run in Part 2. Each row needs the input you will type, the output you expect and one sentence on why the case matters. Your table must include:
   * one case with normal input
   * one case with a boundary value (for example zero or a very large number)
   * one case with invalid input (for example a letter typed where a number is expected)
   * one case that views or searches the list while the list is empty
   * one case that adds enough records to force the array to grow
   * one case that quits the program, starts it again and confirms that the saved records were loaded

   # Normal input
   Expected input: (user starting balance): 100.000, Expense, 50.00
   Expected Output: Transaction Successful, New Bank Balance: 50.00

   # Boundry Value
   Expected Input: (user starting bank balance): 0, Deposit, 100.00
   Expected Output: Transaction Successful, new Bank Balance: 100.00

   # Invalid input
   Expected Input (User starting balance): ABC
   Expected Output: Error: Please Enter a Valid Number

   # Views list while empty
   Expected input: View, (No Transactions done)
   Expected Output: Error: No records found."

   # Array growing
   # This array starts with 2 records to initalize. it'll grow after the third record, I have determined the capacity will grow by 2 when reached
   Expected Input: Deposit, 200.00
   Expected Output: Transaction successful, new Bank Balance: 200.00 (Count = 1, Capacity = 2)
   Expected Input: Deposit, 50.00
   Expected output: Transaction successful, new Bank Balance: 250.00 (Count = 2, Capacity = 2)
   Expected input: Deposit, 100.00
   Expected output: Transaction successful, new Bank Balance: 350.00 (count = 3, Capacity = 4)

   
   # Quits, starts again and confirm saved records are loaded.
   # This will be displayed in 2 runs. The first one is when where a deposit is put in and the program quits and the loading confirming saved records are loaded
   
   # 1st Run
   Expected input: Deposit, 200.00
   Expected Output: Transaction sucessful, new Bank Balance: 200.00 
   Expected input: Q
   Expected Output: Have a good day! *Program closes*

   # 2nd Run
   Expected input: *Program is launched*
   Expected Output: Welcome! Bank Balance: 200.00 (Reads from Transactions.txt to find the last Bank Balance (Deposits))

7. Research Plan - Write a 250 words describing your strategy for using AI to help you to write the code for this project.
AI will be useful in helping write code for the project, especially if there is complex pieces of code I might need some extra help in understanding. It is also a very useful tool in debugging which is what I will use AI for a majority of time when im working on personal projects. Making sure that the program works properly without having to deal with C's vague error catcher. I will not however simpily copy and past code when working on this project, part of using AI as a tool for learning is to understand what the code is doing and to take responsibility for any code you use that is AI. So I will examine and write the code given, fixing any errors I find when code is generated. It'll also be used for testing, by giving different scenarios I can potentially catch any missing features I may find, ive found a majority of missing catch features by testing out vaious different scenarios. Making this effective in making sure the program has the most amount of features possible in the assignment. I will use AI to help me write any methods or structs that may need some extra work or if I have any features around the end of the assignment I want to add before calling it finished I would work with AI to safely work with the code to add that feature without bricking the entire program by accident. Part of working with AI is to always remember that AI is first and foremost a tool. Not the solution.

# Ai Prompts (Examples of Prompts I plan to use, more may be found in the final project if required)

1. "Can You suggest test cases that see if catch exceptions need to be added or fixed?"

2. "How can I save records into a file and load them in when the program restarts?"

3. "Are there any extra features that can be added without putting the code at risk?"

4. "Draft a plan for the structure of the code."

5. "Help me write the DisplayTransactions Method"
