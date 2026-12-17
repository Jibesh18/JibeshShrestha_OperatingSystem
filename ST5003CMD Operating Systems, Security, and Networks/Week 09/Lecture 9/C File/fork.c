#include <unistd.h>

int main() {
	fork(); //first fork
	fork(); //second fork
	return 0;
}
