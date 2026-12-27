#include <stdio.h>
#include <string.h>

#define MAX_TASKS 100

struct Task
{
    char name[20];
    int priority;
    int burst;
};

int main(int argc, char *argv[])
{
    struct Task tasks[MAX_TASKS];
    struct Task temp;
    char *file_name = "tasks.txt";
    FILE *file;
    int count = 0;
    int time = 0;
    int total_waiting = 0;
    int total_turnaround = 0;
    int i;
    int j;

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
        count++;
    }
    fclose(file);

    if (count == 0)
    {
        printf("No tasks found.\n");
        return 1;
    }

    /* Bubble sort keeps the program easy to understand. */
    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (tasks[j].burst > tasks[j + 1].burst)
            {
                temp = tasks[j];
                tasks[j] = tasks[j + 1];
                tasks[j + 1] = temp;
            }
        }
    }

    printf("Shortest Job First Scheduling\n");
    printf("Task\tPriority\tBurst\tWaiting\tTurnaround\n");

    for (i = 0; i < count; i++)
    {
        int waiting = time;
        int turnaround = waiting + tasks[i].burst;

        printf("%s\t%d\t\t%d\t%d\t%d\n", tasks[i].name,
               tasks[i].priority, tasks[i].burst, waiting, turnaround);

        total_waiting += waiting;
        total_turnaround += turnaround;
        time += tasks[i].burst;
    }

    printf("Average waiting time: %.2f ms\n", (float)total_waiting / count);
    printf("Average turnaround time: %.2f ms\n", (float)total_turnaround / count);

    return 0;
}
