#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui.h"
#include "crypto.h"
#include "password.h"

// читаем строку и убираем перенос строки в конце
void read_line(char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        printf("\n");
        exit(0); // если ввод прерван (Ctrl+D)
    }

    int len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        len--;
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    if (len > 0 && buf[len - 1] == '\r') {
        buf[len - 1] = '\0';
    }
}

// безопасный ввод числа (не ломается, если ввести буквы)
int read_int(char *prompt, int min_val, int max_val) {
    char buf[64];
    int num;
    char extra;

    while (1) {
        read_line(prompt, buf, sizeof(buf));
        if (sscanf(buf, "%d %c", &num, &extra) != 1) {
            printf("Ошибка: введите целое число.\n");
            continue;
        }
        if (num < min_val || num > max_val) {
            printf("Ошибка: число должно быть от %d до %d.\n", min_val, max_val);
            continue;
        }
        return num;
    }
}

// ввод слова без пробелов (чтобы не сломать формат vault.txt)
void read_word(char *prompt, char *buf, int size) {
    while (1) {
        read_line(prompt, buf, size);
        if (buf[0] == '\0') {
            printf("Ошибка: поле не может быть пустым.\n");
            continue;
        }
        if (strchr(buf, ' ') != NULL || strchr(buf, '\t') != NULL) {
            printf("Ошибка: пробелы запрещены.\n");
            continue;
        }
        return;
    }
}

int decrypt_password(struct Entry *e, char *master, char *out) {
    if (strcmp(e->cipher, "caesar") == 0) {
        caesar_decrypt(e->encrypted, master, out);
        return 1;
    }
    if (strcmp(e->cipher, "xor") == 0) {
        return xor_decrypt(e->encrypted, master, out);
    }
    return 0;
}

void print_header(void) {
    printf("+----+--------------+--------------+--------------+--------+--------+\n");
    printf("| #  | Service      | Login        | Password     | Cipher | Score  |\n");
    printf("+----+--------------+--------------+--------------+--------+--------+\n");
}

void print_row(int num, struct Entry *e, char *master) {
    char plain[MAX_LEN];
    char stars[16];

    if (!decrypt_password(e, master, plain)) {
        printf("| %2d | %-12.12s | %-12.12s | %-12s | %-6s | error  |\n",
               num, e->service, e->login, "<error>", e->cipher);
        return;
    }

    int len = strlen(plain);
    if (len > 12) len = 12;
    for (int i = 0; i < len; i++) {
        stars[i] = '*';
    }
    stars[len] = '\0';

    int score = check_strength(plain);
    printf("| %2d | %-12.12s | %-12.12s | %-12s | %-6s | %3d/100|\n",
           num, e->service, e->login, stars, e->cipher, score);
}

void show_all(struct Entry list[], int count, char *master) {
    if (count == 0) {
        printf("Список пуст.\n");
        return;
    }
    print_header();
    for (int i = 0; i < count; i++) {
        print_row(i + 1, &list[i], master);
    }
    printf("+----+--------------+--------------+--------------+--------+--------+\n");
}

void search_service(struct Entry list[], int count, char *master) {
    if (count == 0) {
        printf("Список пуст — искать нечего.\n");
        return;
    }
    char query[MAX_LEN];
    read_line("Введите сервис для поиска: ", query, sizeof(query));
    if (query[0] == '\0') {
        printf("Пустой запрос.\n");
        return;
    }

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(list[i].service, query) != NULL) {
            if (found == 0) {
                print_header();
            }
            print_row(i + 1, &list[i], master);
            found++;
        }
    }
    if (found > 0) {
        printf("+----+--------------+--------------+--------------+--------+--------+\n");
    } else {
        printf("Ничего не найдено.\n");
    }
}

void show_one_password(struct Entry list[], int count, char *master) {
    if (count == 0) {
        printf("Список пуст.\n");
        return;
    }
    show_all(list, count, master);
    int idx = read_int("Номер записи (0 - отмена): ", 0, count);
    if (idx == 0) {
        return;
    }

    char plain[MAX_LEN];
    if (!decrypt_password(&list[idx - 1], master, plain)) {
        printf("Не удалось расшифровать.\n");
        return;
    }

    printf("\nСервис:     %s\n", list[idx - 1].service);
    printf("Логин:      %s\n", list[idx - 1].login);
    printf("Шифр:       %s\n", list[idx - 1].cipher);
    printf("Пароль:     %s\n", plain);
    printf("Надежность: %d/100\n", check_strength(plain));
}

void add_entry(struct Entry list[], int *count, char *master) {
    if (*count >= MAX_ENTRIES) {
        printf("Хранилище заполнено.\n");
        return;
    }

    struct Entry e;
    char plain[MAX_LEN];

    read_word("Сервис (латиницей, без пробелов): ", e.service, sizeof(e.service));
    read_word("Логин (без пробелов): ", e.login, sizeof(e.login));

    printf("1. Ввести свой пароль\n");
    printf("2. Сгенерировать новый\n");
    int mode = read_int("Выбор (1-2): ", 1, 2);

    if (mode == 1) {
        read_word("Пароль (без пробелов): ", plain, sizeof(plain));
    } else {
        int len = read_int("Длина пароля (4-63): ", 4, MAX_LEN - 1);
        generate_password(len, plain);
        printf("Сгенерирован пароль: %s\n", plain);
    }

    printf("Надежность: %d/100\n", check_strength(plain));

    printf("Выберите шифр:\n");
    printf("1. Цезарь\n");
    printf("2. XOR\n");
    int ciph = read_int("Выбор (1-2): ", 1, 2);

    if (ciph == 1) {
        strcpy(e.cipher, "caesar");
        caesar_encrypt(plain, master, e.encrypted);
    } else {
        strcpy(e.cipher, "xor");
        xor_encrypt(plain, master, e.encrypted);
    }

    list[*count] = e;
    (*count)++;
    printf("Запись добавлена!\n");
}

void run_menu(struct Entry list[], int *count, char *master, char *filename) {
    while (1) {
        printf("|         МЕНЕДЖЕР ПАРОЛЕЙ          |\n");
        printf("\n");
        printf("| 1. Показать все записи            |\n");
        printf("| 2. Найти по сервису               |\n");
        printf("| 3. Показать расшифрованный пароль |\n");
        printf("| 4. Добавить запись                |\n");
        printf("| 5. Сгенерировать пароль           |\n");
        printf("| 6. Проверить надежность пароля    |\n");
        printf("| 0. Сохранить и выйти              |\n");

        int choice = read_int("Выберите пункт: ", 0, 6);

        if (choice == 1) {
            show_all(list, *count, master);
        } else if (choice == 2) {
            search_service(list, *count, master);
        } else if (choice == 3) {
            show_one_password(list, *count, master);
        } else if (choice == 4) {
            add_entry(list, count, master);
        } else if (choice == 5) {
            int len = read_int("Длина пароля (4-63): ", 4, MAX_LEN - 1);
            char gen[MAX_LEN];
            generate_password(len, gen);
            printf("Пароль:     %s\n", gen);
            printf("Надежность: %d/100\n", check_strength(gen));
        } else if (choice == 6) {
            char pass[MAX_LEN];
            read_line("Введите пароль: ", pass, sizeof(pass));
            printf("Надежность: %d/100\n", check_strength(pass));
        } else if (choice == 0) {
            if (save_vault(filename, list, *count)) {
                printf("Сохранено в %s. Выход.\n", filename);
            } else {
                printf("Ошибка записи в файл!\n");
            }
            break;
        }
    }
}