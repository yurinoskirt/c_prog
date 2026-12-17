#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "vault.h"
#include "ui.h"

int main(void) {
    struct Entry list[MAX_ENTRIES];
    int count = 0;
    int bad_lines = 0;
    char master[MAX_LEN];
    char filename[] = "vault.txt";

    srand(time(NULL));

    printf("=== Менеджер паролей ===\n");
    do {
        read_line("Введите мастер-пароль: ", master, sizeof(master));
        if (master[0] == '\0') {
            printf("Мастер-пароль не может быть пустым.\n");
        }
    } while (master[0] == '\0');

    count = load_vault(filename, list, MAX_ENTRIES, &bad_lines);
    if (count < 0) {
        printf("Файл %s еще не создан — появится после сохранения.\n", filename);
        count = 0;
    } else if (count == 0 && bad_lines == 0) {
        printf("Файл %s пуст.\n", filename);
    } else {
        printf("Загружено записей: %d (битых строк пропущено: %d).\n", count, bad_lines);
    }

    run_menu(list, &count, master, filename);
    return 0;
}