#include <stdio.h>
#include "../include/common.h"
#include "../include/chunk.h"
#include "../include/vm.h"

int main(void) {
    initVM();

    Chunk chunk;
    initChunk(&chunk);

    // Equation: 1.2 + 3.4 * 5.6

    // Push 1.2
    int constant1 = addConstant(&chunk, 1.2);
    writeChunk(&chunk, OP_CONSTANT);
    writeChunk(&chunk, constant1);

    // Push 3.4
    int constant2 = addConstant(&chunk, 3.4);
    writeChunk(&chunk, OP_CONSTANT);
    writeChunk(&chunk, constant2);

    // Push 5.6
    int constant3 = addConstant(&chunk, 5.6);
    writeChunk(&chunk, OP_CONSTANT);
    writeChunk(&chunk, constant3);

    // Multiply the top two values (3.4 * 5.6)
    writeChunk(&chunk, OP_MULTIPLY);

    // Add the top two values (1.2 + result)
    writeChunk(&chunk, OP_ADD);

    // End program and print top of stack
    writeChunk(&chunk, OP_RETURN);

    printf("--- Neon VM Booting ---\n");
    interpret(&chunk);

    freeVM();
    freeChunk(&chunk);

    return 0;
}