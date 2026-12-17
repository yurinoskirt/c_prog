#include <stdio.h>

int main(){
	printf("type year you need to check\n");
	int year;
	scanf("%d", &year);
	if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)){
		printf("YES\n");
	} else {
		printf("NO\n");
	}
}
