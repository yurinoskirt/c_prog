#ifndef VAULT_H
#define VAULT_H

#define MAX_ENTRIES 100
#define MAX_LEN 64

struct Entry {
    char service[MAX_LEN];
    char login[MAX_LEN];
    char cipher[16];      // "caesar" или "xor"
    char encrypted[130];  // зашифрованный пароль
};

int load_vault(char *filename, struct Entry list[], int max_count, int *bad_lines);
int save_vault(char *filename, struct Entry list[], int count);

#endif