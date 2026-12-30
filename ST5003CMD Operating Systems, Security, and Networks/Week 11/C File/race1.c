#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
int bank_balance = 1000; //Shared balance used by both threads
void *deposit(void *arg)
{
    for (int i = 0; i < 100000; i++) {
        int temp = bank_balance; //Read the current balance
        usleep(1); //Small delay to make overlap more likely
        bank_balance += 10; //Add 10 and write the new balance
    }
    return NULL; //Finish the depositor thread
}
void *withdraw(void *arg)
{
    for (int i = 0; i < 100000; i++) {
        int temp = bank_balance; //Read the current balance
        usleep(1); //Small delay to make overlap more likely
        bank_balance -= 10; //Subtract 10 and write the new balance
    }
    return NULL; //Finish the withdrawer thread
}
int main() {
    pthread_t A, B; //Declare two thread variables

    pthread_create(&A, NULL, deposit, NULL); //Start depositor
    pthread_create(&B, NULL, withdraw, NULL); //Start withdrawer

    pthread_join(A, NULL); //Wait for depositor to finish
    pthread_join(B, NULL); //Wait for withdrawer to finish

    printf("Final balance = %d\n", bank_balance); //Print final balance
    return 0;
}
