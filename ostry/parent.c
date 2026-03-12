#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>
int main()
{
pid_t id;
id=fork();
if(id==0)
{
char* args[]={"./adder","10","20","10","10","30",NULL};
execvp(args[0],args);
}
else
{
wait(NULL);
}
}
