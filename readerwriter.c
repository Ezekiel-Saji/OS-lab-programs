#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t resource;   
sem_t readTry;    
sem_t rmutex;     
sem_t wmutex;     

int readCount = 0;
int writeCount = 0;

void* reader(void* arg)
{
    int id = *(int*)arg;

    while(1)
    {
        // ENTRY SECTION
        sem_wait(&readTry);
        sem_wait(&rmutex);

        readCount++;
        if(readCount == 1)
            sem_wait(&resource);  

       // printf("Reader %d reading\n", id);

        sem_post(&rmutex);
        sem_post(&readTry);

        // CRITICAL SECTION
        printf("Reader %d is reading...\n", id);
        sleep(1);

        printf("Reader %d finished reading.\n", id);

        // EXIT SECTION
        sem_wait(&rmutex);

        readCount--;
        //printf("Reader %d finished reading.\n", id, readCount);

        if(readCount == 0)
            sem_post(&resource);

        sem_post(&rmutex);

        //sleep(2);
    }
}

void* writer(void* arg)
{
    int id = *(int*)arg;

    while(1)
    {
        // ENTRY SECTION
        sem_wait(&wmutex);
        writeCount++;
        if(writeCount == 1)
            sem_wait(&readTry);   
        sem_post(&wmutex);

        sem_wait(&resource);

        // CRITICAL SECTION
        printf("Writer %d is writing\n", id);
        sleep(2);
        printf("Writer %d finished writing\n", id);

        sem_post(&resource);

        // EXIT SECTION
        sem_wait(&wmutex);
        writeCount--;
        if(writeCount == 0)
            sem_post(&readTry);
        sem_post(&wmutex);

        sleep(2);
    }
}

int main()
{
    pthread_t r[3], w[2];
    int r_id[3] = {1,2,3};
    int w_id[2] = {1,2};

    sem_init(&resource, 0, 1);
    sem_init(&readTry, 0, 1);
    sem_init(&rmutex, 0, 1);
    sem_init(&wmutex, 0, 1);

    for(int i = 0; i < 3; i++)
        pthread_create(&r[i], NULL, reader, &r_id[i]);

    for(int i = 0; i < 2; i++)
        pthread_create(&w[i], NULL, writer, &w_id[i]);

    for(int i = 0; i < 3; i++)
        pthread_join(r[i], NULL);

    for(int i = 0; i < 2; i++)
        pthread_join(w[i], NULL);

    return 0;
}
