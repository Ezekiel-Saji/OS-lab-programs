#include<stdio.h>
#include<stdlib.h>
int main(int argc, char* argv[])
{
int i,n,c=0;
n=argc;
printf("%d",n);
for(i=1;i<n;i++)
{
c+=atoi(argv[i]);
}
printf("The sum is: %d",c);
}
