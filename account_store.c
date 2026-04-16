#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "account_store.h"
#include "user_manage.h"

static void get_filename(char *buffer, const char *username) {
    sprintf(buffer, "accounts_%s.csv", username);
}

void deposit_money(const char *username, double amount) {
    char filename[100];
    get_filename(filename, username);

    FILE *f = fopen(filename, "a+");
    if (!f) return;

    fprintf(f, "Deposit,%.2f\n", amount);
    fclose(f);

    printf("Deposited %.2f successfully.\n", amount);
}

void withdraw_money(const char *username, double amount) {
    char filename[100];
    get_filename(filename, username);

    FILE *f = fopen(filename, "a+");
    if (!f) return;

    fprintf(f, "Withdraw,%.2f\n", amount);
    fclose(f);

    printf("Withdrew %.2f successfully.\n", amount);
}

void check_balance(const char *username) {
    char filename[100];
    get_filename(filename, username);

    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Balance: 0.00\n");
        return;
    }

    char type[20];
    double amount, balance = 0;
    while (fscanf(f, "%19[^,],%lf\n", type, &amount) == 2) {
        if (strcmp(type, "Deposit") == 0) balance += amount;
        else if (strcmp(type, "Withdraw") == 0) balance -= amount;
    }
    fclose(f);

    printf("Current Balance: %.2f\n", balance);
}

void view_transaction_history(const char *username) {
    char filename[100];
    get_filename(filename, username);

    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("No transactions yet.\n");
        return;
    }

    char line[100];
    printf("Transaction History for %s:\n", username);
    while (fgets(line, sizeof(line), f)) {
        printf("%s", line);
    }
    fclose(f);
}

int transfer_money(const char *from, const char *to, double amount) {
    if (!user_exists(to)) {
        printf("Recipient user does not exist.\n");
        return 0;
    }

    // Deduct from sender
    char from_file[100], to_file[100];
    get_filename(from_file, from);
    get_filename(to_file, to);

    double balance = 0;
    FILE *f = fopen(from_file, "r");
    if (f) {
        char type[20]; double amt;
        while (fscanf(f, "%19[^,],%lf\n", type, &amt) == 2) {
            if (strcmp(type, "Deposit") == 0) balance += amt;
            else if (strcmp(type, "Withdraw") == 0) balance -= amt;
        }
        fclose(f);
    }

    if (balance < amount) {
        printf("Insufficient balance for transfer.\n");
        return 0;
    }

    // Deduct from sender
    f = fopen(from_file, "a+");
    if (!f) return 0;
    fprintf(f, "Withdraw,%.2f (Transfer to %s)\n", amount, to);
    fclose(f);

    // Add to recipient
    FILE *r = fopen(to_file, "a+");
    if (!r) return 0;
    fprintf(r, "Deposit,%.2f (Transfer from %s)\n", amount, from);
    fclose(r);

    printf("Transferred %.2f from %s to %s successfully.\n", amount, from, to);
    return 1;
}
