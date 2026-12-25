#include <stdio.h>
#include <pthread.h>

// 1. Declare and statically initialize the mutex
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
int counter = 0;

void* increment_counter(void* arg) {
    for (int i = 0; i < 100000; i++) {
        // 2. Lock before modifying the shared variable
        pthread_mutex_lock(&lock);

        counter++; // Critical Section

        // 3. Unlock immediately afterward
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main() {
    pthread_t thread1, thread2;

    // Create two threads running the same function
    pthread_create(&thread1, NULL, increment_counter, NULL);
    pthread_create(&thread2, NULL, increment_counter, NULL);

    // Wait for both threads to finish execution
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("Final counter value: %d\n", counter);

    // 4. Clean the mutex
    pthread_mutex_destroy(&lock);
    return 0;
}
