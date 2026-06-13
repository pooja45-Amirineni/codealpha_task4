#include <stdio.h>
#include <stdlib.h>
struct Account {
    int accNo;
    char name[50];
    float balance;
};
// Function declarations
void createAccount();
void deposit();
void withdraw();
void balanceEnquiry();
int main() {
    int choice;

    // Create account if it doesn't exist
    createAccount();

    do {
        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Balance Enquiry\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                deposit();
                break;
            case 2:
                withdraw();
                break;
            case 3:
                balanceEnquiry();
                break;
            case 4:
                printf("Thank you for using the system!\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while(choice != 4);

    return 0;
}
// Create account and save to file if file doesn't exist
void createAccount() {
    FILE *fp;
    struct Account acc;

    fp = fopen("accounts.dat", "rb");

    if(fp == NULL) {
        fp = fopen("accounts.dat", "wb");

        printf("Create New Account\n");
        printf("Enter Account Number: ");
        scanf("%d", &acc.accNo);

        printf("Enter Account Holder Name: ");
        scanf(" %[^\n]", acc.name);

        printf("Enter Initial Balance: ");
        scanf("%f", &acc.balance);

        fwrite(&acc, sizeof(struct Account), 1, fp);
        printf("Account Created Successfully!\n");
    }

    fclose(fp);
}
// Deposit money
void deposit() {
    FILE *fp;
    struct Account acc;
    int accNo;
    float amount;

    fp = fopen("accounts.dat", "rb+");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while(fread(&acc, sizeof(struct Account), 1, fp)) {
        if(acc.accNo == accNo) {
            printf("Enter Amount to Deposit: ");
            scanf("%f", &amount);

            acc.balance += amount;

            fseek(fp, -sizeof(struct Account), SEEK_CUR);
            fwrite(&acc, sizeof(struct Account), 1, fp);

            printf("Deposit Successful!\n");
            printf("Updated Balance: %.2f\n", acc.balance);

            fclose(fp);
            return;
        }
    }

    printf("Account Not Found!\n");
    fclose(fp);
}
// Withdraw money
void withdraw() {
    FILE *fp;
    struct Account acc;
    int accNo;
    float amount;

    fp = fopen("accounts.dat", "rb+");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while(fread(&acc, sizeof(struct Account), 1, fp)) {
        if(acc.accNo == accNo) {
            printf("Enter Amount to Withdraw: ");
            scanf("%f", &amount);

            if(amount > acc.balance) {
                printf("Insufficient Balance!\n");
            } else {
                acc.balance -= amount;

                fseek(fp, -sizeof(struct Account), SEEK_CUR);
                fwrite(&acc, sizeof(struct Account), 1, fp);

                printf("Withdrawal Successful!\n");
                printf("Remaining Balance: %.2f\n", acc.balance);
            }

            fclose(fp);
            return;
        }
    }

    printf("Account Not Found!\n");
    fclose(fp);
}
// Balance enquiry
void balanceEnquiry() {
    FILE *fp;
    struct Account acc;
    int accNo;

    fp = fopen("accounts.dat", "rb");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while(fread(&acc, sizeof(struct Account), 1, fp)) {
        if(acc.accNo == accNo) {
            printf("\nAccount Number : %d\n", acc.accNo);
            printf("Account Holder : %s\n", acc.name);
            printf("Current Balance: %.2f\n", acc.balance);

            fclose(fp);
            return;
        }
    }

    printf("Account Not Found!\n");
    fclose(fp);
}