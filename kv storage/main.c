#include "table.h"
#include "storage.h"
#include <string.h>

int main(int argc, char *argv[])
{
    HashTable *table = table_create(16);
    loadFromStorage(table, "data.kv");

    for (int i = 0; i < argc; i++)
    {
        if (strcmp(argv[i], "set") == 0)
        {
            table_set(table, argv[2], argv[3]);
            saveToStorage(table, "data.kv");
            return 0;
        }
        if (strcmp(argv[i], "get") == 0)
        {
            table_get(table, argv[2]);
            return 0;
        }
        if (strcmp(argv[i], "del") == 0)
        {
            table_delete(table, argv[2]);
            saveToStorage(table, "data.kv");

            return 0;
        }
        if (strcmp(argv[i], "list") == 0)
        {
            table_list(table);
            return 0;
        }
    }

    saveToStorage(table, "data.kv");
    table_free(&table);

    return 0;
}