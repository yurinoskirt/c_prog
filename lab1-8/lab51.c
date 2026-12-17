#include <stdio.h>


int is_prime(int n){
    if (n<=1){
        return 0;
    }
    for (int i = 2; i * i <=n; i++){
        if (n % i == 0){
            return 0;
        }
    }
    return 1;
}

int get_del(int n){
    for (int i = 2; i <= n; i++){
        if (n % i == 0){
            return i;
        }
    }
    return n;
}

int get_goldbah(int n, int res[2]){
    for (int i = 2; i <= n / 2; i++){
        int q = n - i;
        if (is_prime(i) && is_prime(q)){
            res[0] = i;
            res[1] = q;
            return 1;
        }
    }
    return 0;
}

int main(){
    int id[12] = {17, 24, 91, 97, 100, 121, 13, 60, 77, 88, 101, 39};
    int count = 0;

    for (int i = 0; i < 12; i++){
        int val = id[i];

        if (is_prime(val)){
            printf("%d: простое\n", val);
            count++;
        }else{
            int del = get_del(val);
            printf("%d: составное, первый делитель: %d\n", val, del);
        }

        if (val >= 4 && val % 2 == 0){
            int goldbaf_arr[2];

            if (get_goldbah(val, goldbaf_arr)){
                printf("%d = %d + %d\n", val, goldbaf_arr[0], goldbaf_arr[1]);
            }
        }
    }
    printf("Всего простых чисел: %d\n", count);
    return 0;
}