#ifndef ACCOUNT_STORE_H
#define ACCOUNT_STORE_H

void deposit_money(const char *username, double amount);
void withdraw_money(const char *username, double amount);
void check_balance(const char *username);
void view_transaction_history(const char *username);
int transfer_money(const char *from, const char *to, double amount);

#endif
