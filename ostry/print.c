#include<stdio.h>
#include<sys/wait.h>
#include<unistd.h>
int main()
{
pid_t pid;
pid=fork();
if(pid==0)
{
printf("Hello ");
}
else
{
wait(NULL);
printf("There \n");
}
}
