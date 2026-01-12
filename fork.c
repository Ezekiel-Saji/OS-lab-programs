#include<stdio.h>
#include<unistd.h>
int main()
{
pid_t pid;
pid=fork();
if(pid==0)
{
printf("Child process ok\n");
printf("Child id: %d\n",getpid());
printf("Parent id: %d\n",getppid());
}
sleep(30);
}
