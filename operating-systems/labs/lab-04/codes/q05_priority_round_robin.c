#include <stdio.h>
#include <string.h>

#define MAX_TASKS 100
#define TIME_QUANTUM 10

struct Task
{
    char name[20];
    int priority;
    int burst;
    int remaining;
    int completion;
};

int main(int argc, char *argv[])
{
    struct Task tasks[MAX_TASKS];
    char *file_name = "tasks.txt";
    FILE *file;
    int count = 0;
    int time = 0;
    int total_waiting = 0;
    int total_turnaround = 0;
    int current_priority;
    int i;

    if (argc > 1)
    {
        file_name = argv[1];
    }

    file = fopen(file_name, "r");
    if (file == NULL)
    {
        printf("Cannot open %s\n", file_name);
        return 1;
    }

    while (count < MAX_TASKS &&
           fscanf(file, " %19[^,], %d, %d", tasks[count].name,
                  &tasks[count].priority, &tasks[count].burst) == 3)
    {
        tasks[count].remaining = tasks[count].burst;
        tasks[count].completion = 0;
        count++;
    }
    fclose(file);

    if (count == 0)
    {
        printf("No tasks found.\n");
        return 1;
    }

    printf("Priority with Round Robin Scheduling\n");
    printf("Time Quantum = %d ms\n", TIME_QUANTUM);
    printf("Execution order:\n");

    /* Run priority 10 first and priority 1 last. */
    for (current_priority = 10; current_priority >= 1; current_priority--)
    {
        int tasks_left = 1;

        while (tasks_left)
        {
            tasks_left = 0;

            for (i = 0; i < count; i++)
            {
                if (tasks[i].priority == current_priority &&
                    tasks[i].remaining > 0)
                {
                    int run_time;

                    if (tasks[i].remaining > TIME_QUANTUM)
                    {
                        run_time = TIME_QUANTUM;
                    }
                    else
                    {
                        run_time = tasks[i].remaining;
                    }

                    printf("%s runs from %d to %d\n", tasks[i].name,
                           time, time + run_time);
                    time += run_time;
                    tasks[i].remaining -= run_time;

                    if (tasks[i].remaining == 0)
                    {
                        tasks[i].completion = time;
                    }
                    else
                    {
                        tasks_left = 1;
                    }
                }
            }
        }
    }

    printf("\nTask\tPriority\tBurst\tWaiting\tTurnaround\n");
    for (i = 0; i < count; i++)
    {
        int turnaround = tasks[i].completion;
        int waiting = turnaround - tasks[i].burst;

        printf("%s\t%d\t\t%d\t%d\t%d\n", tasks[i].name,
               tasks[i].priority, tasks[i].burst, waiting, turnaround);
        total_waiting += waiting;
        total_turnaround += turnaround;
    }

    printf("Average waiting time: %.2f ms\n", (float)total_waiting / count);
    printf("Average turnaround time: %.2f ms\n", (float)total_turnaround / count);

    return 0;
}
