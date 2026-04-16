#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "user_manage.h"
#include "account_store.h"

static void print_main_menu()
{
    printf("\n===== Bank Management System =====\n");
    printf("1. Sign Up (Create Account)\n");
    printf("2. Log In\n");
    printf("3. Exit\n");
    printf("Enter choice: ");
}

static void print_account_menu()
{
    printf("\n===== Account Menu =====\n");
    printf("1. Deposit Money\n");
    printf("2. Withdraw Money\n");
    printf("3. Check Balance\n");
    printf("4. View Transaction History\n");
    printf("5. Transfer Money\n");
    printf("6. View Profile\n");
    printf("7. Change Password\n");
    printf("8. Logout\n");
    printf("Enter choice: ");
}

int main()
{
    int choice;
    char username[50], password[50], phone[20], gender[10];

    while (1)
    {
        print_main_menu();
        if (scanf("%d", &choice) != 1) { return 0; }

        if (choice == 1)
        {
            printf("Enter new username: ");
            scanf("%s", username);
            printf("Enter new password: ");
            scanf("%s", password);
            printf("Enter phone number: ");
            scanf("%s", phone);
            printf("Enter gender (Male/Female): ");
            scanf("%s", gender);

            signup(username, password, phone, gender);
            printf("Account created successfully!\n");
        }
        else if (choice == 2)
        {
            printf("Enter username: ");
            scanf("%s", username);
            printf("Enter password: ");
            scanf("%s", password);

            if (login(username, password))
            {
                printf("Login successful! Welcome %s\n", username);

                int acc_choice;
                while (1)
                {
                    print_account_menu();
                    scanf("%d", &acc_choice);

                    if (acc_choice == 1) {
                        double amt;
                        printf("Enter amount to deposit: ");
                        scanf("%lf", &amt);
                        deposit_money(username, amt);
                    }
                    else if (acc_choice == 2) {
                        double amt;
                        printf("Enter amount to withdraw: ");
                        scanf("%lf", &amt);
                        withdraw_money(username, amt);
                    }
                    else if (acc_choice == 3) {
                        check_balance(username);
                    }
                    else if (acc_choice == 4) {
                        view_transaction_history(username);
                    }
                    else if (acc_choice == 5) {
                        char recipient[50];
                        double amt;
                        printf("Enter recipient username: ");
                        scanf("%s", recipient);
                        printf("Enter amount to transfer: ");
                        scanf("%lf", &amt);
                        transfer_money(username, recipient, amt);
                    }
                    else if (acc_choice == 6) {
                        view_profile(username);
                    }
                    else if (acc_choice == 7) {
                        char old_pass[50], new_pass[50];
                        printf("Enter old password: ");
                        scanf("%s", old_pass);
                        printf("Enter new password: ");
                        scanf("%s", new_pass);
                        if (change_password(username, old_pass, new_pass)) {
                            printf("Password changed successfully.\n");
                        } else {
                            printf("Failed to change password.\n");
                        }
                    }
                    else if (acc_choice == 8) {
                        printf("Logging out...\n");
                        break;
                    }
                }
            }
            else {
                printf("Invalid username or password!\n");
            }
        }
        else if (choice == 3) {
            printf("Exiting...\n");
            break;
        }
    }

    return 0;
}
