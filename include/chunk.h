#ifndef CHUNK_H
#define CHUNK_H

#include "common.h"

// The instruction set architecture (ISA) of our virtual CPU
typedef enum {
    OP_CONSTANT,
    OP_ADD,
    OP_SUBTRACT,
    OP_MULTIPLY,
    OP_DIVIDE,
    OP_RETURN,
} OpCode;

// A dynamic array to hold our bytecode and the constants it uses
typedef struct {
    int count;
    int capacity;
    uint8_t* code;

    // An array to hold actual values (like the number '3.14') that opcodes reference
    double* constants;
    int constantCount;
    int constantCapacity;
} Chunk;

void initChunk(Chunk* chunk);
void writeChunk(Chunk* chunk, uint8_t byte);
int addConstant(Chunk* chunk, double value);
void freeChunk(Chunk* chunk);

#endif