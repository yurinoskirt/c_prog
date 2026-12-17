#include <stdio.h>

int main(){     //наименьшее общее кратное
    int n, a, b;
    scanf("%d %d", &a, &b);
    for (n = a; n % a != 0 || n % b != 0; n++){}
    printf("%d\n", n);
    return 0;
}