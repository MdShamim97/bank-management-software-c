#ifndef FILE_HANDLE_H
#define FILE_HANDLE_H

///insert data into csv
void append_row(const char *filename, const char *username, const char *password);

int check_credentials(const char *filename, const char *username, const char *password);

#endif // FILE_HANDLE_H
