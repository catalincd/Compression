#include "constants.h"

typedef struct
{
    char data[BYTES_PER_ENTRY];
    INDEX count;
    INDEX* offsets;
} entry_t;