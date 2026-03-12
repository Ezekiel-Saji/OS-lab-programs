#include<stdio.h>
#include<unistd.h>
#include<math.h>
#include<sys/wait.h>
int main()
{
pid_t id;
int a,b,val1,val2;
int fd1[2],fd2[2];
pipe(fd1);
pipe(fd2);
id=fork();
if(id==0)
{
printf("Enter a: ");
scanf("%d",&a);
printf("real a:%d \n",a);

close(fd1[0]);
write(fd1[1],&a,sizeof(int));
close(fd1[1]);
close(fd2[1]);
read(fd2[0],&val2,sizeof(int));
close(fd2[0]);
printf("From parent b:%d",val2);
//sleep(5);
}
else
{
sleep(3);

printf("Enter b: ");
scanf("%d",&b);
printf("real b:%d \n",b);

close(fd2[0]);
write(fd2[1],&b,sizeof(int));
close(fd2[1]);
close(fd1[1]);
read(fd1[0],&val1,sizeof(int));
close(fd1[0]);
printf("From child a:%d",val1);
 //sleep(5);
}
}
