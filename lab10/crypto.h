#ifndef CRYPTO_H
#define CRYPTO_H

void caesar_encrypt(char *text, char *master, char *out);
void caesar_decrypt(char *text, char *master, char *out);

void xor_encrypt(char *text, char *master, char *out);
int xor_decrypt(char *hex, char *master, char *out);

#endif