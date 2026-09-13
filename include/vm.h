#ifndef VM_H
#define VM_H

#include "chunk.h"

#define STACK_MAX 256

typedef enum {
    INTERPRET_OK,
    INTERPRET_COMPILE_ERROR,
    INTERPRET_RUNTIME_ERROR
} InterpretResult;

// What one instruction did. interpret() loops on vmStep() until it stops
// returning STEP_OK; a debugger or the web demo calls it one instruction at a time.
typedef enum {
    STEP_OK,       // executed one instruction, more to come
    STEP_HALT,     // executed OP_RETURN; the result is in vm.result
    STEP_ERROR     // runtime error; the message is in vm.error
} StepResult;

typedef struct {
    Chunk* chunk;
    uint8_t* ip;             // Instruction Pointer: tracks where we are in the bytecode
    double stack[STACK_MAX]; // The VM's memory stack
    double* stackTop;        // Points to just past the last item pushed
    double result;           // Value popped by OP_RETURN
    const char* error;       // Set when a step returns STEP_ERROR
} VM;

extern VM vm;

void initVM(void);
void freeVM(void);
InterpretResult interpret(Chunk* chunk);

// Point the VM at a chunk and clear the stack, without running anything.
void vmLoad(Chunk* chunk);
// Execute exactly one instruction.
StepResult vmStep(void);

#endif
