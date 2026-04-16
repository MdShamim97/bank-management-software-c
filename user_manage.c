#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "user_manage.h"

int login(const char *user, const char *pass)
{
    FILE *f = fopen("credentials.csv", "r");
    if (!f) return 0;

    char line[200], u[50], p[50], phone[20], gender[10];
    while (fgets(line, sizeof(line), f)) {
        sscanf(line, "%49[^,],%49[^,],%19[^,],%9s", u, p, phone, gender);
        if (strcmp(u, user) == 0 && strcmp(p, pass) == 0) {
            fclose(f);
            return 1; // success
        }
    }
    fclose(f);
    return 0;
}

void signup(const char *user, const char *pass, const char *phone, const char *gender)
{
    FILE *f = fopen("credentials.csv", "a+");
    if (!f) return;
    fprintf(f, "%s,%s,%s,%s\n", user, pass, phone, gender);
    fclose(f);
}

int user_exists(const char *username)
{
    FILE *f = fopen("credentials.csv", "r");
    if (!f) return 0;

    char line[200], u[50], p[50], phone[20], gender[10];
    while (fgets(line, sizeof(line), f)) {
        sscanf(line, "%49[^,],%49[^,],%19[^,],%9s", u, p, phone, gender);
        if (strcmp(u, username) == 0) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

void view_profile(const char *username)
{
    FILE *f = fopen("credentials.csv", "r");
    if (!f) return;

    char line[200], u[50], p[50], phone[20], gender[10];
    while (fgets(line, sizeof(line), f)) {
        sscanf(line, "%49[^,],%49[^,],%19[^,],%9s", u, p, phone, gender);
        if (strcmp(u, username) == 0) {
            printf("\n===== Profile =====\n");
            printf("Username: %s\n", u);
            printf("Phone: %s\n", phone);
            printf("Gender: %s\n", gender);
            break;
        }
    }
    fclose(f);
}

int change_password(const char *username, const char *old_pass, const char *new_pass)
{
    FILE *f = fopen("credentials.csv", "r");
    if (!f) return 0;

    FILE *temp = fopen("temp.csv", "w");
    if (!temp) { fclose(f); return 0; }

    char line[200], u[50], p[50], phone[20], gender[10];
    int updated = 0;

    while (fgets(line, sizeof(line), f)) {
        sscanf(line, "%49[^,],%49[^,],%19[^,],%9s", u, p, phone, gender);
        if (strcmp(u, username) == 0 && strcmp(p, old_pass) == 0) {
            fprintf(temp, "%s,%s,%s,%s\n", u, new_pass, phone, gender);
            updated = 1;
        } else {
            fprintf(temp, "%s", line);
        }
    }
    fclose(f);
    fclose(temp);

    remove("credentials.csv");
    rename("temp.csv", "credentials.csv");

    return updated;
}
