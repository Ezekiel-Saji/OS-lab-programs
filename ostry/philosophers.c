#include<stdio.h>
#include<pthread.h>
#include<semaphore.h>
#include<unistd.h>
sem_t forks[5];
sem_t room;

void* philosopher(void* arg)
{
int id= *(int*)arg;
while(1)
{
printf("Thinking id:%d\n",id);
sleep(1);
sem_wait(&room);
sem_wait(&forks[id]);
printf("Fork1\n");
sem_wait(&forks[(id+1)%5]);
printf("fork2\n");
printf("Eating id: %d\n",id);
sleep(1);
sem_post(&forks[(id+1)%5]);
sem_post(&forks[id]);
printf("Done eating id:%d\n",id);
sem_post(&room);

}
}

int main()
{
pthread_t philo[5];
int id[5],i;
sem_init(&room,0,4);
for(i=0;i<5;i++)
{
sem_init(&forks[i],0,1);
id[i]=i;
}
for(i=0;i<5;i++)
{
pthread_create(&philo[i],NULL,philosopher,&id[i]);
}
for(i=0;i<5;i++)
{
pthread_join(philo[i],NULL);
}

}
