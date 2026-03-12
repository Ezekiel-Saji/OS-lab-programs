#include<stdio.h>
int main()
{
int p,r,i,j;
printf("Enter the no of proces: ");
scanf("%d",&p);
printf("Enter no of resources: ");
scanf("%d",&r);
int allocation[p][r],max[p][r],available[r];
int work[r],finish[p],count=0;
printf("Enter the availabel\n");
for(i=0;i<p;i++)
{
for(j=0;j<r;j++)
{
scanf("%d",&allocation[i][j]);
}
}
printf("Enter the max\n");
for(i=0;i<p;i++)
{
for(j=0;j<r;j++)
{
scanf("%d",&max[i][j]);
}
}
printf("Enter the available\n");
for(j=0;j<r;j++)
{
scanf("%d",&available[j]);
}
for(j=0;j<r;j++)
{ 
work[j]=available[j];
}
for(i=0;i<p;i++)
{ 
for(j=0;j<r;j++)
{ 
need[i][j]=max[i][j]-allocation[i][j];
}
}

for(j=0;j<p;j++)
{ 
finish[i]=0;
}

while(count<p)
{
for(i=0;i<p;i++)
{
if(finish[i]==0)
{

}

}
}
}
