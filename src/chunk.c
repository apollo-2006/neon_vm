#include <stdio.h>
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
        uint8_t* grown = realloc(chunk->code, sizeof(uint8_t) * chunk->capacity);
        if (grown == NULL) {
            fprintf(stderr, "neon_vm: out of memory growing bytecode chunk\n");
            exit(1);
        }
        chunk->code = grown;
    }

    chunk->code[chunk->count] = byte;
    chunk->count++;
}

int addConstant(Chunk* chunk, double value) {
    if (chunk->constantCapacity < chunk->constantCount + 1) {
        int oldCapacity = chunk->constantCapacity;
        chunk->constantCapacity = oldCapacity < 8 ? 8 : oldCapacity * 2;
        double* grown = realloc(chunk->constants, sizeof(double) * chunk->constantCapacity);
        if (grown == NULL) {
            fprintf(stderr, "neon_vm: out of memory growing constant pool\n");
            exit(1);
        }
        chunk->constants = grown;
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