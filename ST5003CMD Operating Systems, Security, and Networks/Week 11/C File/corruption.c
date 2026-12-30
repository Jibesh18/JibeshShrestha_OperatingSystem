#include <stdio.h>
#include <pthread.h>

char log_buffer[50];
int log_index = 0;

void* write_log(void* arg) {
    char thread_id = *(char*) arg;

    for (int i=0; i<5; i++) {
        int index = log_index;
        log_buffer[index] = thread_id;
        log_index++;
    }
    return NULL;
}
int main() {
    pthread_t threads[3];
    char ids[3] = {'A', 'B', 'C'};

    for (int i=0; i<3; i++) {
        pthread_create(&threads[i], NULL, write_log, &ids[i]);
    }
    for (int i=0; i<3; i++) {
        pthread_join(threads[i], NULL);
    }
    log_buffer[log_index] = '\0';

    printf("Final log index: %d\n", log_index);
    printf("Log buffer: %s\n", log_buffer);

    return 0;
}
