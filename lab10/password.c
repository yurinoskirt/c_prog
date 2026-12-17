#include <stdlib.h>
#include <string.h>
#include "password.h"

void generate_password(int length, char *out) {
    char lower[] = "abcdefghijklmnopqrstuvwxyz";
    char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char digits[] = "0123456789";
    char symbols[] = "!@#$%^&*()-_=+?";
    char all[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+?";

    int all_len = strlen(all);
    for (int i = 0; i < length; i++) {
        out[i] = all[rand() % all_len];
    }

    // если длина >= 4, гарантируем по одному символу каждого типа
    if (length >= 4) {
        out[0] = lower[rand() % strlen(lower)];
        out[1] = upper[rand() % strlen(upper)];
        out[2] = digits[rand() % strlen(digits)];
        out[3] = symbols[rand() % strlen(symbols)];
    }

    // перемешиваем символы
    for (int i = 0; i < length; i++) {
        int j = rand() % length;
        char tmp = out[i];
        out[i] = out[j];
        out[j] = tmp;
    }

    out[length] = '\0';
}

int check_strength(char *password) {
    int len = strlen(password);
    int has_lower = 0;
    int has_upper = 0;
    int has_digit = 0;
    int has_sym = 0;

    for (int i = 0; i < len; i++) {
        char c = password[i];
        if (c >= 'a' && c <= 'z') {
            has_lower = 1;
        } else if (c >= 'A' && c <= 'Z') {
            has_upper = 1;
        } else if (c >= '0' && c <= '9') {
            has_digit = 1;
        } else {
            has_sym = 1;
        }
    }

    int score = 0;
    // баллы за длину (до 40)
    if (len >= 12) score += 40;
    else if (len >= 8) score += 25;
    else if (len >= 5) score += 10;

    // баллы за типы символов (по 15 за каждый, до 60)
    if (has_lower) score += 15;
    if (has_upper) score += 15;
    if (has_digit) score += 15;
    if (has_sym) score += 15;

    return score;
}