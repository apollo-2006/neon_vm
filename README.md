# neon_vm

A stack-based virtual machine written from scratch in C. It executes densely packed
binary opcodes through its own dispatch loop, the same shape of machine that sits under
runtimes like the JVM or the CPython interpreter.

Written to understand what a bytecode interpreter is actually doing between "here is a
byte" and "here is a result".

## How it works

* **Bytecode chunks.** A `Chunk` is a growable `uint8_t` array of instructions plus a
  parallel pool of `double` constants. Instructions that need a literal store a one-byte
  index into that pool rather than the value itself, which keeps the instruction stream
  compact.
* **A stack machine, not a register machine.** There are no registers. Operands are
  pushed onto a fixed 256-slot stack, and each arithmetic opcode pops what it needs and
  pushes the result back. `1.2 + 3.4 * 5.6` becomes three pushes, a multiply, and an add.
* **The dispatch loop.** `run()` in `src/vm.c` reads one byte, switches on it, and
  repeats. The instruction pointer is a raw `uint8_t*` walking the chunk directly.
* **Instruction set.** `OP_CONSTANT`, `OP_ADD`, `OP_SUBTRACT`, `OP_MULTIPLY`,
  `OP_DIVIDE`, `OP_RETURN`. That is the whole ISA.

## Build & run

```bash
git clone https://github.com/apollo-2006/neon_vm.git
cd neon_vm

make
./neon_vm
```

`src/main.c` hand-assembles the expression `1.2 + 3.4 * 5.6` and runs it:

```
--- Neon VM Booting ---

          [ 1.2 ]
          [ 1.2 ][ 3.4 ]
          [ 1.2 ][ 3.4 ][ 5.6 ]
          [ 1.2 ][ 19.04 ]
          [ 20.24 ]
Program Execution Finished. Result: 20.24
```

The stack dump before each instruction comes from `DEBUG_TRACE_EXECUTION`, defined in
`include/common.h`. Comment it out for a silent run.

## Known limits

* **There is no compiler.** Bytecode is written by hand in `main.c`; there is no lexer,
  parser, or source language in front of the VM.
* **One value type.** Everything on the stack is a `double`. No strings, booleans,
  objects, or type tags.
* **No control flow.** No jumps, branches, loops, or calls, so the ISA can only express
  straight-line arithmetic.
* **The stack is unguarded.** `push` does not check against `STACK_MAX`, so bytecode
  that pushes more than 256 values would run off the end. Hand-written bytecode never
  does, but a real compiler front end would need that bound enforced.

## Author

**Abir Deol**
