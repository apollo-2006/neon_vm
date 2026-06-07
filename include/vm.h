#ifndef VM_H
#define VM_H

#include "chunk.h"

#define STACK_MAX 256

typedef enum {
    INTERPRET_OK,
    INTERPRET_COMPILE_ERROR,
    INTERPRET_RUNTIME_ERROR
} InterpretResult;

typedef struct {
    Chunk* chunk;
    uint8_t* ip;          // Instruction Pointer: tracks where we are in the bytecode
    double stack[STACK_MAX]; // The VM's memory stack
    double* stackTop;     // Points to just past the last item pushed
} VM;

void initVM(void);
void freeVM(void);
InterpretResult interpret(Chunk* chunk);

void push(double value);
double pop(void);

#endif