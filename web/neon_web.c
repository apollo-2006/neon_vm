// Browser bindings for the VM. Nothing here interprets bytecode: it builds a
// Chunk with the same writeChunk/addConstant calls main.c uses, then drives the
// real vmStep() and exposes the VM's state for the page to draw.
#include <emscripten/emscripten.h>
#include "../include/chunk.h"
#include "../include/vm.h"

static Chunk chunk;
static int loaded = 0;

EMSCRIPTEN_KEEPALIVE void neon_reset(void) {
    if (loaded) freeChunk(&chunk);
    initChunk(&chunk);
    initVM();
    loaded = 1;
}

EMSCRIPTEN_KEEPALIVE void neon_write(int byte) { writeChunk(&chunk, (uint8_t)byte); }
EMSCRIPTEN_KEEPALIVE int neon_add_constant(double value) { return addConstant(&chunk, value); }
EMSCRIPTEN_KEEPALIVE void neon_load(void) { vmLoad(&chunk); }
EMSCRIPTEN_KEEPALIVE int neon_step(void) { return (int)vmStep(); }

EMSCRIPTEN_KEEPALIVE int neon_ip(void) { return (int)(vm.ip - chunk.code); }
EMSCRIPTEN_KEEPALIVE int neon_code_count(void) { return chunk.count; }
EMSCRIPTEN_KEEPALIVE int neon_code_at(int i) { return chunk.code[i]; }
EMSCRIPTEN_KEEPALIVE int neon_constant_count(void) { return chunk.constantCount; }
EMSCRIPTEN_KEEPALIVE double neon_constant_at(int i) { return chunk.constants[i]; }
EMSCRIPTEN_KEEPALIVE int neon_stack_depth(void) { return (int)(vm.stackTop - vm.stack); }
EMSCRIPTEN_KEEPALIVE double neon_stack_at(int i) { return vm.stack[i]; }
EMSCRIPTEN_KEEPALIVE int neon_stack_max(void) { return STACK_MAX; }
EMSCRIPTEN_KEEPALIVE double neon_result(void) { return vm.result; }
EMSCRIPTEN_KEEPALIVE const char* neon_error(void) { return vm.error ? vm.error : ""; }
