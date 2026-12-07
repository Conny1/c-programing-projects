#ifndef TABLE_H
#define TABLE_H

#include <stddef.h>

typedef struct Entry
{
    char *key;
    char *value;
    struct Entry *next;
} Entry;

typedef struct HashTable
{
    Entry **buckets;
    size_t bucketsNo;
    size_t count;
} HashTable;

HashTable *table_create(size_t size);
void table_set(HashTable *table, char *key, char *val);
void table_get(HashTable *table, char *key);
void table_delete(HashTable *table, char *key);
void table_free(HashTable **table);
void table_list(HashTable *table);


#endif