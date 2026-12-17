#include <stdio.h>

int main(){
	printf("Input temperature:   \n");
	double temp;
	char temp_char;
	scanf("%lf%c", &temp, &temp_char);

	if (temp_char == 'c' || temp_char == 'C'){
		temp = (temp * 9.0) / 5.0 + 32;
		printf("Output temperature:   %.1lff\n", temp);
	}else if(temp_char == 'f' || temp_char == 'F'){
		temp = (5.0 * (temp - 32)) / 9.0;
		printf("Output temperature:   %.1lfc\n", temp);
	}else{
		printf("Output error\n");
	}

	return 0;
}
