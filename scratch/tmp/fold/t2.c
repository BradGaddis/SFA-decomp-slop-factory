#include "types.h"
struct S { char c; };
extern u8 a1[0x8000];
extern struct S a2[];
extern u8 a3[];
extern u16 a4[];
extern void sink(void *);
void f1(void) { sink(&a1[0x174]); }
void f2(void) { sink(&a2[0x174]); }
void f3(void) { sink(&a3[0x174]); }
void f4(void) { sink(&a4[0xBA]); }
void f5(void) { sink(&a1[0x174 + 4]); }
