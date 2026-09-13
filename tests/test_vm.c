// Runs malformed and well-formed bytecode through the VM and checks that every
// program ends in the expected state. `make test`.
#include <stdio.h>
#include <string.h>
#include "../include/chunk.h"
#include "../include/vm.h"

static int failures = 0;

static void emitConstant(Chunk* c, double v) {
    writeChunk(c, OP_CONSTANT);
    writeChunk(c, (uint8_t)addConstant(c, v));
}

static StepResult runToEnd(Chunk* c) {
    vmLoad(c);
    StepResult r;
    int guard = 0;
    while ((r = vmStep()) == STEP_OK && ++guard < 10000) {}
    return r;
}

static void expectHalt(const char* name, Chunk* c, double want) {
    StepResult r = runToEnd(c);
    if (r != STEP_HALT || vm.result != want) {
        printf("FAIL %s: step=%d result=%g want %g\n", name, r, vm.result, want);
        failures++;
    } else {
        printf("ok   %s\n", name);
    }
    freeChunk(c);
}

static void expectError(const char* name, Chunk* c, const char* want) {
    StepResult r = runToEnd(c);
    if (r != STEP_ERROR || vm.error == NULL || strcmp(vm.error, want) != 0) {
        printf("FAIL %s: step=%d error=%s want %s\n", name, r, vm.error ? vm.error : "(none)", want);
        failures++;
    } else {
        printf("ok   %s\n", name);
    }
    freeChunk(c);
}

int main(void) {
    Chunk c;

    initChunk(&c);
    emitConstant(&c, 1.2); emitConstant(&c, 3.4); emitConstant(&c, 5.6);
    writeChunk(&c, OP_MULTIPLY); writeChunk(&c, OP_ADD); writeChunk(&c, OP_RETURN);
    expectHalt("1.2 + 3.4 * 5.6", &c, 1.2 + 3.4 * 5.6);

    initChunk(&c);
    emitConstant(&c, 1); emitConstant(&c, 4);
    writeChunk(&c, OP_DIVIDE); writeChunk(&c, OP_RETURN);
    expectHalt("operand order: 1 / 4", &c, 0.25);

    initChunk(&c);
    writeChunk(&c, OP_ADD); writeChunk(&c, OP_RETURN);
    expectError("add on an empty stack", &c, "stack underflow");

    initChunk(&c);
    writeChunk(&c, OP_RETURN);
    expectError("return on an empty stack", &c, "stack underflow");

    initChunk(&c);
    emitConstant(&c, 7);
    expectError("no OP_RETURN", &c, "ran past the end of the chunk without OP_RETURN");

    initChunk(&c);
    addConstant(&c, 1);
    writeChunk(&c, OP_CONSTANT); writeChunk(&c, 9); writeChunk(&c, OP_RETURN);
    expectError("constant index out of range", &c, "constant index out of range");

    initChunk(&c);
    writeChunk(&c, OP_CONSTANT);
    expectError("truncated OP_CONSTANT", &c, "OP_CONSTANT is missing its operand");

    initChunk(&c);
    writeChunk(&c, 0xEE);
    expectError("unknown opcode", &c, "unknown opcode");

    initChunk(&c);
    for (int i = 0; i < STACK_MAX + 1; i++) emitConstant(&c, i % 200);
    expectError("stack overflow at STACK_MAX + 1 pushes", &c, "stack overflow");

    printf("%s\n", failures ? "FAILED" : "all passed");
    return failures != 0;
}
