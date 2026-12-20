
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int *buffer;
int capacity;

int front = 0;
int rear = 0;
int count = 0;

int N, P, C;

int producedCount = 0;
int consumedCount = 0;
long long totalSum = 0;

int *input;

pthread_mutex_t mutex;
pthread_cond_t notFull;
pthread_cond_t notEmpty;

typedef struct
{
    int start;
    int end;
} ThreadData;

void initializeBuffer(int size)
{
    capacity = size;

    buffer = malloc(capacity * sizeof(int));

    if (buffer == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    front = 0;
    rear = 0;
    count = 0;

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&notFull, NULL);
    pthread_cond_init(&notEmpty, NULL);
}

void insert(int value)
{
    pthread_mutex_lock(&mutex);

    while (count == capacity)
    {
        pthread_cond_wait(&notFull, &mutex);
    }

    buffer[rear] = value;

    rear = (rear + 1) % capacity;
    count++;

    producedCount++;

    pthread_cond_signal(&notEmpty);

    pthread_mutex_unlock(&mutex);
}

int removeElement(int *value)
{
    pthread_mutex_lock(&mutex);

    while (count == 0 && producedCount < N)
    {
        pthread_cond_wait(&notEmpty, &mutex);
    }

    if (count == 0 && producedCount == N)
    {
        pthread_mutex_unlock(&mutex);
        return 0;
    }

    *value = buffer[front];

    front = (front + 1) % capacity;
    count--;

    consumedCount++;
    totalSum += *value;

    pthread_cond_signal(&notFull);

    pthread_mutex_unlock(&mutex);

    return 1;
}

void *produce(void *arg)
{
    ThreadData *data = (ThreadData *)arg;

    for (int i = data->start; i < data->end; i++)
    {
        insert(input[i]);
    }

    return NULL;
}

void *consume(void *arg)
{
    int value;

    while (removeElement(&value))
    { 
    }

    return NULL;
}

void destroyBuffer()
{
    free(buffer);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&notFull);
    pthread_cond_destroy(&notEmpty);
}

int main()
{
    scanf("%d %d %d %d", &N, &P, &C, &capacity);

    if (N < 1 || N > 100000 ||
        P < 1 || P > 10 ||
        C < 1 || C > 10 ||
        capacity < 1 || capacity > 1000)
    {
        printf("Invalid input\n");
        return 1;
    }

    input = malloc(N * sizeof(int));

    if (input == NULL)
    {
        return 1;
    }

    for (int i = 0; i < N; i++)
    {
        scanf("%d", &input[i]);

        if (input[i] <= 0)
        {
            printf("Invalid input\n");
            free(input);
            return 1;
        }
    }

    initializeBuffer(capacity);

    pthread_t producers[10];
    pthread_t consumers[10];

    ThreadData producerData[10];

    for (int i = 0; i < C; i++)
    {
        pthread_create(&consumers[i], NULL, consume, NULL);
    }

    for (int i = 0; i < P; i++)
    {
        producerData[i].start = (i * N) / P;
        producerData[i].end = ((i + 1) * N) / P;

        pthread_create(&producers[i], NULL, produce,
                       &producerData[i]);
    }

    for (int i = 0; i < P; i++)
    {
        pthread_join(producers[i], NULL);
    }


    for (int i = 0; i < C; i++)
    {
        pthread_join(consumers[i], NULL);
    }

    printf("Total elements consumed: %d\n", consumedCount);
    printf("Sum of elements: %lld\n", totalSum);

    destroyBuffer();

    free(input);

    return 0;
}
