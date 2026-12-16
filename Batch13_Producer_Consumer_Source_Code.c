/* P3: Producer-Consumer problem using POSIX semaphores and threads.
 * Operating Systems (1BCS304), Batch 13.
 * One producer inserts items into a bounded circular buffer; one consumer
 * removes them. empty counts free slots, full counts filled slots, and
 * mutex protects shared buffer indices and contents.
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#define MAX_SIZE 20
static int buffer[MAX_SIZE], capacity, item_count;
static int in = 0, out = 0;
static sem_t empty_slots, full_slots, mutex;
static void *producer(void *arg)
{
    int i; (void)arg;
    for (i = 1; i <= item_count; ++i) {
        sem_wait(&empty_slots);
        sem_wait(&mutex);
        buffer[in] = i;
        printf("Producer produced item %d at buffer position %d\n", i, in);
        in = (in + 1) % capacity;
        sem_post(&mutex);
        sem_post(&full_slots);
    }
    return NULL;
}
static void *consumer(void *arg)
{
    int i, item; (void)arg;
    for (i = 1; i <= item_count; ++i) {
        sem_wait(&full_slots);
        sem_wait(&mutex);
        item = buffer[out];
        printf("Consumer consumed item %d from buffer position %d\n", item, out);
        out = (out + 1) % capacity;
        sem_post(&mutex);
        sem_post(&empty_slots);
    }
    return NULL;
}
int main(void)
{
    pthread_t producer_thread, consumer_thread;
    int i;
    printf("PRODUCER-CONSUMER SIMULATION USING SEMAPHORES\n");
    printf("Enter buffer capacity (1-%d): ", MAX_SIZE);
    if (scanf("%d", &capacity) != 1 || capacity < 1 || capacity > MAX_SIZE) {
        printf("Invalid buffer capacity.\n"); return 1;
    }
    printf("Enter number of items to produce: ");
    if (scanf("%d", &item_count) != 1 || item_count < 1 || item_count > 1000) {
        printf("Invalid number of items.\n"); return 1;
    }
    for (i = 0; i < capacity; ++i) buffer[i] = 0;
    in = out = 0;
    if (sem_init(&empty_slots, 0, (unsigned int)capacity) != 0 ||
        sem_init(&full_slots, 0, 0) != 0 || sem_init(&mutex, 0, 1) != 0) {
        perror("Semaphore initialization failed"); return 1;
    }
    if (pthread_create(&producer_thread, NULL, producer, NULL) != 0 ||
        pthread_create(&consumer_thread, NULL, consumer, NULL) != 0) {
        perror("Thread creation failed"); return 1;
    }
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);
    sem_destroy(&empty_slots); sem_destroy(&full_slots); sem_destroy(&mutex);
    printf("\nSimulation completed successfully.\n");
    printf("Total produced: %d | Total consumed: %d\n", item_count, item_count);
    return 0;
}
