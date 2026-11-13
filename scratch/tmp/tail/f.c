#include "types.h"
extern void g(void);
extern void h(void);
void f1(void) { h(); }
void f2(void) { s32 a[8]; a[0]=1; g(); h(); }
