#include <stdio.h>
#include <string.h>

struct Account {
    char name[100];
    char accno[20];
    char pass[50];
    float balance;
};

struct Account acc[100];
int total = 0;

void create() {
    struct Account temp;
    int exists;

    printf("\n========== Create New Account ==========\n");
    printf("Enter your name: ");
    getchar();
    fgets(temp.name, 100, stdin);
    temp.name[strcspn(temp.name, "\n")] = 0;

    do {
        exists = 0;
        printf("Enter account number: ");
        fgets(temp.accno, 20, stdin);
        temp.accno[strcspn(temp.accno, "\n")] = 0;

        for(int i = 0; i < total; i++) {
            if(strcmp(acc[i].accno, temp.accno) == 0) {
                printf("\nAccount number already exists! Enter a different one.\n");
                exists = 1;
                break;
            }
        }
    } while(exists);

    printf("Enter password: ");
    fgets(temp.pass, 50, stdin);
    temp.pass[strcspn(temp.pass, "\n")] = 0;

    printf("Enter amount: ");
    scanf("%f", &temp.balance);

    acc[total] = temp;
    total++;

    printf("\nAccount created successfully!\n");
    printf("Welcome, %s!\n", temp.name);
}

int find(char num[], char pwd[]) {
    int i;
    for(i = 0; i < total; i++) {
        if(strcmp(acc[i].accno, num) == 0 && strcmp(acc[i].pass, pwd) == 0) {
            return i;
        }
    }
    return -1;
}

void check() {
    char num[20];
    char pwd[50];
    int pos;

    printf("\n========== Check Balance ==========\n");
    printf("Enter account number: ");
    getchar();
    fgets(num, 20, stdin);
    num[strcspn(num, "\n")] = 0;

    printf("Enter password: ");
    fgets(pwd, 50, stdin);
    pwd[strcspn(pwd, "\n")] = 0;

    pos = find(num, pwd);

    if(pos != -1) {
        printf("\nName: %s\n", acc[pos].name);
        printf("Account Number: %s\n", acc[pos].accno);
        printf("Balance: %.2f\n", acc[pos].balance);
    } else {
        printf("\nInvalid account number or password!\n");
    }
}

void transfer() {
    char num1[20];
    char pwd1[50];
    char num2[20];
    float amt;
    int pos1, pos2, i;

    printf("\n========== Transfer Money ==========\n");
    printf("Enter your account number: ");
    getchar();
    fgets(num1, 20, stdin);
    num1[strcspn(num1, "\n")] = 0;

    printf("Enter your password: ");
    fgets(pwd1, 50, stdin);
    pwd1[strcspn(pwd1, "\n")] = 0;

    pos1 = find(num1, pwd1);

    if(pos1 == -1) {
        printf("\nInvalid account number or password!\n");
        return;
    }

    printf("Enter receiver account number: ");
    fgets(num2, 20, stdin);
    num2[strcspn(num2, "\n")] = 0;

    pos2 = -1;
    for(i = 0; i < total; i++) {
        if(strcmp(acc[i].accno, num2) == 0) {
            pos2 = i;
            break;
        }
    }

    if(pos2 == -1) {
        printf("\nReceiver account not found!\n");
        return;
    }

    printf("Enter amount: ");
    scanf("%f", &amt);

    if(amt <= 0) {
        printf("\nInvalid amount!\n");
        return;
    }

    if(acc[pos1].balance < amt) {
        printf("\nInsufficient balance!\n");
        return;
    }

    acc[pos1].balance -= amt;
    acc[pos2].balance += amt;

    printf("\nTransfer successful!\n");
    printf("Transferred %.2f to %s\n", amt, acc[pos2].name);
    printf("Your balance: %.2f\n", acc[pos1].balance);
}

int main() {
    int choice;

    printf("||||||| WELCOME TO BANK MANAGEMENT SYSTEM |||||||\n");

    while(1) {
        printf("\n1. Create New Account\n");
        printf("2. Check Balance\n");
        printf("3. Transfer Money\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if(choice == 1) {
            create();
        } else if(choice == 2) {
            check();
        } else if(choice == 3) {
            transfer();
        } else if(choice == 4) {
            printf("\nThank you for using our service!\n");
            printf("Goodbye!\n");
            break;
        } else {
            printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}
