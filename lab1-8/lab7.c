#include <stdio.h>
#include <string.h>
#include <ctype.h>

int check_phone(char phone[]){
    int len = strlen(phone);
    if (len != 11){
        return 0;
    }
    for (int i = 0; i < len; i++){
        if (!isdigit(phone[i])){
            return 0;
        }
    }
    return 1;
}

void format_phone(char phone[], char res[]){
    // sprintf(res, "+7 (%.3s) %.3s-%.2s-%.3s", phone + 1, phone + 4, phone + 7, phone + 9);
    printf("+7 (%.3s) %.3s-%.2s-%.3s\n", phone + 1, phone + 4, phone + 7, phone + 9);
}

int main(){
    char phone[] = "89123456789";
    char res[20];

    if (check_phone(phone)){
        format_phone(phone, res);
        // printf("Форматированный номер: %s\n", res);
    }else{
        printf("Должно быть 11 цифр\n");
    }
    return 0;
}