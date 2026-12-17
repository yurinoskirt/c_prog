#include <stdio.h>

int is_alternate(unsigned int a){
	unsigned int b = a ^ (a >> 1);
	return (b & (b + 1));
}

int main(){
	int a;
	printf("Введите целое число\n");
	scanf("%d", &a);
	int res = is_alternate(a);
	if (res){
		puts("NO");
	}else{
		puts("YES");
	}
	return 0;
}
