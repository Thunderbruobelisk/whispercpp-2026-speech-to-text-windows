#ifndef PL_ENTRY_H_5E50DA7D
#define PL_ENTRY_H_5E50DA7D

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "whispercpp-2026-9ce5135a"
#define PL_VER "1.9.6"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
