#include <stdio.h>

int main(){
    for (int i = 0; i < 2; i++){
        for (int j = 0; j < 8; j++){
            for (int s = 0; s < 8 - 1 - j; s++){
                printf(" ");
            }
            for (int z = 0; z < 2 * j + 1; z++){
                printf("*");
            }
        printf("\n");
        }
    }
    return 0;
}
