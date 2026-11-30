/*
 * @Author: Kripendra Singh
 * @Description: This program demonstrates an LRU Cache implementation using a HashMap and a Doubly Linked List.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 1009
#define MAX_CAPACITY 1000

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

int readInteger(const char *message)
{
    int number;
    char ch;

    while (1)
    {
        printf("%s", message);

        if (scanf("%d", &number) == 1)
        {
            while ((ch = getchar()) == ' ' || ch == '\t');

            if (ch == '\n' || ch == EOF)
            {
                return number;
            }
        }
        else
        {
            while ((ch = getchar()) != '\n' && ch != EOF);
        }

        printf("Invalid input. Enter a valid integer.\n");

        if (ch == EOF)
        {
            return 0;
        }
    }
}

int hashFunction(int key, int bucketCount)
{
    return (unsigned int)key % bucketCount;
}

HashMap *createHashMap(int bucketCount)
{
    HashMap *map = malloc(sizeof(HashMap));

    if (map == NULL)
    {
        return NULL;
    }

    map->buckets = calloc(bucketCount, sizeof(HashNode *));

    if (map->buckets == NULL)
    {
        free(map);
        return NULL;
    }

    map->bucketCount = bucketCount;

    return map;
}

QueueNode *searchHashMap(HashMap *map, int key)
{
    int index = hashFunction(key, map->bucketCount);

    HashNode *current = map->buckets[index];

    while (current != NULL)
    {
        if (current->key == key)
        {
            return current->queueNode;
        }

        current = current->next;
    }

    return NULL;
}

int insertHashMap(HashMap *map, int key, QueueNode *queueNode)
{
    int index = hashFunction(key, map->bucketCount);

    HashNode *current = map->buckets[index];

    while (current != NULL)
    {
        if (current->key == key)
        {
            current->queueNode = queueNode;
            return 1;
        }

        current = current->next;
    }

    HashNode *newNode = malloc(sizeof(HashNode));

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

void destroyHashMap(HashMap *map)
{
    if (map == NULL)
    {
        return;
    }

    for (int i = 0; i < map->bucketCount; i++)
    {
        HashNode *current = map->buckets[i];

        while (current != NULL)
        {
            HashNode *temp = current;
            current = current->next;
            free(temp);
        }
    }

    free(map->buckets);
    free(map);
}

QueueNode *createQueueNode(int key, const char *value)
{
    QueueNode *newNode = malloc(sizeof(QueueNode));

    if (newNode == NULL)
    {
        return NULL;
    }

    newNode->value = malloc(strlen(value) + 1);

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
    if (capacity < 1 || capacity > MAX_CAPACITY)
    {
        return NULL;
    }

    LRUCache *cache = malloc(sizeof(LRUCache));

    if (cache == NULL)
    {
        return NULL;
    }

    cache->map = createHashMap(HASH_SIZE);

    if (cache->map == NULL)
    {
        free(cache);
        return NULL;
    }

    cache->capacity = capacity;
    cache->size = 0;
    cache->head = NULL;
    cache->tail = NULL;

    return cache;
}

char *get(LRUCache *cache, int key)
{
    QueueNode *node = searchHashMap(cache->map, key);

    if (node == NULL)
    {
        return NULL;
    }

    moveToHead(cache, node);

    return node->value;
}

int put(LRUCache *cache, int key, const char *value)
{
    QueueNode *node = searchHashMap(cache->map, key);

    if (node != NULL)
    {
        char *newValue = malloc(strlen(value) + 1);

        if (newValue == NULL)
        {
            return 0;
        }

        strcpy(newValue, value);

        free(node->value);
        node->value = newValue;

        moveToHead(cache, node);

        return 1;
    }

    QueueNode *newNode = createQueueNode(key, value);

    if (newNode == NULL)
    {
        return 0;
    }

    if (!insertHashMap(cache->map, key, newNode))
    {
        free(newNode->value);
        free(newNode);
        return 0;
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

    return 1;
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

    destroyHashMap(cache->map);
    free(cache);
}

int main()
{
    int capacity;
    char command[20];
    int key;
    char value[100];

    LRUCache *cache = NULL;

    while (scanf("%19s", command) == 1)
    {
        if (strcmp(command, "createCache") == 0)
        {
            if (scanf("%d", &capacity) != 1)
            {
                printf("Invalid capacity\n");
                break;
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
        }
        else if (strcmp(command, "put") == 0)
        {
            if (cache == NULL)
            {
                printf("Create cache first\n");
                continue;
            }

            if (scanf("%d %99s", &key, value) != 2)
            {
                printf("Invalid input\n");
                break;
            }

            if (!put(cache, key, value))
            {
                printf("Insertion failed\n");
            }
        }
        else if (strcmp(command, "get") == 0)
        {
            if (cache == NULL)
            {
                printf("Create cache first\n");
                continue;
            }

            if (scanf("%d", &key) != 1)
            {
                printf("Invalid input\n");
                break;
            }

            char *result = get(cache, key);

            if (result != NULL)
            {
                printf("%s\n", result);
            }
            else
            {
                printf("NULL\n");
            }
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