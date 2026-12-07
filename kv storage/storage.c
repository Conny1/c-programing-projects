#include "storage.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int saveToStorage(HashTable *table, const char *filename)
{
    if (table == NULL || filename == NULL)
    {
        return -1;
    }

    // 1. Open file in binary write mode ("wb")
    FILE *file = fopen(filename, "wb");
    if (file == NULL)
    {
        return -1;
    }

    // 2. Write the 4-byte magic number ("KVDB")
    const char magic[4] = {'K', 'V', 'D', 'B'};
    if (fwrite(magic, sizeof(char), 4, file) != 4)
    {
        fclose(file);
        return -1;
    }

    // 3. Write the total entry count (1 size_t integer)
    if (fwrite(&table->count, sizeof(size_t), 1, file) != 1)
    {
        fclose(file);
        return -1;
    }

    // 4. Loop through every bucket and every entry in the chain
    for (size_t i = 0; i < table->bucketsNo; i++)
    {
        Entry *current = table->buckets[i];
        while (current != NULL)
        {
            size_t key_len = strlen(current->key);
            size_t val_len = strlen(current->value);

            // Write key length, then key bytes
            if (fwrite(&key_len, sizeof(size_t), 1, file) != 1 ||
                fwrite(current->key, sizeof(char), key_len, file) != key_len)
            {
                fclose(file);
                return -1;
            }

            // Write value length, then value bytes
            if (fwrite(&val_len, sizeof(size_t), 1, file) != 1 ||
                fwrite(current->value, sizeof(char), val_len, file) != val_len)
            {
                fclose(file);
                return -1;
            }

            current = current->next;
        }
    }

    fclose(file);
    return 0;
}


int loadFromStorage(HashTable *table, const char *filename)
{
    if (table == NULL || filename == NULL)
    {
        return -1;
    }

    // 1. Open file in binary read mode ("rb")
    FILE *file = fopen(filename, "rb");
    if (file == NULL)
    {
        // First time running ./kv before data.kv exists is normal, not an error
        return 0;
    }

    // 2. Read and verify the 4-byte magic number ("KVDB")
    char magic[4];
    if (fread(magic, sizeof(char), 4, file) != 4 || memcmp(magic, "KVDB", 4) != 0)
    {
        fprintf(stderr, "Error: invalid or corrupt file header\n");
        fclose(file);
        return -1;
    }

    // 3. Read the total entry count
    size_t entry_count = 0;
    if (fread(&entry_count, sizeof(size_t), 1, file) != 1)
    {
        fprintf(stderr, "Error: truncated file (missing count)\n");
        fclose(file);
        return -1;
    }

    // 4. Loop entry_count times to read each key and value
    for (size_t i = 0; i < entry_count; i++)
    {
        size_t key_len = 0;
        if (fread(&key_len, sizeof(size_t), 1, file) != 1)
        {
            fprintf(stderr, "Error: truncated file reading key length\n");
            fclose(file);
            return -1;
        }

        // Allocate key_len + 1 so we can add the '\0' terminator
        char *key = malloc(key_len + 1);
        if (key == NULL)
        {
            fclose(file);
            return -1;
        }

        if (fread(key, sizeof(char), key_len, file) != key_len)
        {
            fprintf(stderr, "Error: truncated file reading key bytes\n");
            free(key);
            fclose(file);
            return -1;
        }
        key[key_len] = '\0'; // Turn raw bytes back into a valid C string

        // Now read value length and value bytes
        size_t val_len = 0;
        if (fread(&val_len, sizeof(size_t), 1, file) != 1)
        {
            fprintf(stderr, "Error: truncated file reading value length\n");
            free(key);
            fclose(file);
            return -1;
        }

        char *val = malloc(val_len + 1);
        if (val == NULL)
        {
            free(key);
            fclose(file);
            return -1;
        }

        if (fread(val, sizeof(char), val_len, file) != val_len)
        {
            fprintf(stderr, "Error: truncated file reading value bytes\n");
            free(key);
            free(val);
            fclose(file);
            return -1;
        }
        val[val_len] = '\0';

        // 5. Insert into hash table (table_set makes its own copies, so free temp buffers)
        table_set(table, key, val);
        free(key);
        free(val);
    }

    fclose(file);
    return 0;
}

