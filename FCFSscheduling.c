
/**
 * FILE: FCFSscheduling.c
 * DESCRIPTION: Design and Implementation of a FCFS Based Operating System Process Scheduler using Queues and HashMap.
 * @AUTHOR Kripendra Singh
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <windows.h>

#define NAME_SIZE 50
#define LINE_SIZE 200

typedef enum
{
    READY=0,
     RUNNING=1,
      WAITING=2,
       TERMINATED=3
} State;

typedef struct PCB
{
    char name[NAME_SIZE];
    int pid;
    int burst;
    int io_start;
    int io_duration;
    State state;
    int executed;
    int io_used;
    int io_done;
    int io_end_time;
    int io_begin_time;
    int turnaround;
    int completion;
    int waiting;
    int killed;
} PCB;

typedef struct HashMap
{
    int capacity;
    PCB **table;
} HashMap;

typedef struct QueueNode
{
    PCB *process;
    struct QueueNode *next;
} QueueNode;

typedef struct Queue
{
    QueueNode *front;
    QueueNode *rear;
} Queue;

typedef struct KillEvent
{
    int pid;
    int time;
    int processed;
} KillEvent;

PCB *processes;
KillEvent *events;
HashMap map;
Queue ready, waiting, terminated;

int n = 0, k = 0;

int validateName(char name[])
{
    int i = 0;

    if (name[0] == '\0')
        return 0;

    while (name[i] != '\0')
    {
        if (!((name[i] >= 'A' && name[i] <= 'Z') ||
              (name[i] >= 'a' && name[i] <= 'z')))
        {
            return 0;
        }

        i++;
    }

    return 1;
}

int validateInteger(char input[])
{
    int i = 0;

    if (input[0] == '\0')
        return 0;

    if (input[i] == '-' || input[i] == '+')
        i++;

    if (input[i] == '\0')
        return 0;

    while (input[i] != '\0')
    {
        if (input[i] < '0' || input[i] > '9')
            return 0;

        i++;
    }

    return 1;
}

int stringToInteger(char input[], int *value)
{
    char *end;
    long number;

    if (!validateInteger(input))
        return 0;

    number = strtol(input, &end, 10);

    if (*end != '\0' || number < INT_MIN || number > INT_MAX)
        return 0;

    *value = (int)number;

    return 1;
}

int readLine(char buf[], int size)
{
    if (fgets(buf, size, stdin) == NULL)
        return 0;

    if (strchr(buf, '\n') == NULL && !feof(stdin))
    {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        return 0;
    }

    return 1;
}

int readInt()
{
    char line[LINE_SIZE];
    char input[NAME_SIZE];
    char extra;
    int value;

    if (!readLine(line, LINE_SIZE))
        return -1;

    if (sscanf(line, " %49s %c", input, &extra) != 1)
        return -1;

    if (!stringToInteger(input, &value))
        return -1;

    return value;
}



int hashFunction(int pid, int capacity)
{
    return (pid % capacity + capacity) % capacity;
}

void initHashMap(HashMap *map, int capacity)
{
    map->capacity = capacity;
    map->table = calloc(capacity, sizeof(PCB *));

    if (!map->table)
    {
        printf("Memory allocation failed.\n");
        exit(1);
    }
}

void insert(HashMap *map, PCB *p)
{
    int index = hashFunction(p->pid, map->capacity);

    for (int i = 0; i < map->capacity; i++)
    {
        int pos = (index + i) % map->capacity;

        if (map->table[pos] == NULL)
        {
            map->table[pos] = p;
            return;
        }
    }

    printf("Hashmap is full.\n");
    exit(1);
}

PCB *search(HashMap *map, int pid)
{
    int index = hashFunction(pid, map->capacity);

    for (int i = 0; i < map->capacity; i++)
    {
        int pos = (index + i) % map->capacity;

        if (map->table[pos] == NULL)
            return NULL;

        if (map->table[pos]->pid == pid)
            return map->table[pos];
    }

    return NULL;
}


void initQueue(Queue *q)
{
    q->front = q->rear = NULL;
}

int isEmpty(Queue *q)
{
    return q->front == NULL;
}

void enqueue(Queue *q, PCB *p)
{
    QueueNode *newnode = malloc(sizeof(QueueNode));

    if (!newnode)
    {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    newnode->process = p;
    newnode->next = NULL;

    if (isEmpty(q))
    {
        q->front = q->rear = newnode;
    }
    else
    {
        q->rear->next = newnode;
        q->rear = newnode;
    }
}

PCB *dequeue(Queue *q)
{
    if (isEmpty(q))
        return NULL;

    QueueNode *temp = q->front;
    PCB *p = temp->process;

    q->front = q->front->next;

    if (q->front == NULL)
        q->rear = NULL;

    free(temp);

    return p;
}

void removeProcess(Queue *q, int pid)
{
    QueueNode *current = q->front;
    QueueNode *prev = NULL;

    while (current)
    {
        if (current->process->pid == pid)
        {
            if (prev == NULL)
                q->front = current->next;
            else
                prev->next = current->next;

            if (current == q->rear)
                q->rear = prev;

            free(current);
            return;
        }

        prev = current;
        current = current->next;
    }
}

void clearQueue(Queue *q)
{
    while (!isEmpty(q))
        dequeue(q);
}


void terminateProcess(PCB *p, Queue *terminated,
                      int time, int killed)
{
    if (p->state == TERMINATED)
        return;

    if (p->state == WAITING && !p->io_done)
    {
        p->io_used = time - p->io_begin_time;

        if (p->io_used > p->io_duration)
            p->io_used = p->io_duration;

        if (p->io_used < 0)
            p->io_used = 0;
    }

    p->state = TERMINATED;
    p->killed = killed;
    p->completion = time;
    p->turnaround = time;
    p->waiting = p->turnaround - p->executed - p->io_used;

    enqueue(terminated, p);

    printf("[TIME %d] PID %d (%s) %s\n",
           time, p->pid, p->name,
           killed ? "KILLED" : "COMPLETED");
}


void completeIO(Queue *waiting, Queue *ready, int time)
{
    QueueNode *current = waiting->front;
    QueueNode *prev = NULL;

    while (current)
    {
        PCB *p = current->process;
        QueueNode *next = current->next;

        if (p->io_end_time <= time)
        {
            if (prev == NULL)
                waiting->front = next;
            else
                prev->next = next;

            if (current == waiting->rear)
                waiting->rear = prev;

            free(current);

            p->io_done = 1;
            p->io_used = p->io_duration;
            p->state = READY;

            enqueue(ready, p);

            printf("[TIME %d] PID %d (%s) I/O COMPLETED\n",
                   time, p->pid, p->name);
        }
        else
        {
            prev = current;
        }

        current = next;
    }
}



void inputProcesses()
{
    char line[LINE_SIZE];
    char name[NAME_SIZE];
    char pidInput[NAME_SIZE];
    char burstInput[NAME_SIZE];
    char ioStartInput[NAME_SIZE];
    char ioDurationInput[NAME_SIZE];
    char extra;

    printf("Enter number of processes: ");
    n = readInt();

    if (n <= 0 || n > 100)
    {
        printf("Invalid number of processes.\n");
        exit(1);
    }

    processes = calloc(n, sizeof(PCB));

    if (!processes)
    {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    initHashMap(&map, 2 * n + 1);

    printf("\nEnter process details:\n");
    printf("Name PID CPU_Burst IO_Start IO_Duration\n\n");

    for (int i = 0; i < n; i++)
    {
        PCB *p = &processes[i];

        if (!readLine(line, LINE_SIZE))
        {
            printf("Invalid input.\n");
            exit(1);
        }

        if (sscanf(line, "%49s %49s %49s %49s %49s %c",
                   name, pidInput, burstInput,
                   ioStartInput, ioDurationInput, &extra) != 5)
        {
            printf("Invalid input. Enter exactly 5 fields.\n");
            exit(1);
        }

        if (!validateName(name))
        {
            printf("Invalid process name.\n");
            exit(1);
        }

        if (!stringToInteger(pidInput, &p->pid) ||
            !stringToInteger(burstInput, &p->burst))
        {
            printf("Invalid PID or CPU burst.\n");
            exit(1);
        }

        if (strcmp(ioStartInput, "-") == 0 &&
            strcmp(ioDurationInput, "-") == 0)
        {
            p->io_start = 0;
            p->io_duration = 0;
        }
        else
        {
            if (!stringToInteger(ioStartInput, &p->io_start) ||
                !stringToInteger(ioDurationInput, &p->io_duration))
            {
                printf("Invalid I/O details.\n");
                exit(1);
            }
        }

        if (p->pid <= 0 ||
            p->burst <= 0 ||
            p->io_start < 0 ||
            p->io_duration < 0 ||
            (p->io_duration > 0 && p->io_start >= p->burst) ||
            search(&map, p->pid) != NULL)
        {
            printf("Invalid process details.\n");
            exit(1);
        }

        strcpy(p->name, name);

        p->state = READY;
        p->executed = 0;
        p->io_used = 0;
        p->io_done = (p->io_duration == 0);
        p->io_begin_time = -1;
        p->io_end_time = -1;
        p->turnaround = 0;
        p->completion = 0;
        p->waiting = 0;
        p->killed = 0;

        insert(&map, p);

        if (p->io_start == 0 && p->io_duration > 0)
        {
            p->state = WAITING;
            p->io_begin_time = 0;
            p->io_end_time = p->io_duration;

            enqueue(&waiting, p);
        }
        else
        {
            enqueue(&ready, p);
        }
    }
}


void inputKillEvents()
{
    char line[LINE_SIZE];
    char command[NAME_SIZE];
    char pidInput[NAME_SIZE];
    char timeInput[NAME_SIZE];
    char extra;

    printf("\nEnter number of kill events: ");
    k = readInt();

    if (k < 0 || k > 100)
    {
        printf("Invalid number of kill events.\n");
        exit(1);
    }

    events = calloc(k > 0 ? k : 1, sizeof(KillEvent));

    if (!events)
    {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    printf("Enter kill events (KILL PID TIME):\n");

    for (int i = 0; i < k; i++)
    {
        if (!readLine(line, LINE_SIZE))
        {
            printf("Invalid kill event.\n");
            exit(1);
        }

        if (sscanf(line, "%49s %49s %49s %c",
                   command, pidInput, timeInput, &extra) != 3)
        {
            printf("Invalid kill event.\n");
            exit(1);
        }

        if (strcmp(command, "KILL") != 0 ||
            !stringToInteger(pidInput, &events[i].pid) ||
            !stringToInteger(timeInput, &events[i].time) ||
            events[i].time < 0 ||
            search(&map, events[i].pid) == NULL)
        {
            printf("Invalid kill event.\n");
            exit(1);
        }
    }
}



void delayTick()
{
    Sleep(1000);
}



void simulateFCFS()
{
    int time = 0;
    int active = n;
    PCB *running = NULL;

    printf("\n========== SIMULATION STARTED ==========\n");

    while (active > 0)
    {
        

        for (int i = 0; i < k; i++)
        {
            if (events[i].processed ||
                events[i].time != time)
                continue;

            events[i].processed = 1;

            PCB *p = search(&map, events[i].pid);

            if (p == NULL || p->state == TERMINATED)
                continue;

            if (running == p)
                running = NULL;

            removeProcess(&ready, p->pid);
            removeProcess(&waiting, p->pid);

            terminateProcess(p, &terminated, time, 1);
            active--;
        }


        completeIO(&waiting, &ready, time);


        if (running == NULL)
        {
            running = dequeue(&ready);

            if (running != NULL)
            {
                running->state = RUNNING;

                printf("[TIME %d] PID %d RUNNING\n",
                       time, running->pid);
            }
        }


        if (running != NULL)
        {
            PCB *p = running;

            p->executed++;

            printf("[TIME %d-%d] CPU: PID %d, %d/%d\n",
                   time, time + 1, p->pid,
                   p->executed, p->burst);

            if (p->executed >= p->burst)
            {
                running = NULL;

                terminateProcess(p, &terminated,
                                 time + 1, 0);

                active--;
            }
            else if (!p->io_done &&
                     p->io_duration > 0 &&
                     p->executed == p->io_start)
            {
                running = NULL;
                p->state = WAITING;

                p->io_begin_time = time + 1;
                p->io_end_time = p->io_begin_time +
                                 p->io_duration;

                enqueue(&waiting, p);
            }
        }

        delayTick();
        time++;
    }
}


void display()
{
    PCB *p;

    printf("\n%-8s %-15s %-8s %-8s %-15s %-12s %-10s\n",
           "PID", "NAME", "CPU", "IO",
           "STATUS", "TURNAROUND", "WAITING");

    while ((p = dequeue(&terminated)) != NULL)
    {
        if (p->killed)
        {
            printf("%-8d %-15s %-8d %-8d %-15s %-12s %-10s\n",
                   p->pid, p->name, p->burst, p->io_used,
                   "KILLED", "-", "-");
        }
        else
        {
            printf("%-8d %-15s %-8d %-8d %-15s %-12d %-10d\n",
                   p->pid, p->name, p->burst, p->io_used,
                   "OK", p->turnaround, p->waiting);
        }
    }
}


int main()
{
    initQueue(&ready);
    initQueue(&waiting);
    initQueue(&terminated);

    inputProcesses();
    inputKillEvents();

    simulateFCFS();

    display();

    clearQueue(&ready);
    clearQueue(&waiting);
    clearQueue(&terminated);

    free(map.table);
    free(processes);
    free(events);

    return 0;
}
