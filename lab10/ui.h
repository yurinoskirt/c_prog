#ifndef UI_H
#define UI_H

#include "vault.h"

void read_line(char *prompt, char *buf, int size);
int read_int(char *prompt, int min_val, int max_val);
void run_menu(struct Entry list[], int *count, char *master, char *filename);

#endif