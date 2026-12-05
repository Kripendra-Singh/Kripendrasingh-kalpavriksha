  /*
 * @Author: Kripendra Singh
 * @Description: This program demonstrates an LRU Cache implementation using a HashMap and a Doubly Linked List.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 1009
#define MAX_CAPACITY 1000
#define MAX_VALUE 100

typedef struct QueueNode
{
    int key;
    char *value;
    struct QueueNode *prev;
    struct QueueNode *next;
} QueueNode;

typedef struct HashNode
{
    int key;
    QueueNode *queueNode;
    struct HashNode *next;
} HashNode;

typedef struct HashMap
{
    HashNode **buckets;
    int bucketCount;
} HashMap;

typedef struct LRUCache
{
    int capacity;
    int size;
    QueueNode *head;
    QueueNode *tail;
    HashMap *map;
} LRUCache;

int readInteger(int *number)
{
    int ch;

    if (scanf("%d", number) != 1)
    {
        while ((ch = getchar()) != '\n' && ch != EOF);
        return 0;
    }

    ch = getchar();

    while (ch == ' ' || ch == '\t')
    {
        ch = getchar();
    }

    if (ch != '\n' && ch != EOF)
    {
        while (ch != '\n' && ch != EOF)
        {
            ch = getchar();
        }
        return 0;
    }

    return 1;
}

int readPutInput(int *key, char *value)
{
    int ch;
    int i = 0;

    if (scanf("%d", key) != 1)
    {
        while ((ch = getchar()) != '\n' && ch != EOF);
        return 0;
    }

    ch = getchar();

    if (ch != ' ' && ch != '\t')
    {
        while (ch != '\n' && ch != EOF)
        {
            ch = getchar();
        }
        return 0;
    }

    while (ch == ' ' || ch == '\t')
    {
        ch = getchar();
    }

    if (ch == '\n' || ch == EOF)
    {
        return 0;
    }

    while (ch != ' ' && ch != '\t' && ch != '\n' && ch != EOF)
    {
        if (i >= MAX_VALUE - 1)
        {
            while (ch != '\n' && ch != EOF)
            {
                ch = getchar();
            }
            return 0;
        }

        value[i++] = (char)ch;
        ch = getchar();
    }

    value[i] = '\0';

    while (ch == ' ' || ch == '\t')
    {
        ch = getchar();
    }

    if (ch != '\n' && ch != EOF)
    {
        while (ch != '\n' && ch != EOF)
        {
            ch = getchar();
        }
        return 0;
    }

    return 1;
}

HashMap *createHashMap(int bucketCount)
{
    HashMap *map = (HashMap *)malloc(sizeof(HashMap));

    if (map == NULL)
    {
        return NULL;
    }

    map->buckets = (HashNode **)calloc(bucketCount, sizeof(HashNode *));

    if (map->buckets == NULL)
    {
        free(map);
        return NULL;
    }

    map->bucketCount = bucketCount;

    return map;
}

int hashFunction(int key, int bucketCount)
{
    int index = key % bucketCount;

    if (index < 0)
    {
        index += bucketCount;
    }

    return index;
}

HashNode *searchHashMap(HashMap *map, int key)
{
    int index = hashFunction(key, map->bucketCount);
    HashNode *current = map->buckets[index];

    while (current != NULL)
    {
        if (current->key == key)
        {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

int insertHashMap(HashMap *map, int key, QueueNode *queueNode)
{
    int index = hashFunction(key, map->bucketCount);

    HashNode *newNode = (HashNode *)malloc(sizeof(HashNode));

    if (newNode == NULL)
    {
        return 0;
    }

    newNode->key = key;
    newNode->queueNode = queueNode;
    newNode->next = map->buckets[index];

    map->buckets[index] = newNode;

    return 1;
}

void deleteHashMap(HashMap *map, int key)
{
    int index = hashFunction(key, map->bucketCount);

    HashNode *current = map->buckets[index];
    HashNode *previous = NULL;

    while (current != NULL)
    {
        if (current->key == key)
        {
            if (previous == NULL)
            {
                map->buckets[index] = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            free(current);
            return;
        }

        previous = current;
        current = current->next;
    }
}

QueueNode *createQueueNode(int key, const char *value)
{
    QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));

    if (newNode == NULL)
    {
        return NULL;
    }

    newNode->value = (char *)malloc(strlen(value) + 1);

    if (newNode->value == NULL)
    {
        free(newNode);
        return NULL;
    }

    strcpy(newNode->value, value);

    newNode->key = key;
    newNode->prev = NULL;
    newNode->next = NULL;

    return newNode;
}

void removeNode(LRUCache *cache, QueueNode *node)
{
    if (node->prev != NULL)
    {
        node->prev->next = node->next;
    }
    else
    {
        cache->head = node->next;
    }

    if (node->next != NULL)
    {
        node->next->prev = node->prev;
    }
    else
    {
        cache->tail = node->prev;
    }

    node->prev = NULL;
    node->next = NULL;
}

void insertAtHead(LRUCache *cache, QueueNode *node)
{
    node->prev = NULL;
    node->next = cache->head;

    if (cache->head != NULL)
    {
        cache->head->prev = node;
    }
    else
    {
        cache->tail = node;
    }

    cache->head = node;
}

void moveToHead(LRUCache *cache, QueueNode *node)
{
    if (cache->head == node)
    {
        return;
    }

    removeNode(cache, node);
    insertAtHead(cache, node);
}

LRUCache *createCache(int capacity)
{
    if (capacity <= 0 || capacity > MAX_CAPACITY)
    {
        return NULL;
    }

    LRUCache *cache = (LRUCache *)malloc(sizeof(LRUCache));

    if (cache == NULL)
    {
        return NULL;
    }

    cache->capacity = capacity;
    cache->size = 0;
    cache->head = NULL;
    cache->tail = NULL;

    cache->map = createHashMap(HASH_SIZE);

    if (cache->map == NULL)
    {
        free(cache);
        return NULL;
    }

    return cache;
}

void put(LRUCache *cache, int key, const char *value)
{
    HashNode *hashNode = searchHashMap(cache->map, key);

    if (hashNode != NULL)
    {
        QueueNode *node = hashNode->queueNode;

        char *newValue = (char *)malloc(strlen(value) + 1);

        if (newValue == NULL)
        {
            printf("Memory allocation failed\n");
            return;
        }

        strcpy(newValue, value);

        free(node->value);
        node->value = newValue;

        moveToHead(cache, node);

        printf("Value updated successfully\n");
        return;
    }

    QueueNode *newNode = createQueueNode(key, value);

    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    if (!insertHashMap(cache->map, key, newNode))
    {
        free(newNode->value);
        free(newNode);
        printf("Memory allocation failed\n");
        return;
    }

    insertAtHead(cache, newNode);
    cache->size++;

    if (cache->size > cache->capacity)
    {
        QueueNode *lruNode = cache->tail;

        removeNode(cache, lruNode);
        deleteHashMap(cache->map, lruNode->key);

        free(lruNode->value);
        free(lruNode);

        cache->size--;
    }

    printf("Value inserted successfully\n");
}

void get(LRUCache *cache, int key)
{
    HashNode *hashNode = searchHashMap(cache->map, key);

    if (hashNode == NULL)
    {
        printf("Key not found\n");
        return;
    }

    QueueNode *node = hashNode->queueNode;

    printf("Value: %s\n", node->value);

    moveToHead(cache, node);
}

void displayCache(LRUCache *cache)
{
    QueueNode *current = cache->head;

    printf("Cache (Most Recent to Least Recent): ");

    while (current != NULL)
    {
        printf("[%d: %s] ", current->key, current->value);
        current = current->next;
    }

    printf("\n");
}

void destroyCache(LRUCache *cache)
{
    if (cache == NULL)
    {
        return;
    }

    QueueNode *current = cache->head;

    while (current != NULL)
    {
        QueueNode *temp = current;
        current = current->next;

        free(temp->value);
        free(temp);
    }

    for (int i = 0; i < cache->map->bucketCount; i++)
    {
        HashNode *currentHash = cache->map->buckets[i];

        while (currentHash != NULL)
        {
            HashNode *temp = currentHash;
            currentHash = currentHash->next;
            free(temp);
        }
    }

    free(cache->map->buckets);
    free(cache->map);
    free(cache);
}


int main()
{
    LRUCache *cache = NULL;
    char command[20];

    while (scanf("%19s", command) == 1)
    {
        if (strcmp(command, "createCache") == 0)
        {
            int capacity;

            if (!readInteger(&capacity))
            {
                printf("Invalid capacity input\n");
                continue;
            }

            if (capacity <= 0 || capacity > MAX_CAPACITY)
            {
                printf("Capacity must be between 1 and %d\n", MAX_CAPACITY);
                continue;
            }

            LRUCache *newCache = createCache(capacity);

            if (newCache == NULL)
            {
                printf("Cache creation failed\n");
                continue;
            }

            if (cache != NULL)
            {
                destroyCache(cache);
            }

            cache = newCache;

            printf("Cache created successfully\n");
        }
        else if (strcmp(command, "put") == 0)
        {
            int key;
            char value[MAX_VALUE];

            if (cache == NULL)
            {
                printf("Create cache first\n");
                continue;
            }

            if (!readPutInput(&key, value))
            {
                printf("Invalid put input\n");
                continue;
            }

            put(cache, key, value);
        }
        else if (strcmp(command, "get") == 0)
        {
            int key;

            if (cache == NULL)
            {
                printf("Create cache first\n");
                continue;
            }

            if (!readInteger(&key))
            {
                printf("Invalid get input\n");
                continue;
            }

            get(cache, key);
        }
        else if (strcmp(command, "display") == 0)
        {
            if (cache == NULL)
            {
                printf("Create cache first\n");
                continue;
            }

            displayCache(cache);
        }
        else if (strcmp(command, "exit") == 0)
        {
            break;
        }
        else
        {
            printf("Invalid command\n");
        }
    }

    destroyCache(cache);

    return 0;
}
