#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "constants.h"
#include "entry.h"


void safe_free(void **ptr) {
    if (ptr != NULL && *ptr != NULL) {
        free(*ptr);
        *ptr = NULL;
    }
}

void clear_entries(entry_t* p_entries, int count)
{
    for(int i=0;i<count;i++)
    {
        char* data = p_entries[i].data;
        memset(data, 0, BYTES_PER_ENTRY);
        
        //safe_free(p_entries[i].offsets);
        p_entries[i].offsets = malloc(MAX_ENTRIES_COUNT * BYTES_PER_INDEX);
    }
}




int load_blob(const char* path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return 1;

    char buffer[MAX_BUFFER_SIZE];
    size_t n = fread(buffer, 1, sizeof(buffer), f);

    printf("Read %d bytes from %s\n", n, path);

    entry_t entries[MAX_ENTRIES_COUNT];
    clear_entries(entries, MAX_ENTRIES_COUNT);

    printf("Cleared entries\n");

    int entries_count = 0;
    int total_index_count = 0;
    char empty[BYTES_PER_ENTRY] = {0};

    printf("Looping\n");

    for(INDEX i=0;i<n;i+=BYTES_PER_ENTRY)
    {
        if(!strncmp(empty, buffer + i, BYTES_PER_ENTRY)) 
            continue;

        for(int e=0;e<entries_count;e++)
        {
            if(!strncmp(entries[e].data, buffer + i, BYTES_PER_ENTRY)) 
            {
                entries[e].offsets[entries[e].count] = i;
                entries[e].count += 1;
                total_index_count += 1;
                break;
            }
        }

        entry_t* current_entry = &(entries[entries_count]);
        memcpy(current_entry->data, buffer + i, BYTES_PER_ENTRY);
        current_entry->offsets[0] = i;
        current_entry->count = 1;
        total_index_count += 1;
        
        entries_count += 1;
    }

    printf("Created %d entries with %d indexes\n", entries_count, total_index_count);
    int total = entries_count * BYTES_PER_ENTRY + total_index_count * BYTES_PER_INDEX;
    printf("Total overhead %d out of %d bytes\n", total, n);


    fclose(f);
    return 0;
}




int main() 
{
    // load_blob("blob.bin");   
    load_blob("calc.exe");   
    return 0;
}