#include<stdio.h>
int main()
{
int i,j,flag,k,n,m;
printf("Enter no of process\n");
scanf("%d",&n);
printf("Enter no of resoursees\n");
scanf("%d",&m);
int max[n][m],allocation[n][m],need[n][m],available[m],work[m];
int finish[n],safeseq[n];
printf("Enter max:");
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
{
scanf("%d",&max[i][j]);
}
}
printf("Enter allocation:"); 
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
{ 
scanf("%d",&allocation[i][j]);
}
}
printf("Enter available:"); 
for(i=0;i<m;i++)
{
scanf("%d",&available[i]);
}
for(i=0;i<n;i++)
{
finish[i]=0;
}
for(i=0;i<m;i++)
{
work[i]=available[i];
}
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
{
need[i][j]=max[i][j]-allocation[i][j];
}
}
int count=0;
while(count<n)
{
int found=0;
for(i=0;i<n;i++)
{
if(finish[i]==0)
{
flag=0;
for(j=0;j<m;j++)
{
if(need[i][j]>work[j])
{
flag=1;
break;
}
}
if(flag==0)
{
for(k=0;k<m;k++)
{
work[k]+=allocation[i][k];
}
safeseq[count++]=i;
finish[i]=1;
found=1;
}
}
}
if(found==0)
{
printf("No safe seq");
}
}
printf("Safe seq:\t");
for(i=0;i<n;i++)
{
printf("%d",safeseq[i]);
}
}

