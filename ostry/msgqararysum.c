#include<stdio.h>
#include<sys/msg.h>
#include<sys/ipc.h>
#include<sys/wait.h>
#include<unistd.h>
struct que{
long mtype;
int a[20];
int n;
}q;
int main()
{
int l,i,sum;
key_t key;
pid_t id;
key=ftok(".",1);
int msgid;
msgid=msgget(key,IPC_CREAT|0666);
id=fork();
if(id==0)
{
msgrcv(msgid,&q,sizeof(struct que)-sizeof(long),1,0);
q.a[0]=0;
printf("n in child %d",q.n);
for(i=1;i<=q.n;i++)
{
q.a[0]+=q.a[i];
}
printf("sum in child %d\n",q.a[0]);
q.mtype=2;
msgsnd(msgid,&q,sizeof(struct que)-sizeof(long),0);
}
else
{
printf("Enter l");
scanf("%d",&l);
printf("Enter array elements\n");
for(i=1;i<=l;i++)
{
scanf("%d",&q.a[i]);
}
q.n=l;
q.mtype=1;
msgsnd(msgid,&q,sizeof(struct que)-sizeof(long),0);
wait(NULL);
msgrcv(msgid,&q,sizeof(struct que)-sizeof(long),2,0);

printf("sum: %d",q.a[0]);

}
}
