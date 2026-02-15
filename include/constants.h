#ifndef CONSTANTS_H
#define CONSTANTS_H

/*
int64-sized ENTRIES

These values should be adapted with the entropy of the file...
Adapting them might require a second reading pass...
The higher the ratio between BYTES_PER_ENTRY and BYTES_PER_INDEX, the higher the compression ratio
*/

const int BYTES_PER_INDEX = 1;
typedef short INDEX;

const int BYTES_PER_ENTRY = 4;


const int MAX_BUFFER_SIZE = BYTES_PER_INDEX * BYTES_PER_ENTRY * 256;
const int MAX_ENTRIES_COUNT = MAX_BUFFER_SIZE / BYTES_PER_ENTRY;

#endif
