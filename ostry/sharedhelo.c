#include<stdio.h>
#include<unistd.h>
#include<sys/shm.h>
#include<sys/ipc.h>
#include<sys/wait.h>
struct shared{
char a[100];
int flag;
};
int main()
{
key_t key;
pid_t id;
char arr[100];
int shmid;
shmid=shmget(key,sizeof(struct shared),IPC_CREAT|0666);
struct shared *data;
data=shmat(shmid,NULL,0);
id=fork();
if(id==0)
{
while(data->flag!=1);
printf("From child, data: %s",data->a);
shmctl(shmid,IPC_RMID,NULL);
}
else
{
printf("Enter a string: ");
scanf("%s",data->a);
data->flag=1;
shmdt(data);
wait(NULL);
}
}
