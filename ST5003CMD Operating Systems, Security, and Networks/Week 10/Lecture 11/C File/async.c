#include <stdio.h>
#include <pthread.h>

#define ITERATIONS 100000

void* increment_counter(void* arg) {
    long local_counter = 0; // Private to this thread

    for (int i = 0; i < ITERATIONS; i++) {
        local_counter++; // SAFE parallel execution
    }
    return (void*) local_counter; // Return private total
}

int main() {
    pthread_t thread1, thread2;
    void *result1, *result2;

    // Launch both threads in parallel
    pthread_create(&thread1, NULL, increment_counter, NULL);
    pthread_create(&thread2, NULL, increment_counter, NULL);

    // Wait and harvest their individual results
    pthread_join(thread1, &result1);
    pthread_join(thread2, &result2);

    // Combine values safely on the main thread
    long total = (long)result1 + (long)result2;
    printf("Final counter value: %ld\n", total);

    return 0;
}
