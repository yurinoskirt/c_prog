#include <stdio.h>

int main(){
    int n;

    printf("Введите N");
    scanf("%d", &n);
    float a[3][3];
    float b[3];
    printf("Введите коэффициенты уравнений\n");

    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            scanf("%f", &a[i][j]);
        }
        scanf("%f", &b[i]);
    }

    if (n == 2){
        float d = a[0][0] * a[1][1] - a[0][1] * a[1][0];
        if (d == 0) {
            printf("множество решений\n");
            return 0;
        }

        float dx = b[0] * a[1][1] - a[0][1] * b[1];
        float dy = a[0][0] * b[1] - b[0] * a[1][0];
        float x = dx / d;
        float y = dy / d;

        printf("Решение системы:\n");
        printf("x = %.3f\n", x);
        printf("y = %.3f\n", y);
    }

    if (n == 3){
        float d = a[0][0] * a[1][1] * a[2][2]
                + a[0][1] * a[1][2] * a[2][0]
                + a[0][2] * a[1][0] * a[2][1]
                - a[0][2] * a[1][1] * a[2][0]
                - a[0][0] * a[1][2] * a[2][1]
                - a[0][1] * a[1][0] * a[2][2];

        if (d == 0){
            printf("Нет единственного решения.\n");
            return 0;
        }

        float dx = b[0] * a[1][1] * a[2][2]
                 + a[0][1] * a[1][2] * b[2]
                 + a[0][2] * b[1] * a[2][1]
                 - a[0][2] * a[1][1] * b[2]
                 - b[0] * a[1][2] * a[2][1]
                 - a[0][1] * b[1] * a[2][2];

        float dy = a[0][0] * b[1] * a[2][2]
                 + b[0] * a[1][2] * a[2][0]
                 + a[0][2] * a[1][0] * b[2]
                 - a[0][2] * b[1] * a[2][0]
                 - a[0][0] * a[1][2] * b[2]
                 - b[0] * a[1][0] * a[2][2];

        float dz = a[0][0] * a[1][1] * b[2]
                 + a[0][1] * b[1] * a[2][0]
                 + b[0] * a[1][0] * a[2][1]
                 - b[0] * a[1][1] * a[2][0]
                 - a[0][0] * b[1] * a[2][1]
                 - a[0][1] * a[1][0] * b[2];

        float x = dx / d;
        float y = dy / d;
        float z = dz / d;

        printf("Решение системы:\n");
        printf("x = %.3f\n", x);
        printf("y = %.3f\n", y);
        printf("z = %.3f\n", z);
    }

    return 0;
}