// Bank-account program reads a random-access file sequentially,
// updates data already written to the file, creates new data to
// be placed in the file, and deletes data previously in the file.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// clientData structure definition
struct clientData
{
    unsigned int acctNum; // account number
    char lastName[15];    // account last name
    char firstName[10];   // account first name
    double balance;       // account balance
}; // end structure clientData

// prototypes
unsigned int enterChoice(void);
void textFile(FILE *readPtr);
void updateRecord(FILE *fPtr);
void newRecord(FILE *fPtr);
void deleteRecord(FILE *fPtr);

// 🔥 NEW PROTOTYPE
void highestBalance(FILE *fPtr);
void searchRecord(FILE *fPtr);
void negativeBalances(FILE *fPtr);
void totalBalance(FILE *fPtr);
void transferFunds(FILE *fPtr);
void applyInterest(FILE *fPtr);
void generateReport(FILE *fPtr);
void setSavingsGoal(FILE *fPtr);

int main(int argc, char *argv[])
{
    FILE *cfPtr;         // credit.dat file pointer
    unsigned int choice; // user's choice

    if ((cfPtr = fopen("credit.dat", "rb+")) == NULL)
    {
        printf("%s: File could not be opened.\n", argv[0]);
        exit(-1);
    }

    // 🔥 changed from 5 to 6
    while ((choice = enterChoice()) != 13)
    {
        switch (choice)
        {
        case 1:
            textFile(cfPtr);
            break;

        case 2:
            updateRecord(cfPtr);
            break;

        case 3:
            newRecord(cfPtr);
            break;

        case 4:
            deleteRecord(cfPtr);
            break;

        // 🔥 NEW CASE
        case 5:
            highestBalance(cfPtr);
            break;

        case 6:
            searchRecord(cfPtr);
            break;

        case 7:
            negativeBalances(cfPtr);
            break;

        case 8:
            totalBalance(cfPtr);
            break;

        case 9:
            transferFunds(cfPtr);
            break;

        case 10:
            applyInterest(cfPtr);
            break;

        case 11:
            generateReport(cfPtr);
            break;

        case 12:
            setSavingsGoal(cfPtr);
            break;

        default:
            puts("Incorrect choice");
            break;
        }
    }

    fclose(cfPtr);
}

// 🔥 NEW FUNCTION (HIGHEST BALANCE)
void highestBalance(FILE *fPtr)
{
    struct clientData client;
    struct clientData maxClient = {0, "", "", 0.0};

    // move pointer to beginning
    rewind(fPtr);

    // read all records
    while (fread(&client, sizeof(struct clientData), 1, fPtr))
    {
        if (client.acctNum != 0 && client.balance > maxClient.balance)
        {
            maxClient = client;
        }
    }

    // display result
    if (maxClient.acctNum == 0)
    {
        printf("No accounts found.\n");
    }
    else
    {
        printf("\nHighest Balance Account:\n");
        printf("%-6d%-16s%-11s%10.2f\n",
               maxClient.acctNum,
               maxClient.lastName,
               maxClient.firstName,
               maxClient.balance);
    }
}

// search for a record
void searchRecord(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};
    unsigned int account;
    char lastName[15];
    int choice;

    printf("Search by:\n1 - Account number\n2 - Last name\n? ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("Enter account number (1-100): ");
        scanf("%u", &account);

        fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
        fread(&client, sizeof(struct clientData), 1, fPtr);

        if (client.acctNum == 0)
        {
            printf("Account #%u does not exist.\n", account);
        }
        else
        {
            printf("%-6d%-16s%-11s%10.2f\n",
                   client.acctNum,
                   client.lastName,
                   client.firstName,
                   client.balance);
        }
    }
    else if (choice == 2)
    {
        printf("Enter last name: ");
        scanf("%14s", lastName);

        rewind(fPtr);
        int found = 0;

        while (fread(&client, sizeof(struct clientData), 1, fPtr))
        {
            if (client.acctNum != 0 && strcmp(client.lastName, lastName) == 0)
            {
                printf("%-6d%-16s%-11s%10.2f\n",
                       client.acctNum,
                       client.lastName,
                       client.firstName,
                       client.balance);
                found = 1;
            }
        }

        if (!found)
        {
            printf("No account found with last name %s.\n", lastName);
        }
    }
    else
    {
        puts("Invalid choice");
    }
}

