#include <stdio.h>

int main(){
	int numbers[4]={10,20,30,40};

	// 1. Write Operation (Modify)
	numbers[0] = 99;

	// 2. Read Operation (Access)
	int val = numbers[2];

	// Outputs
	printf("Modified 1st element: %d\n", numbers[0]);
	printf("Read 3rd element stored in val:%d\n", val);

	return 0;
}
