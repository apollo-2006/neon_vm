#include <stdlib.h>
#include "../include/chunk.h"

void initChunk(Chunk* chunk) {
    chunk->count = 0;
    chunk->capacity = 0;
    chunk->code = NULL;

    chunk->constantCount = 0;
    chunk->constantCapacity = 0;
    chunk->constants = NULL;
}

void writeChunk(Chunk* chunk, uint8_t byte) {
    if (chunk->capacity < chunk->count + 1) {
        int oldCapacity = chunk->capacity;
        chunk->capacity = oldCapacity < 8 ? 8 : oldCapacity * 2;
        chunk->code = realloc(chunk->code, sizeof(uint8_t) * chunk->capacity);
    }

    chunk->code[chunk->count] = byte;
    chunk->count++;
}

int addConstant(Chunk* chunk, double value) {
    if (chunk->constantCapacity < chunk->constantCount + 1) {
        int oldCapacity = chunk->constantCapacity;
        chunk->constantCapacity = oldCapacity < 8 ? 8 : oldCapacity * 2;
        chunk->constants = realloc(chunk->constants, sizeof(double) * chunk->constantCapacity);
    }

    chunk->constants[chunk->constantCount] = value;
    chunk->constantCount++;
    return chunk->constantCount - 1; // Return the index where the constant was saved
}

void freeChunk(Chunk* chunk) {
    free(chunk->code);
    free(chunk->constants);
    initChunk(chunk);
}