// show accounts with negative balance
void negativeBalances(FILE *fPtr)
{
    struct clientData client;
    int found = 0;

    rewind(fPtr);

    printf("\nAccounts with Negative Balance:\n");
    printf("%-6s%-16s%-11s%10s\n", "Acct", "Last Name", "First Name", "Balance");

    while (fread(&client, sizeof(struct clientData), 1, fPtr))
    {
        if (client.acctNum != 0 && client.balance < 0)
        {
            printf("%-6d%-16s%-11s%10.2f\n",
                   client.acctNum,
                   client.lastName,
                   client.firstName,
                   client.balance);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No accounts with negative balance.\n");
    }
}

// show total balance of all accounts
void totalBalance(FILE *fPtr)
{
    struct clientData client;
    double total = 0.0;
    int count = 0;

    rewind(fPtr);

    while (fread(&client, sizeof(struct clientData), 1, fPtr))
    {
        if (client.acctNum != 0)
        {
            total += client.balance;
            count++;
        }
    }

    printf("\nTotal Balance of All Accounts: %.2f\n", total);
    printf("Number of Accounts: %d\n", count);
}

// transfer funds between accounts
void transferFunds(FILE *fPtr)
{
    unsigned int fromAccount, toAccount;
    double amount;
    struct clientData fromClient = {0, "", "", 0.0};
    struct clientData toClient = {0, "", "", 0.0};

    printf("Enter account to transfer from (1-100): ");
    scanf("%u", &fromAccount);
    printf("Enter account to transfer to (1-100): ");
    scanf("%u", &toAccount);
    printf("Enter amount to transfer: ");
    scanf("%lf", &amount);

    if (fromAccount == toAccount)
    {
        puts("Cannot transfer to the same account.");
        return;
    }

    // Read from account
    fseek(fPtr, (fromAccount - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&fromClient, sizeof(struct clientData), 1, fPtr);

    if (fromClient.acctNum == 0)
    {
        printf("From account #%u does not exist.\n", fromAccount);
        return;
    }

    if (fromClient.balance < amount)
    {
        printf("Insufficient funds in account #%u.\n", fromAccount);
        return;
    }

    // Read to account
    fseek(fPtr, (toAccount - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&toClient, sizeof(struct clientData), 1, fPtr);

    if (toClient.acctNum == 0)
    {
        printf("To account #%u does not exist.\n", toAccount);
        return;
    }

    // Perform transfer
    fromClient.balance -= amount;
    toClient.balance += amount;

    // Write back
    fseek(fPtr, (fromAccount - 1) * sizeof(struct clientData), SEEK_SET);
    fwrite(&fromClient, sizeof(struct clientData), 1, fPtr);

    fseek(fPtr, (toAccount - 1) * sizeof(struct clientData), SEEK_SET);
    fwrite(&toClient, sizeof(struct clientData), 1, fPtr);

    printf("Transfer successful.\n");
    printf("From Account #%u new balance: %.2f\n", fromAccount, fromClient.balance);
    printf("To Account #%u new balance: %.2f\n", toAccount, toClient.balance);
}

// apply interest to all accounts
void applyInterest(FILE *fPtr)
{
    struct clientData client;
    double rate;

    printf("Enter annual interest rate (e.g., 0.05 for 5%%): ");
    scanf("%lf", &rate);

    rewind(fPtr);

    while (fread(&client, sizeof(struct clientData), 1, fPtr))
    {
        if (client.acctNum != 0 && client.balance > 0)
        {
            double interest = client.balance * rate;
            client.balance += interest;

            // Write back
            fseek(fPtr, -(long)sizeof(struct clientData), SEEK_CUR);
            fwrite(&client, sizeof(struct clientData), 1, fPtr);
        }
    }

    printf("Interest applied at %.2f%% to all positive balance accounts.\n", rate * 100);
}

// generate financial report
void generateReport(FILE *fPtr)
{
    struct clientData client;
    double totalBalance = 0.0;
    double totalPositive = 0.0;
    double totalNegative = 0.0;
    int count = 0;
    int positiveCount = 0;
    int negativeCount = 0;
    double maxBalance = -1e9;
    double minBalance = 1e9;

    rewind(fPtr);

    while (fread(&client, sizeof(struct clientData), 1, fPtr))
    {
        if (client.acctNum != 0)
        {
            totalBalance += client.balance;
            count++;

            if (client.balance > 0)
            {
                totalPositive += client.balance;
                positiveCount++;
            }
            else if (client.balance < 0)
            {
                totalNegative += client.balance;
                negativeCount++;
            }

            if (client.balance > maxBalance) maxBalance = client.balance;
            if (client.balance < minBalance) minBalance = client.balance;
        }
    }

    printf("\n=== Financial Report ===\n");
    printf("Total Accounts: %d\n", count);
    printf("Total Balance: %.2f\n", totalBalance);
    printf("Average Balance: %.2f\n", count > 0 ? totalBalance / count : 0);
    printf("Positive Balance Accounts: %d (Total: %.2f)\n", positiveCount, totalPositive);
    printf("Negative Balance Accounts: %d (Total: %.2f)\n", negativeCount, totalNegative);
    printf("Highest Balance: %.2f\n", maxBalance);
    printf("Lowest Balance: %.2f\n", minBalance);
}

// set and check savings goals
void setSavingsGoal(FILE *fPtr)
{
    unsigned int account;
    double goal;
    struct clientData client = {0, "", "", 0.0};

    printf("Enter account number (1-100): ");
    scanf("%u", &account);
    printf("Enter savings goal amount: ");
    scanf("%lf", &goal);

    fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account #%u does not exist.\n", account);
        return;
    }

    printf("Account #%u - Current Balance: %.2f\n", account, client.balance);
    printf("Savings Goal: %.2f\n", goal);

    if (client.balance >= goal)
    {
        printf("Congratulations! You have reached your savings goal.\n");
    }
    else
    {
        double remaining = goal - client.balance;
        printf("Amount remaining to reach goal: %.2f\n", remaining);
        printf("Progress: %.1f%%\n", (client.balance / goal) * 100);
    }
}

// create formatted text file for printing
void textFile(FILE *readPtr)
{
    FILE *writePtr;
    int result;
    struct clientData client = {0, "", "", 0.0};

    if ((writePtr = fopen("accounts.txt", "w")) == NULL)
    {
        puts("File could not be opened.");
    }
    else
    {
        rewind(readPtr);

        fprintf(writePtr, "%-6s%-16s%-11s%10s\n",
                "Acct", "Last Name", "First Name", "Balance");

        while (!feof(readPtr))
        {
            result = fread(&client, sizeof(struct clientData), 1, readPtr);

            if (result != 0 && client.acctNum != 0)
            {
                fprintf(writePtr, "%-6d%-16s%-11s%10.2f\n",
                        client.acctNum,
                        client.lastName,
                        client.firstName,
                        client.balance);
            }
        }

        fclose(writePtr);
    }
}

// update balance in record
void updateRecord(FILE *fPtr)
{
    unsigned int account;
    double transaction;
    struct clientData client = {0, "", "", 0.0};

    printf("Enter account to update ( 1 - 100 ): ");
    scanf("%d", &account);

    fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account #%d has no information.\n", account);
    }
    else
    {
        printf("%-6d%-16s%-11s%10.2f\n\n",
               client.acctNum,
               client.lastName,
               client.firstName,
               client.balance);

        printf("Enter charge ( + ) or payment ( - ): ");
        scanf("%lf", &transaction);

        client.balance += transaction;

        printf("%-6d%-16s%-11s%10.2f\n",
               client.acctNum,
               client.lastName,
               client.firstName,
               client.balance);

        fseek(fPtr, -(long)sizeof(struct clientData), SEEK_CUR);
        fwrite(&client, sizeof(struct clientData), 1, fPtr);
    }
}

// delete an existing record
void deleteRecord(FILE *fPtr)
{
    struct clientData client;
    struct clientData blankClient = {0, "", "", 0};
    unsigned int accountNum;

    printf("Enter account number to delete ( 1 - 100 ): ");
    scanf("%d", &accountNum);

    fseek(fPtr, (accountNum - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account %d does not exist.\n", accountNum);
    }
    else
    {
        fseek(fPtr, (accountNum - 1) * sizeof(struct clientData), SEEK_SET);
        fwrite(&blankClient, sizeof(struct clientData), 1, fPtr);
    }
}

// create and insert record
void newRecord(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};
    unsigned int accountNum;

    printf("Enter new account number ( 1 - 100 ): ");
    scanf("%d", &accountNum);

    fseek(fPtr, (accountNum - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum != 0)
    {
        printf("Account #%d already contains information.\n", client.acctNum);
    }
    else
    {
        printf("Enter lastname, firstname, balance\n? ");
        scanf("%14s%9s%lf",
              client.lastName,
              client.firstName,
              &client.balance);

        client.acctNum = accountNum;

        fseek(fPtr, (client.acctNum - 1) * sizeof(struct clientData), SEEK_SET);
        fwrite(&client, sizeof(struct clientData), 1, fPtr);
    }
}

// enable user to input menu choice
unsigned int enterChoice(void)
{
    unsigned int menuChoice;

    printf("\nEnter your choice\n"
           "1 - store a formatted text file of accounts called\n"
           "    \"accounts.txt\" for printing\n"
           "2 - update an account\n"
           "3 - add a new account\n"
           "4 - delete an account\n"
           "5 - show highest balance account\n"
           "6 - search for an account\n"
           "7 - show accounts with negative balance\n"
           "8 - show total balance of all accounts\n"
           "9 - transfer funds between accounts\n"
           "10 - apply interest to all accounts\n"
           "11 - generate financial report\n"
           "12 - set and check savings goals\n"
           "13 - end program\n? ");

    scanf("%u", &menuChoice);
    return menuChoice;
}