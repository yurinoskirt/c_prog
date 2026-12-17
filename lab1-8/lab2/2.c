#include <stdio.h>

int main(){     //простое ли число
    int b, n, flag;
    scanf("%d", &b);
    n = 2;
    flag = 0;
    while(b % n != 0){
        n++;
        if (n == b){
            flag = 1;
        }
    }
    if (flag){
        puts("Good");
    }else{
        puts("No");
    }
    return 0;
}
