#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Print the stack before every instruction. On by default for the CLI; the web
// build passes -DNEON_NO_TRACE.
#ifndef NEON_NO_TRACE
#define DEBUG_TRACE_EXECUTION
#endif

#endif