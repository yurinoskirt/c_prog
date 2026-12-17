#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int **create_matrix(int n){
    int **matrix = malloc((size_t)n * sizeof(int *));
    if (matrix == NULL){
        return NULL;
    }

    for (int i = 0; i < n; i++){
        matrix[i] = malloc((size_t)n * sizeof(int));
        if (matrix[i] == NULL){
            for (int j = 0; j < i; j++){
                free(matrix[j]);
            }
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

void free_matrix(int **matrix, int n){
    if (matrix == NULL){
        return;
    }
    for (int i = 0; i < n; i++){
        free(matrix[i]);
    }
    free(matrix);
}

void print_matrix(int **matrix, int n){
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            printf("%4d", matrix[i][j]);
        }
        printf("\n");
    }
}

void copy_matrix(int **src, int **dst, int n){
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            dst[i][j] = src[i][j];
        }
    }
}

int equal_matrix(int **a, int **b, int n){
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (a[i][j] != b[i][j]){
                return 0;
            }
        }
    }
    return 1;
}

void rotate90(int **a, int **b, int n){
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            b[j][n - 1 - i] = a[i][j];
        }
    }
}

void rotate180(int **a, int **b, int n){
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            b[n - 1 - i][n - 1 - j] = a[i][j];
        }
    }
}

void rotate270(int **a, int **b, int n){
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            b[n - 1 - j][i] = a[i][j];
        }
    }
}

void transpose(int **matrix, int n){
    for (int i = 0; i < n; i++){
        for (int j = i + 1; j < n; j++){
            int temp = matrix[i][j];
            matrix[i][j] = matrix[j][i];
            matrix[j][i] = temp;
        }
    }
}

void reverse_rows(int **matrix, int n){
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n / 2; j++){
            int temp = matrix[i][j];
            matrix[i][j] = matrix[i][n - 1 - j];
            matrix[i][n - 1 - j] = temp;
        }
    }
}

void rotate90_other(int **a, int **b, int n){
    copy_matrix(a, b, n);
    transpose(b, n);
    reverse_rows(b, n);
}

int main(){
    int n;

    printf("Введите размер матрицы: ");
    if (scanf("%d", &n) != 1){
        printf("Ошибка ввода.\n");
        return 1;
    }

    if (n < 1 || n > 10){
        printf("Размер должен быть от 1 до 10.\n");
        return 1;
    }

    int **a = create_matrix(n);
    int **b = create_matrix(n);
    int **temp = create_matrix(n);

    if (a == NULL || b == NULL || temp == NULL){
        printf("Не удалось выделить память.\n");
        free_matrix(a, n);
        free_matrix(b, n);
        free_matrix(temp, n);
        return 1;
    }

    int fill;
    printf("Как заполнить матрицу?\n");
    printf("  1 - вручную\n");
    printf("  2 - случайными числами\n");
    printf("Выбор: ");

    if (scanf("%d", &fill) != 1){
        printf("Ошибка ввода.\n");
        free_matrix(a, n);
        free_matrix(b, n);
        free_matrix(temp, n);
        return 1;
    }

    if (fill == 1){
        printf("Введите %d элементов по строкам:\n", n * n);

        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                if (scanf("%d", &a[i][j]) != 1){
                    printf("Ошибка ввода элемента.\n");
                    free_matrix(a, n);
                    free_matrix(b, n);
                    free_matrix(temp, n);
                    return 1;
                }
            }
        }
    } else if (fill == 2){
        srand((unsigned)time(NULL));

        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                a[i][j] = rand() % 100;
            }
        }
    } else {
        printf("Неверный выбор.\n");
        free_matrix(a, n);
        free_matrix(b, n);
        free_matrix(temp, n);
        return 1;
    }

    printf("\nИсходная матрица:\n");
    print_matrix(a, n);


    copy_matrix(a, temp, n);
    for (int k = 0; k < 4; k++){
        rotate90(temp, b, n);
        copy_matrix(b, temp, n);
    }

    printf("\nПроверка четырёх поворотов");
    if (equal_matrix(temp, a, n)){
        printf("совпало с исходной.\n");
    } else {
        printf("НЕ СОВПАЛО.\n");
    }

    int running = 1;
    while (running){
        int choice;

        printf("\nМеню:\n");
        printf("  1 - поворот на 90\n");
        printf("  2 - поворот на 180\n");
        printf("  3 - поворот на 270\n");
        printf("  0 - выход\n");
        printf("Выбор: ");

        int res = scanf("%d", &choice);

        if (res == EOF){
            break;
        }

        if (res != 1){
            printf("Введите число.\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF){
            }
            continue;
        }

        if (choice == 0){
            running = 0;
        } else if (choice == 1){
            rotate90(a, b, n);
            rotate90_other(a, temp, n);

            printf("\nИсходная матрица:\n");
            print_matrix(a, n);

            printf("\nПоворот на 90:\n"); //(b[j][n-1-i] = a[i][j]):
            print_matrix(b, n);

            printf("\nТот же поворот вторым способом (транспонирование + отражение):\n");
            print_matrix(temp, n);

            if (equal_matrix(b, temp, n)){
                printf("результаты совпали.\n");
            } else {
                printf("результаты НЕ совпали.\n");
            }
        } else if (choice == 2){
            rotate180(a, b, n);

            printf("\nИсходная матрица:\n");
            print_matrix(a, n);

            printf("\nПоворот на 180:\n");
            print_matrix(b, n);
        } else if (choice == 3){
            rotate270(a, b, n);

            printf("\nИсходная матрица:\n");
            print_matrix(a, n);

            printf("\nПоворот на 270:\n");
            print_matrix(b, n);
        } else {
            printf("Нет такого пункта.\n");
        }
    }

    free_matrix(a, n);
    free_matrix(b, n);
    free_matrix(temp, n);
    return 0;
}
