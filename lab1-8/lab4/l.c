#include <stdio.h>

int invert_ibit(int a, int i){
	a ^= (1 << i);
	return a;
}

int main(){
	int a, i, res;
	printf("Введите целое число\n");
	scanf("%d", &a);
	printf("Введите номер бита справа\n");
	scanf("%d", &i);
	printf("before: %d\n", a);

	res = invert_ibit(a, i);
	printf("after: %d\n", res);

	return 0;
}