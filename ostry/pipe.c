#include<stdio.h>
#include<unistd.h>
#include<math.h>
#include<sys/wait.h>
int main()
{
pid_t id;
int a,b,c,val;
float desc;
int fd[2];
pipe(fd);
printf("Enter a,b,c");
scanf("%d %d %d",&a,&b,&c);
id=fork();
if(id==0)
{
val=4*a*c;
printf("val:%d",val);

close(fd[0]);
write(fd[1],&val,sizeof(int));
close(fd[1]);
}
else
{
wait(NULL);

b*=b;
close(fd[1]);
read(fd[0],&val,sizeof(int));
printf("val:%d",val);
desc=sqrt(b-val);
printf("The dis is %f",desc);
close(fd[0]);
//wait(NULL);

}
}
