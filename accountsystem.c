#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "account.dat"

typedef struct {
    int accountNumber;
    char name[50];
    float balance;
} Account;

/* Function prototypes */
void createAccount();
void deposit();
void withdraw();
void checkBalance();
void loadAccount(Account *acc);
void saveAccount(Account acc);

int main() {
    int choice;

    while (1) {
        printf("\n===== BANK MANAGEMENT SYSTEM =====\n");
        printf("\n===== WELOME TO ADANE GODFRED AMOFAH BANKING SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Check Balance\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: checkBalance(); break;
            case 5:
                printf("Exiting system...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

/* Create account */
void createAccount() {
    Account acc;

    printf("Enter Account Number: ");
    scanf("%d", &acc.accountNumber);

    printf("Enter Name: ");
    scanf(" %[^\n]", acc.name);

    acc.balance = 0.0;

    saveAccount(acc);

    printf("Account created successfully!\n");
}

/* Deposit money */
void deposit() {
    Account acc;
    int accNo;
    float amount;
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNo) {
            printf("Enter amount to deposit: ");
            scanf("%f", &amount);
            acc.balance += amount;
            found = 1;
        }
        fwrite(&acc, sizeof(Account), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found)
        printf("Deposit successful!\n");
    else
        printf("Account not found!\n");
}

/* Withdraw money */
void withdraw() {
    Account acc;
    int accNo;
    float amount;
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNo) {
            printf("Enter amount to withdraw: ");
            scanf("%f", &amount);

            if (amount <= acc.balance) {
                acc.balance -= amount;
                printf("Withdrawal successful!\n");
            } else {
                printf("Insufficient balance!\n");
            }

            found = 1;
        }
        fwrite(&acc, sizeof(Account), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (!found)
        printf("Account not found!\n");
}

/* Check balance */
void checkBalance() {
    Account acc;
    int accNo;
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    FILE *fp = fopen(FILE_NAME, "rb");

    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNo) {
            printf("Account Name: %s\n", acc.name);
            printf("Balance: %.2f\n", acc.balance);
            found = 1;
        }
    }

    fclose(fp);

    if (!found)
        printf("Account not found!\n");
}

/* Save account to file */
void saveAccount(Account acc) {
    FILE *fp = fopen(FILE_NAME, "ab");
    fwrite(&acc, sizeof(Account), 1, fp);
    fclose(fp);
} 