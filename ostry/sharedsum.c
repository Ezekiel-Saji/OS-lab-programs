#include<stdio.h>
#include<stdlib.h>
#include<sys/shm.h>
#include<sys/ipc.h>
#include<unistd.h>
#include<sys/wait.h>
struct shared{
int a[100];
int n;
int sum;
int flag;
};
int main()
{
key_t key;
pid_t id;
int shmid,i;
key=ftok(".",1);
shmid=shmget(key,sizeof(struct shared),IPC_CREAT|0666);
struct shared *data;
data=shmat(shmid,NULL,0);
id=fork();
if(id==0)
{
while(data->flag!=1);
data->sum=0;
for(i=0;i<data->n;i++)
{
data->sum+=data->a[i];
}
data->flag=2;
}
else
{
printf("Enter n:");
scanf("%d",&(data->n));
printf("Enter elements");
for(i=0;i<data->n;i++)
{
scanf("%d",&(data->a[i]));
}
data->flag=1;
while(data->flag!=2);
printf("The sum %d",data->sum);
shmctl(shmid,IPC_RMID,NULL);
shmdt(data);
}
}
