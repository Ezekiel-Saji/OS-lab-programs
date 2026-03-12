#include<stdio.h>
#include<stdlib.h>

typedef struct {
    int pid, artime, btime, priority;
    int started;       
    int completed;     
    int rt, ct, tat, wt;
    int remtime;
} process;

void reset(process p[], int n)
{
    for(int i=0;i<n;i++)
    {
        p[i].started = 0;
        p[i].completed = 0;
        p[i].rt = p[i].ct = p[i].tat = p[i].wt = 0;
        p[i].remtime = p[i].btime;
    }
}

void printResults(process p[], int n)
{
    float avgrt=0, avgwt=0, avgct=0, avgtat=0;

    for(int i=0;i<n;i++)
    {
        avgrt += p[i].rt;
        avgct += p[i].ct;
        avgtat += p[i].tat;
        avgwt += p[i].wt;
    }

    printf("\nAverage Response Time: %.2f", avgrt/n);
    printf("\nAverage Completion Time: %.2f", avgct/n);
    printf("\nAverage Turnaround Time: %.2f", avgtat/n);
    printf("\nAverage Waiting Time: %.2f\n", avgwt/n);
}

void fcfs(process p[], int n)
{
    reset(p,n);
    int time = 0;

    for(int i=0;i<n;i++)
    {
        if(time < p[i].artime)
            time = p[i].artime;

        p[i].rt = time - p[i].artime; 
        time += p[i].btime;

        p[i].ct = time;
        p[i].tat = p[i].ct - p[i].artime;
        p[i].wt = p[i].tat - p[i].btime;
    }

    printf("\nFCFS\n");
    printResults(p,n);
}

void srtf(process p[], int n)
{
    reset(p,n);
    int time = 0, completed = 0;

    while(completed < n)
    {
        int idx = -1;
        int min = 100000;

        for(int i=0;i<n;i++)
        {
            if(p[i].artime <= time && p[i].remtime > 0 && p[i].remtime < min)
            {
                min = p[i].remtime;
                idx = i;
            }
        }

        if(idx == -1)
        {
            time++;
            continue;
        }

        if(p[idx].started == 0)
        {
            p[idx].rt = time - p[idx].artime;
            p[idx].started = 1;
        }

        p[idx].remtime--;
        time++;

        if(p[idx].remtime == 0)
        {
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].artime;
            p[idx].wt = p[idx].tat - p[idx].btime;
            completed++;
        }
    }

    printf("\nSRTF\n");
    printResults(p,n);
}

void priority_sched(process p[], int n)
{
    reset(p,n);
    int time = 0, completed = 0;

    while(completed < n)
    {
        int idx = -1;
        int maxp = -1;

        for(int i=0;i<n;i++)
        {
            if(p[i].artime <= time && p[i].completed==0 && p[i].priority > maxp)
            {
                maxp = p[i].priority;
                idx = i;
            }
        }

        if(idx == -1)
        {
            time++;
            continue;
        }

        p[idx].rt = time - p[idx].artime;

        time += p[idx].btime;

        p[idx].ct = time;
        p[idx].tat = p[idx].ct - p[idx].artime;
        p[idx].wt = p[idx].tat - p[idx].btime;
        p[idx].completed = 1;

        completed++;
    }

    printf("\n PRIORITY (Non-Preemptive)\n");
    printResults(p,n);
}

void rr(process p[], int n)
{
    reset(p,n);
    int q = 3;
    int time = 0, completed = 0;
    int queue[100], front=0, rear=0;
    int visited[100]={0};

    while(completed < n)
    {
        for(int i=0;i<n;i++)
        {
            if(!visited[i] && p[i].artime <= time)
            {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }

        if(front == rear)
        {
            time++;
            continue;
        }

        int idx = queue[front++];

        if(p[idx].started == 0)
        {
            p[idx].rt = time - p[idx].artime;
            p[idx].started = 1;
        }

        int exec = (p[idx].remtime > q) ? q : p[idx].remtime;

        p[idx].remtime -= exec;
        time += exec;

        for(int i=0;i<n;i++)
        {
            if(!visited[i] && p[i].artime <= time)
            {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }

        if(p[idx].remtime > 0)
        {
            queue[rear++] = idx;
        }
        else
        {
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].artime;
            p[idx].wt = p[idx].tat - p[idx].btime;
            completed++;
        }
    }

    printf("\nROUND ROBIN\n");
    printResults(p,n);
}

int main()
{
    int n;
    process p[100];

    printf("Enter number of processes: ");
    scanf("%d",&n);

    for(int i=0;i<n;i++)
    {
        printf("\nProcess %d\n",i+1);
        printf("PID: ");
        scanf("%d",&p[i].pid);
        printf("Arrival Time: ");
        scanf("%d",&p[i].artime);
        printf("Burst Time: ");
        scanf("%d",&p[i].btime);
        printf("Priority: ");
        scanf("%d",&p[i].priority);
    }

    fcfs(p,n);
    srtf(p,n);
    priority_sched(p,n);
    rr(p,n);

    return 0;
}


