#ifndef STORAGE_H
#define STORAGE_H

#include "table.h"


int saveToStorage(HashTable *table, const char *filename);
int loadFromStorage(HashTable *table, const char *filename);

#endif