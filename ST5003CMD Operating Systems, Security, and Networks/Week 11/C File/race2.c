#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

char log_buffer[50] = {0}; //Shared character array for log entries
int log_index = 0; //Position where the next entry is written
void *write_log(void *arg) {
    char id = *(char*)arg; //Get this thread's ID from the pointer

    for (int i = 0; i < 5; i++) {
        int index = log_index; //Read the current shared index
        usleep(1); //Small delay to make overlap more likely
        log_buffer[index] = id; //Write this thread's ID into the buffer
        log_index = index +1; //Move the index to the next position
    }
    return NULL; //Finish this thread
}
int main() {
    pthread_t t1, t2, t3; //Declare three thread variables
    char a = '1', b = '2', c = '3'; //ID passed to each thread

    pthread_create(&t1, NULL, write_log, &a); //Start Thread 1
    pthread_create(&t2, NULL, write_log, &b); //Start Thread 2
    pthread_create(&t3, NULL, write_log, &c); //Thread 3

    pthread_join(t1, NULL); //Wait for Thread 1
    pthread_join(t2, NULL); //Wait for Thread 2
    pthread_join(t3, NULL); //Wait for Thread 3

    printf("Log: %s\n", log_buffer); //Print the log contents
    printf("Final index = %d\n", log_index); //Print final index
    return 0;
}
