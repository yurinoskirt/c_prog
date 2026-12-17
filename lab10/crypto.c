#include <stdio.h>
#include <string.h>
#include "crypto.h"

// получаем сдвиг от 1 до 25 из мастер-пароля
int get_shift(char *master) {
    int sum = 0;
    for (int i = 0; master[i] != '\0'; i++) {
        sum += (unsigned char)master[i];
    }
    return (sum % 25) + 1;
}

void caesar_encrypt(char *text, char *master, char *out) {
    int shift = get_shift(master);
    int i;

    for (i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        if (c >= 'a' && c <= 'z') {
            out[i] = 'a' + (c - 'a' + shift) % 26;
        } else if (c >= 'A' && c <= 'Z') {
            out[i] = 'A' + (c - 'A' + shift) % 26;
        } else if (c >= '0' && c <= '9') {
            out[i] = '0' + (c - '0' + shift) % 10;
        } else {
            out[i] = c;
        }
    }
    out[i] = '\0';
}

void caesar_decrypt(char *text, char *master, char *out) {
    int shift = get_shift(master);
    int i;

    for (i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        if (c >= 'a' && c <= 'z') {
            out[i] = 'a' + (c - 'a' - shift + 26) % 26;
        } else if (c >= 'A' && c <= 'Z') {
            out[i] = 'A' + (c - 'A' - shift + 26) % 26;
        } else if (c >= '0' && c <= '9') {
            out[i] = '0' + (c - '0' - (shift % 10) + 10) % 10;
        } else {
            out[i] = c;
        }
    }
    out[i] = '\0';
}

// XOR: каждый байт пишем как 2 HEX-цифры (00..ff),
// чтобы в vault.txt не попали пробелы и переносы строк
void xor_encrypt(char *text, char *master, char *out) {
    int key_len = strlen(master);
    int i;

    for (i = 0; text[i] != '\0'; i++) {
        unsigned char b = (unsigned char)text[i] ^ (unsigned char)master[i % key_len];
        sprintf(out + i * 2, "%02x", b); // пишем каждые 2 символа дальше
    }
    out[i * 2] = '\0';
}

int xor_decrypt(char *hex, char *master, char *out) {
    int hex_len = strlen(hex);
    int key_len = strlen(master);

    if (hex_len == 0 || hex_len % 2 != 0) {
        return 0;
    }

    int count = hex_len / 2;
    for (int i = 0; i < count; i++) {
        unsigned int val;
        if (sscanf(hex + i * 2, "%2x", &val) != 1) {
            return 0;
        }
        out[i] = (char)((unsigned char)val ^ (unsigned char)master[i % key_len]);
    }
    out[count] = '\0';
    return 1;
}