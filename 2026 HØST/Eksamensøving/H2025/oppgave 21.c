#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t lock_A = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_A = PTHREAD_COND_INITIALIZER;
int ready_A = 0;

pthread_mutex_t lock_B = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_B = PTHREAD_COND_INITIALIZER;
int ready_B = 0;

void *thread_A(void *arg) {
    printf("Alpha 1\n");                            // print "Alpha 1"          (2.)
        
    pthread_mutex_lock(&lock_A);                    // Wait for mutex A to unlock, then lock mutex A.

    ready_A = 1;                                    // Update ready A
    printf("Ready A updated\n");                    // print "Ready A updated"  (3.)
    
    printf("Alpha 2\n");                            // print "Alpha 2"          (4.)
    pthread_cond_signal(&cond_A);                   // Send cond A
    pthread_mutex_unlock(&lock_A);                  // Unlock mutex A
    
    pthread_mutex_lock(&lock_B);                    // Lock mutex B

    while (!ready_B) {                              // while !0 (1) =>
        pthread_cond_wait(&cond_B, &lock_B);            // Unlock mutex B, and await: condition B + reaqure mutex B (lock B)
    }

    pthread_mutex_unlock(&lock_B);                  // Unlock mutex B
    printf("Alpha 3\n");                            // print "Alpha 3"          (8.)
    
    return NULL;
}

void *thread_B(void *arg) {
    pthread_mutex_lock(&lock_A);                    // Lock mutex A

    while (!ready_A) {                              // while !0 (1) => 
        printf("Beta 1\n");                             // print "Beta 1"       (1.)
        pthread_cond_wait(&cond_A, &lock_A);            // Unlock mutex A, and await: condition A + reaquire mutex A (lock A)
    }

    printf("Beta 2\n");                             // print "Beta 2"           (5.)
    pthread_mutex_unlock(&lock_A);                  // Unlock mutex A
    
    printf("Beta 3\n");                             // print "Beta 3"           (6.)

    pthread_mutex_lock(&lock_B);                    // Lock mutex B
    
    ready_B = 1;                                    // Update ready B
    printf("Ready B updated\n");                    // print "Ready B updated"  (7.)

    pthread_cond_signal(&cond_B);                   // Send cond B
    pthread_mutex_unlock(&lock_B);                  // Unlock mutex B
    
    return NULL;
}

int main() {
    pthread_t tA, tB;

    pthread_create(&tB, NULL, thread_B, NULL);
    
    usleep(1000);
    
    pthread_create(&tA, NULL, thread_A, NULL);
    
    pthread_join(tA, NULL);
    pthread_join(tB, NULL);
    
    return 0;
}