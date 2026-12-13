#include <stdio.h>


//123123
void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}
//123123123

int main(){
	int a[] = {4, 2};
	int n = 3;
	bubble_sort(a, n);
	return 0;
}
