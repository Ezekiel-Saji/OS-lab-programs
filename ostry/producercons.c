#include<stdio.h>
#include<unistd.h>
#include<semaphore.h>
#include<pthread.h>
#include<sys/wait.h>
sem_t empty,filed,mutex;
int buffer[10],in=0,out=0;

void* producer(void* arg)
{
int id=*(int *)arg;
int item;
while(1)
{
sem_wait(&empty);
sem_wait(&mutex);
printf("producer %d produced at %d\n",id,in);
in=(in+1)%10;
//sleep(1);
sem_post(&mutex);
sem_post(&filed);
sleep(1);

}

}

void* consumer(void* arg)
{
int item;
int id=*(int *)arg;
while(1)
{
sem_wait(&filed);
sem_wait(&mutex);
printf("consumer %d consumed from %d\n",id,out);
out=(out+1)%10;
//sleep(1);
sem_post(&mutex);
sem_post(&empty);
sleep(1);

}
}
int main()
{
pthread_t prod[3],cons[4];
int p[]={1,2,3},c[]={1,2,3,4},i,j;
sem_init(&mutex,0,1);
sem_init(&empty,0,10);
sem_init(&filed,0,0);
for(i=0;i<3;i++)
{
pthread_create(&prod[i],NULL,producer,&p[i]);
}
for(i=0;i<4;i++)
{
pthread_create(&cons[i],NULL,consumer,&c[i]);
}
for(i=0;i<3;i++)
{
pthread_join(prod[i],NULL);
}
for(i=0;i<3;i++)
{
pthread_join(cons[i],NULL);
}



}
