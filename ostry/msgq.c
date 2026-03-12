#include<stdio.h>
#include<sys/msg.h>
#include<sys/ipc.h>
#include<sys/wait.h>
#include<unistd.h>
struct que{
long mtype;
int n;
}q;
int main()
{
pid_t id;
key_t key;
int msgid;
int num;
key=ftok(".",1);
msgid=msgget(key,IPC_CREAT | 0666);
id=fork();
if(id==0)
{
msgrcv(msgid,&q,sizeof(q.n),1,0);
q.n*=q.n;
printf("no: %d",q.n);
q.mtype=2;
msgsnd(msgid,&q,sizeof(q.n),0);
}
else
{
printf("Enter the num :");
scanf("%d",&num);
q.n=num;
q.mtype=1;
msgsnd(msgid,&q,sizeof(q.n),0);
msgrcv(msgid,&q,sizeof(q.n),2,0);
printf("no: %d",q.n);
wait(NULL);
}
}
