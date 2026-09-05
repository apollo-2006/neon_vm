#include <stdio.h>
#include "../include/vm.h"

VM vm;

static void resetStack(void) {
    vm.stackTop = vm.stack;
}

void initVM(void) {
    resetStack();
}

void freeVM(void) {
    // Cleanup if necessary
}

void push(double value) {
    *vm.stackTop = value;
    vm.stackTop++;
}

double pop(void) {
    vm.stackTop--;
    return *vm.stackTop;
}

static InterpretResult run(void) {
#define READ_BYTE() (*vm.ip++)
#define READ_CONSTANT() (vm.chunk->constants[READ_BYTE()])
    // A macro to pop two values, apply an operator, and push the result
#define BINARY_OP(op) \
do { \
double b = pop(); \
double a = pop(); \
push(a op b); \
} while (false)

    for (;;) {
#ifdef DEBUG_TRACE_EXECUTION
        // Print the current state of the stack for debugging
        printf("          ");
        for (double* slot = vm.stack; slot < vm.stackTop; slot++) {
            printf("[ %g ]", *slot);
        }
        printf("\n");
#endif

        uint8_t instruction;
        switch (instruction = READ_BYTE()) {
            case OP_CONSTANT: {
                double constant = READ_CONSTANT();
                push(constant);
                break;
            }
            case OP_ADD:      BINARY_OP(+); break;
            case OP_SUBTRACT: BINARY_OP(-); break;
            case OP_MULTIPLY: BINARY_OP(*); break;
            case OP_DIVIDE:   BINARY_OP(/); break;
            case OP_RETURN: {
                printf("Program Execution Finished. Result: %g\n", pop());
                return INTERPRET_OK;
            }
            default:
                // Without this the instruction pointer would run off the end of
                // the chunk and keep interpreting whatever memory follows it
                fprintf(stderr, "neon_vm: unknown opcode %d\n", instruction);
                return INTERPRET_RUNTIME_ERROR;
        }
    }

#undef READ_BYTE
#undef READ_CONSTANT
#undef BINARY_OP
}

InterpretResult interpret(Chunk* chunk) {
    vm.chunk = chunk;
    vm.ip = vm.chunk->code; // Set the instruction pointer to the first byte
    return run();
}