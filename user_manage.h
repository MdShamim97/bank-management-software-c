#ifndef USER_MANAGE_H
#define USER_MANAGE_H

int login(const char *user, const char *pass);
void signup(const char *user, const char *pass, const char *phone, const char *gender);
int user_exists(const char *username);
void view_profile(const char *username);
int change_password(const char *username, const char *old_pass, const char *new_pass);

#endif
