#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#include "file_handle.h"

void append_row(const char *filename, const char *username, const char *password)
{
    FILE *fp = fopen(filename, "a");
    if (fp == NULL)
    {
        perror("Error opening the file");
        return;
    }
    fprintf(fp, "%s,%s\n", username, password);
    fclose(fp);
}

int check_credentials(const char *filename, const char *username, const char *password)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return 0;
    }

    char line[256];
    char fileUser[100];
    char filePass[100];

    while (fgets(line, sizeof(line), fp))
    {
        if (sscanf(line, "%99[^,],%99s", fileUser, filePass) == 2)
        {
            if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0)
            {
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}
