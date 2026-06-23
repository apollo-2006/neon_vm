# neon_vm
A lightweight, highly optimized Virtual Machine written in native C. Designed to execute densely packed binary opcodes via a stack-based execution pipeline, emulating the core architecture found in modern language runtimes like the JVM or LuaJIT. Built to deepen understanding of compilers, instruction dispatching, and low-level memory management.

## Features
* **Stack-Based Pipeline**: Core execution loop that processes instructions and manipulates a virtual stack (`vm.c`, `vm.h`).
* **Bytecode Chunking**: Efficient data structures for storing, decoding, and managing densely packed binary opcodes and constants (`chunk.c`, `chunk.h`).
* **Performance Focused**: Developed in native C to ensure minimal overhead and high-speed instruction dispatching.

## Build & Run
```bash
# Clone the repository
git clone https://github.com/apollo-2006/neon_vm.git
cd neon_vm

# Compile the project
make

# Run the virtual machine
./neon_vm
```

## Author
**Abir Deol**
