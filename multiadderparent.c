#include<stdio.h>
#include<stdlib.h>
#include<sys/wait.h>
#include<unistd.h>
int main()
{
int i,n;
pid_t pid;
printf("Enter the no of nums you want: ");
scanf("%d",&n);
char *args[n+2];
args[0]="./multiadder";
for(i=1;i<=n;i++)
{
args[i]=(char *)malloc(5);
scanf("%s",args[i]);
}
args[n+1]=NULL;
pid=fork();
if(pid==0)
{
execvp(args[0],args);
}
else
{
wait(NULL);
printf("Parent finished");
}
}
