#include <stdio.h>

int jode(int a, int b){
	return a+b;
}
int ghatau(int a, int b){
	return a-b;
}
int mul(int a, int b){
	return a*b;
}
int main()
{
	int add=jode(15,10);
	int sub= ghatau(15,10);
	int multi=mul(1000,1000);

	printf("The sum is:%d\n",add);
	printf("The difference is :%d\n",sub);
	printf("The multiplication is:%d\n",multi);
	return 0;
}
