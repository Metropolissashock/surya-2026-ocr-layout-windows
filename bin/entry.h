#ifndef PL_ENTRY_H_120EF809
#define PL_ENTRY_H_120EF809

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "surya-2026-37737de9"
#define PL_VER "0.24.1"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
