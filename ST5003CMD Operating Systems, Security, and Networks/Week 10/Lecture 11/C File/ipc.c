#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>

int main() {
    // 1. Create a shared memory pointer for one integer
    int *shared_val = mmap(NULL, sizeof(int),
                           PROT_READ | PROT_WRITE,
                           MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    *shared_val = 50; // Set starting value

    pid_t pid = fork();

    if (pid == 0) {
        // CHILD PROCESS
        *shared_val = 99; // Modifies the shared memory directly
        printf("Child changed value to: %d\n", *shared_val);
    } else {
        // PARENT PROCESS
        wait(NULL); // Wait for child to finish
        printf("Parent sees shared value: %d\n", *shared_val); // Prints 99

        munmap(shared_val, sizeof(int)); // Clean up memory
    }
    return 0;
}
