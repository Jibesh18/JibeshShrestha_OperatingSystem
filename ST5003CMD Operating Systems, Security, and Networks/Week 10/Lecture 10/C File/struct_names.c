#include <stdio.h>

// Define the blueprint for a custom student record
struct Student {
	int id;   // Takes 4 bytes
	char grade; //Takes 1 bytes , (Compiler adds 3 hidden bytes of padding here!)
	char name[20];
};
int main() {
	// 1. Create and initialize an instance of our struct
	struct Student s1 = {101, 'A',"Ram"};
	struct Student s2 = {102, 'B', "Hari"};
	struct Student s3={103, 'A', "Sita"};

	// 2. Read and Write Operations (Using the dot operator)
	printf("---Student Details ---\n");
	printf("Student 1: %d %c  %s\n", s1.id, s1.grade,  s1.name);
	printf("Student 2: %d %c %s\n", s2.id, s2.grade, s2.name);
	printf("Student 3: %d %c %s\n", s3.id, s3.grade, s3.name);

	return 0;
}
