#include <stdio.h>
#include <string.h>
#include "vault.h"

int is_hex_string(char *s) {
    int len = strlen(s);
    if (len == 0 || len % 2 != 0) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        char c = s[i];
        int ok = (c >= '0' && c <= '9') ||
                 (c >= 'a' && c <= 'f') ||
                 (c >= 'A' && c <= 'F');
        if (!ok) {
            return 0;
        }
    }
    return 1;
}

int load_vault(char *filename, struct Entry list[], int max_count, int *bad_lines) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return -1; // файла еще нет
    }

    char line[512];
    char extra[64];
    int count = 0;
    int line_num = 0;
    *bad_lines = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        line_num++;

        // пропускаем пустые строки
        if (sscanf(line, "%63s", extra) != 1) {
            continue;
        }

        if (count >= max_count) {
            printf("Достигнут лимит записей (%d).\n", max_count);
            break;
        }

        // в строке должно быть ровно 4 слова: service login cipher encrypted
        struct Entry e;
        int read = sscanf(line, "%63s %63s %15s %129s %63s",
                          e.service, e.login, e.cipher, e.encrypted, extra);

        if (read != 4) {
            printf("Строка %d битая — пропускаем.\n", line_num);
            (*bad_lines)++;
            continue;
        }

        if (strcmp(e.cipher, "caesar") != 0 && strcmp(e.cipher, "xor") != 0) {
            printf("Строка %d: неизвестный шифр — пропускаем.\n", line_num);
            (*bad_lines)++;
            continue;
        }

        if (strcmp(e.cipher, "xor") == 0 && !is_hex_string(e.encrypted)) {
            printf("Строка %d: битый HEX — пропускаем.\n", line_num);
            (*bad_lines)++;
            continue;
        }

        list[count] = e;
        count++;
    }

    fclose(f);
    return count;
}

int save_vault(char *filename, struct Entry list[], int count) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        return 0;
    }

    for (int i = 0; i < count; i++) {
        fprintf(f, "%s %s %s %s\n",
                list[i].service,
                list[i].login,
                list[i].cipher,
                list[i].encrypted);
    }

    fclose(f);
    return 1;
}