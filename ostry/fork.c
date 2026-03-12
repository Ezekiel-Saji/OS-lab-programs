#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>
int main()
{
pid_t id;
id=fork();
if(id==0)
{
printf("Child\n");
printf("child pid: %d\n",getpid());
printf("parent id: %d\n",getppid());
sleep(30);
}
else
{
printf("parent\n");
printf("parent pid: %d\n",getpid());
printf("child id: %d\n",id);
wait(NULL);
}
}
