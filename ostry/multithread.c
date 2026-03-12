#include<stdio.h>
#include<unistd.h>
#include<pthread.h>
int a,b,c;
void *reader(void* arg)
{
printf("Enter two numbers:");
scanf("%d %d",&a,&b);
pthread_exit(NULL);
}
void *summer(void *arg)
{
c=a+b;
pthread_exit(NULL);
}

int main()
{
pthread_t t1,t2;
pthread_create(&t1,NULL,reader,NULL);
pthread_join(t1,NULL);
pthread_create(&t2,NULL,summer,NULL);
pthread_join(t2,NULL);
printf("The sum is: %d",c);


}
