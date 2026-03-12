#include<stdio.h>
int main()
{
int i,j,k,n,m;
printf("Enter n and m: ");
scanf("%d %d",&n,&m);
int allocation[n][m],request[n][m],work[m],available[m];
int finish[n],safeseq[n];
printf("Enter allocation\n");
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
{
allocation[i][j];
}
}
printf("Enter request\n");
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
{
request[i][j];
}
}
printf("Enter available\n");
for(j=0;j<m;j++)
{
available[j];
}
for(j=0;j<n;j++)
{
finish[j]=0;
}
for(j=0;j<m;j++)
{
work[j]=available[j];
}

int found,count=0,flag;
while(count<n)
{
found=0;
for(i=0;i<n;i++)
{
if(finish[i]==0)
{
flag=0;
for(j=0;j<m;j++)
{
if(work[j]<request[i][j])
{
flag=1;
break;
}
}
if(flag==0)
{
for(j=0;j<m;j++)
{
work[j]+=allocation[i][j];
}
safeseq[count++]=i;
finish[i]=1;
found=1;
}
}
}
if(found==0)
{
printf("systerm in deadlock\n");
}

}
}
