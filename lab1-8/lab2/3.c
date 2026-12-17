#include <stdio.h>

int main(){     //наименьший общий делитель
    int n1, n2, i;
    scanf("%d %d", &n1, &n2);
    for (i = n1; !(n1 % i == 0 && n2 % i == 0); i--){}
    printf("%d\n", i);
    return 0;
}