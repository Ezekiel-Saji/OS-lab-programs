#include<stdio.h>
#include<stdlib.h>
typedef struct{
int artime,btime,pid,prio,remtime,resptime,comptime,tat,wt;
}process;
void print(process p[],int n)
{
float avgrt,avgct,avgtat,avgwt;
int i;
for(i=0;i<n;i++)
{
avgrt+=p[i].resptime;
avgct+=p[i].comptime;
avgtat+=p[i].tat;
avgwt+=p[i].wt;
}

printf("Averages\n");
printf("\nAverage Response Time: %.2f", avgrt/n);
printf("\nAverage Completion Time: %.2f", avgct/n);
printf("\nAverage Turnaround Time: %.2f", avgtat/n);
printf("\nAverage Waiting Time: %.2f\n", avgwt/n);

}

void fcfs(process p[],int n)
{
int i,time=0;
for(i=0;i<n;i++)
{
if(time<p[i].artime)
{
time=p[i].artime;
}
p[i].resptime=time;
time+=p[i].btime;
p[i].comptime=time;
p[i].tat=p[i].comptime-p[i].artime;
p[i].wt=p[i].tat-p[i].btime;
}
printf("Average of fcfs\n");
print(p,n);
}

void srtf(process p[],int n)
{


}
int main()
{
int n,i;
process p[100];
printf("Enter the no of proces: ");
scanf("%d",&n);
printf("Enter pid,artime,btime\n");
for(i=0;i<n;i++)
{
scanf("%d",&p[i].pid);
scanf("%d",&p[i].artime);
scanf("%d",&p[i].btime);
printf("next\n");
}
fcfs(p,n);
srtf(p,n);
}
