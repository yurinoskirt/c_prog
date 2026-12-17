#include <stdio.h>
#include <math.h>


int main(){
	float x, y;
	printf("Type x: ");
	scanf("%f", &x);
	printf("Type y: ");
	scanf("%f", &y);
	

	if ((y <= 2.0 * x + 3.0 ) && (y <= -1.0/3.0 * x + 2.0/3.0) && (y >= 0.25 * x - 0.5)){
		printf("YES\n");
	}else{
		printf("NO\n");
	}
	return 0;
}
