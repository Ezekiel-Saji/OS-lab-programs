
#include<stdio.h>
#include<stdlib.h>
#include<sys/wait.h>
#include<unistd.h>
int main()
{
pid_t pid;
pid=fork();
if(pid==0)
{
char *args[]={"./myadder","10","20",NULL};
execvp(args[0],args);
}
else
{
wait(NULL);
}
}
