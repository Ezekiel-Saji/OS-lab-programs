#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>
int main()
{
pid_t pid;
pid=fork();
if(pid==0)
{
printf("PCCSL407 ");

}
else
{
//wait(NULL);
sleep(1);
printf("Operating system lab\n");
}
}
