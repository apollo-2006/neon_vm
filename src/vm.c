#include <stdio.h>
#include "../include/vm.h"

VM vm;

static void resetStack(void) {
    vm.stackTop = vm.stack;
}

void initVM(void) {
    resetStack();
    vm.chunk = NULL;
    vm.ip = NULL;
    vm.result = 0;
    vm.error = NULL;
}

void freeVM(void) {
    // Cleanup if necessary
}

static StepResult runtimeError(const char* message) {
    vm.error = message;
    fprintf(stderr, "neon_vm: %s (at byte %ld)\n", message,
            (long)(vm.ip - vm.chunk->code));
    return STEP_ERROR;
}

void vmLoad(Chunk* chunk) {
    initVM();
    vm.chunk = chunk;
    vm.ip = chunk->code; // Set the instruction pointer to the first byte
}

StepResult vmStep(void) {
    // Every read and every stack move is checked. Bytecode is input, and a VM
    // that trusts its input walks off the end of the chunk or the stack the
    // first time a program is malformed.
#define STACK_DEPTH() (vm.stackTop - vm.stack)
#define NEED(n) do { if (STACK_DEPTH() < (n)) return runtimeError("stack underflow"); } while (false)
#define PUSH(value) do { \
        if (STACK_DEPTH() >= STACK_MAX) return runtimeError("stack overflow"); \
        *vm.stackTop++ = (value); \
    } while (false)
#define BINARY_OP(op) do { \
        NEED(2); \
        double b = *--vm.stackTop; \
        double a = *--vm.stackTop; \
        *vm.stackTop++ = a op b; \
    } while (false)

    const uint8_t* end = vm.chunk->code + vm.chunk->count;
    if (vm.ip >= end) return runtimeError("ran past the end of the chunk without OP_RETURN");

#ifdef DEBUG_TRACE_EXECUTION
    // Print the current state of the stack for debugging
    printf("          ");
    for (double* slot = vm.stack; slot < vm.stackTop; slot++) {
        printf("[ %g ]", *slot);
    }
    printf("\n");
#endif

    uint8_t instruction = *vm.ip;
    switch (instruction) {
        case OP_CONSTANT: {
            if (vm.ip + 1 >= end) return runtimeError("OP_CONSTANT is missing its operand");
            uint8_t index = vm.ip[1];
            if (index >= vm.chunk->constantCount) return runtimeError("constant index out of range");
            PUSH(vm.chunk->constants[index]);
            vm.ip += 2;
            return STEP_OK;
        }
        case OP_ADD:      BINARY_OP(+); break;
        case OP_SUBTRACT: BINARY_OP(-); break;
        case OP_MULTIPLY: BINARY_OP(*); break;
        case OP_DIVIDE:   BINARY_OP(/); break;
        case OP_RETURN: {
            NEED(1);
            vm.result = *--vm.stackTop;
            vm.ip++;
            return STEP_HALT;
        }
        default:
            // Without this the instruction pointer would run off the end of
            // the chunk and keep interpreting whatever memory follows it
            return runtimeError("unknown opcode");
    }
    vm.ip++;
    return STEP_OK;

#undef STACK_DEPTH
#undef NEED
#undef PUSH
#undef BINARY_OP
}

InterpretResult interpret(Chunk* chunk) {
    vmLoad(chunk);
    for (;;) {
        switch (vmStep()) {
            case STEP_OK:
                break;
            case STEP_HALT:
                printf("Program Execution Finished. Result: %g\n", vm.result);
                return INTERPRET_OK;
            case STEP_ERROR:
                return INTERPRET_RUNTIME_ERROR;
        }
    }
}
