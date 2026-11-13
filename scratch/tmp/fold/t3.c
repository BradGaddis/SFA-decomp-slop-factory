#include "types.h"
extern void sink(void *);
static u8 buf[0x1000];
void f(void) { sink(&buf[0x174]); }
