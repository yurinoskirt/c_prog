#include<stdio.h>

int main(){		//простое ли число
	int a, i;
	scanf("%d", &a);
	for (i = 2; i < a; i++){
		if (a % i == 0){
			break;
		}
	}

	if (i == a){
		puts("Good");
	}else{
		puts("No");
	}
	return 0;
}
