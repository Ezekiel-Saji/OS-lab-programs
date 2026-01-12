#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<pthread.h>
int *numbers;
int count;
float median,mean,sd;
void* meanof(void* arg)
{
float sum=0;
for(int i=0;i<count;i++)
{
sum+=numbers[i];
}
printf("Sum: %f",sum);
mean=sum/count;

pthread_exit(NULL);
}
void* medianof(void* arg)
{
int i,j,temp;
for(i=0;i<count-1;i++)
{
for(j=0;j<count-i-1;i++)
{
if(numbers[j]>numbers[j+1])
{
temp=numbers[j];
numbers[j]=numbers[j+1];
numbers[j+1]=temp;
}
}
}
if(count%2!=0)
{
median=numbers[count/2];
}
else
{
median=numbers[(numbers[count/2]+numbers[(count+1)/2])/2];

}
pthread_exit(NULL);

}
int main(int argc,char* argv[])
{
pthread_t thread1,thread2;
count=argc-1;
numbers=(int*)malloc(count*sizeof(int));
for(int i=0;i<count;i++)
{
numbers[i]=atoi(argv[i+1]);
}
printf("%d",numbers[2]);
pthread_create(&thread1,NULL,meanof,NULL);
pthread_join(thread1,NULL);
pthread_create(&thread2,NULL,medianof,NULL);
pthread_join(thread2,NULL);
printf("The mean: %f",mean);
printf("The median %f",median);
}
