#include<stdio.h>
#include<stdlib.h>
#include<semaphor.h>
#include<pthread.h>
#include<unistd.h>
sem_t readtry,resourse,rmutex,wmutex;
int readcount=0,writecount=0;
void* reader(void* args)
{
int id=*(int*)arg;
while(1)
{
sem_wait(&readtry);
sem_wait(&rmutex);
readcount++;
if(readcount==1)
{
sem_wait(&resourse);
}
sem_post(&rmutex);
sem_post(&readtry);
printf("REader is reading %d",id);
sleep(1);
printf("REader is reading %d",id);

sem_wait(&rmutex);
readcount--;
if(readcount==0)
{
sem_post(&resourse);
}
sem_post(&rmutex);
}
}


void* writer(void* arg)
{
int id=*(int *)arg;
sem_wait(&wmutex);
wcount++;
if(wcount==0)
{
sem_wait(&readtry);
}
sem_post(&wcount);
sem_wait(&resourse);
printf("Writer writing %d",id);
sleep(1);
sem_post(&resourse);
sem_wait(&wmutex);
wcount--;
if(wcount==0)
{
sem_post(&readtry);
}
sem_post(&wmutex);
}
int main()
{
pthread_t r[3],w[2];
int rid[]={1,2,3};
int wid[]={1,2};
sem_init(&readtry,0,1);
sem_init(&resourse,0,1);
sem_init(&rmutex,0,1);
sem_init(&wmutex,0,1);
for(i=0;i<3;i++)
{
pthread_create(&r[i],NULL,reader,&rid[i]);
}
for(i=0;i<2;i++)
{
pthread_create(&w[i],NULL,writer,&wid[i]);
}
for(i=0;i<3;i++)
{
pthread_join(r[i],NULL);
}
for(i=0;i<2;i++)
{
pthread_join(w[i],NULL);
}


},
