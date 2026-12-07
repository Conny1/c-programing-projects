#include "table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

HashTable *table_create(size_t size)
{
    HashTable *table = malloc(sizeof(HashTable));
    if (table == NULL)
    {
        printf("Error alocation memory");
        return NULL;
    }
    table->buckets = calloc(size, sizeof(Entry *));
    table->bucketsNo = size;
    table->count = 0;
    return table;
}

static void strDuplicate(char **dest, char *word)
{
    if (dest == NULL || word == NULL)
    {
        return;
    }

    *dest = malloc(strlen(word) + 1);
    if (*dest != NULL)
    {
        memcpy(*dest, word, strlen(word) + 1);
    }
}

static Entry *list_insert(Entry **list, char *key, char *val)
{
    if (key == NULL || val == NULL)
    {
        return NULL;
    }
    Entry *newNode = malloc(sizeof(Entry));
    if (newNode == NULL)
    {
        printf("error allocating memmory");
        return NULL;
    }
    strDuplicate(&newNode->key, key);
    strDuplicate(&newNode->value, val);
    newNode->next = NULL;

    if (*list == NULL)
    {
        *list = newNode;
    }
    else
    {
        Entry *current = *list;
        while (current->next != NULL)
        {
            current = current->next;
        }
        current->next = newNode;
    }

    return newNode;
}

static Entry *list_find(Entry **list, char *key)
{

    if (key == NULL)
    {
        printf("Search val is not provided");
        return NULL;
    }

    Entry *current = *list;
    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

static void listItems(Entry **list)
{

    Entry *current = *list;
    while (current != NULL)
    {

        printf("%s = %s\n", current->key, current->value);
        current = current->next;
    }
}
static void list_free(Entry **list)
{
    if (*list == NULL || list == NULL)
    {
        printf("No values in The db\n");
        return;
    }

    Entry *current = *list;
    while (current != NULL)
    {

        Entry *node = current->next;
        free(current->value);
        free(current->key);
        free(current);
        current = node;
    }
    *list = NULL;
    if (*list == NULL)
    {
        printf("The list has been emptied\n");
    }
    else
    {
        printf("Error freeing up data\n");
    }
}
static void list_remove(Entry **list, char *key)
{
    if (list == NULL || *list == NULL)
    {
        printf("No values in The db\n");
        return;
    }

    Entry *current = *list;
    Entry *prev = NULL;
    while (current != NULL)
    {

        if (strcmp(current->key, key) == 0)
        {
            if (prev == NULL)
            {
                *list = current->next;
            }
            else
            {
                prev->next = current->next;
            }

            free(current->key);
            free(current->value);
            free(current);

            return;
        }
        prev = current;
        current = current->next;
    }
    printf("Key '%s' not found\n", key);
}

static unsigned long hashfunction(char *key, size_t bucketsNo)
{
    if (key == NULL)
    {
        printf("key is needed to proceed\n");
        return 0;
    }
    unsigned long hash = 5381;
    while (*key != '\0')
    {
        hash = (hash * 33) + *key;
        key++;
    }

    return hash % bucketsNo;
}
static void checkSizeandResizeTable(HashTable *table)
{
    if (table == NULL)
    {
        printf("tabe is empty\n");
        return;
    }
    size_t currentSize = table->bucketsNo;
    const int maxSize = 75; // this is a percentage

    long occupiedPercentage = (table->count * 100) / currentSize;
    if (occupiedPercentage > maxSize)
    {
        // update the size
        Entry **temp = calloc(currentSize * 2, sizeof(Entry *));
        if (temp == NULL)
        {
            return; // Keep old table intact if allocation fails
        }
        for (size_t i = 0; i < currentSize; i++)
        {

            Entry *currnt = table->buckets[i];

            while (currnt != NULL)
            {
                Entry *nextNode = currnt->next;
                unsigned long hashIndex = hashfunction(currnt->key, currentSize * 2);
                currnt->next = temp[hashIndex];
                temp[hashIndex] = currnt;
                currnt = nextNode;
            }
        }
        free(table->buckets);
        table->buckets = temp;
        table->bucketsNo = currentSize * 2;
    }
}

void table_set(HashTable *table, char *key, char *val)
{
    checkSizeandResizeTable(table);
    unsigned long hashval = hashfunction(key, table->bucketsNo);
    Entry *found = list_find(&table->buckets[hashval], key);
    if (found != NULL)
    {
        free(found->value);
        strDuplicate(&found->value, val);
        printf("value updated since key exists\n");
    }
    else
    {
        list_insert(&table->buckets[hashval], key, val);
        table->count += 1;
        // printf("New value added\n");
    }
}
void table_get(HashTable *table, char *key)
{
    if (table == NULL)
    {
        printf("memory access error\n");
        return;
    }

    unsigned long hashval = hashfunction(key, table->bucketsNo);
    Entry *found = list_find(&table->buckets[hashval], key);
    if (found != NULL)
    {
        printf("%s \n", found->value);
        // free(found->key);
        // free(found->value);
        // free(found);
    }
}
void table_delete(HashTable *table, char *key)
{
    unsigned long hashval = hashfunction(key, table->bucketsNo);

    list_remove(&table->buckets[hashval], key);
    table->count -= 1;
}

void table_free(HashTable **table)
{
    size_t count = (*table)->bucketsNo;

    for (size_t i = 0; i < count; i++)
    {
        list_free(&(*table)->buckets[i]);
    }

    free((*table)->buckets);
    free(*table);
    *table = NULL;
}
void table_list(HashTable *table)
{
    if (table == NULL)
    {
        printf("memory access error\n");
        return;
    }

    for (size_t i = 0; i < table->bucketsNo; i++)
    {
        listItems(&table->buckets[i]);
    }
}
