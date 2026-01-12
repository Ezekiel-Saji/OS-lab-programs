#include<stdio.h>
#include<unistd.h>
#include<time.h>
int main()
{
time_t t;
//using i in register for speed of execution

//register int i;
time(&t);
printf("The time is %s",ctime(&t));
//for(i=0;i<100000000000;i++);
sleep(30);
}
